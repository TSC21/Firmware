/* The simulation program: flies a quadrotor in lockstep and measures every step. The same code for every way to reach px4. */
#pragma once
#include "model.hpp"
#include "ring.hpp"
#include <algorithm>
#include <cerrno>
#include <cstdio>
#include <dirent.h>
#include <fcntl.h>
#include <functional>
#include <map>
#include <poll.h>
#include <string>
#include <sys/socket.h>
#include <sys/un.h>
#include <vector>

struct Link {
	std::function<bool(const void *, size_t)> send;
	std::function<int(void *, size_t, int)> receive; // bytes, 0 after timeout_ms, -1 at the end
};

/* px4's command server: "commander takeoff" and a last byte 0, the answer is text and {0, return value} */
class Command
{
public:
	Command(int instance, const std::string &line)
	{
		_fd = socket(AF_UNIX, SOCK_STREAM | SOCK_CLOEXEC, 0);
		sockaddr_un a{}; a.sun_family = AF_UNIX; snprintf(a.sun_path, sizeof(a.sun_path), "/tmp/px4-sock-%d", instance);
		if (connect(_fd, reinterpret_cast<sockaddr *>(&a), sizeof(a)) == 0) { std::string text = line; text += '\0'; (void)!::write(_fd, text.data(), text.size()); }
	}
	~Command() { close(_fd); }
	bool done()
	{
		char buffer[512]; ssize_t n;
		while (!_ended && (n = recv(_fd, buffer, sizeof(buffer), MSG_DONTWAIT)) >= 0) { if (n == 0) { _ended = true; } else { output.append(buffer, n); } }
		return _ended;
	}
	int result() const { return output.size() >= 2 ? static_cast<signed char>(output.back()) : -1; }
	std::string output;
private:
	int _fd{-1};
	bool _ended{false};
};

struct Usage { long switches{0}, voluntary{0}; double cpu_us{0.}; std::map<std::string, std::pair<long, double>> by_thread; };

inline Usage usage(int pid)
{
	Usage u; const std::string base = "/proc/" + std::to_string(pid) + "/task/"; DIR *dir = opendir(base.c_str());
	while (const dirent *e = dir ? readdir(dir) : nullptr) {
		if (e->d_name[0] == '.') { continue; }
		char line[256], name[64] = "?"; long voluntary = 0, forced = 0; unsigned long long run = 0;
		if (FILE *f = fopen((base + e->d_name + "/status").c_str(), "r")) {
			while (fgets(line, sizeof(line), f)) { sscanf(line, "Name: %63[^\n]", name); sscanf(line, "voluntary_ctxt_switches: %ld", &voluntary); sscanf(line, "nonvoluntary_ctxt_switches: %ld", &forced); }
			fclose(f);
		}
		if (FILE *f = fopen((base + e->d_name + "/schedstat").c_str(), "r")) { if (fscanf(f, "%llu", &run) != 1) { run = 0; } fclose(f); }
		u.switches += voluntary + forced; u.voluntary += voluntary; u.cpu_us += run * 1e-3;
		auto &t = u.by_thread[name]; t.first += voluntary + forced; t.second += run * 1e-3;
	}
	if (dir) { closedir(dir); }
	return u;
}

inline std::string quantiles(std::vector<float> v)
{
	std::sort(v.begin(), v.end()); const size_t n = v.size(); char text[200];
	if (n == 0) { return "none"; }
	snprintf(text, sizeof(text), "median %.1f  p10 %.1f  p90 %.1f  p99 %.1f  p99.9 %.0f  max %.0f", v[n / 2], v[n / 10], v[n * 9 / 10], v[n * 99 / 100], v[n * 999 / 1000], v[n - 1]);
	return text;
}

/* Takes off, hovers for `count` measured steps, lands. px4_pid 0: px4 is this process. */
inline int fly(const char *label, const Link &link, Shared *stamps, int px4_pid, int instance, long count)
{
	Model model; uint8_t buffer[1024], in[2048]; mavlink_message_t message; mavlink_status_t status{};
	std::vector<float> total, to_px4, inside, to_program;
	bool answered = false; double hover = 0., top = 0., first_step = 0., start = now_us(); long bad = 0; const int self = getpid();
	Usage px4_before, px4_after, self_before, self_after; long measured = 0;
	Command *command = nullptr; std::string takeoff_output; int phase = 0; // 0 ground, 1 taking off, 2 measuring, 3 landing
	uint64_t step = 0, asked = 0;

	for (; step < 400000; step++) {
		const uint64_t time = Model::START + step * Model::INTERVAL;
		const size_t size = model.sense(buffer, step, time);
		const double t0 = now_us();
		if (!link.send(buffer, size)) { printf("%s: px4 has gone at step %lu\n", label, step); return 1; }
		bool complete = false;

		while (!complete) {
			// While px4 boots there are steps without an answer, also after the first one with an answer. Who waits then waits for ever
			const bool lockstep = answered && step >= 500;
			const int n = link.receive(in, sizeof(in), lockstep ? 5000 : 4);
			if (n < 0) { printf("%s: px4 has gone at step %lu\n", label, step); return 1; }
			if (n == 0) { if (lockstep) { printf("%s: no answer for 5 s at step %lu\n", label, step); return 1; } break; }
			for (int i = 0; i < n; i++) {
				if (mavlink_parse_char(MAVLINK_COMM_1, in[i], &message, &status) && message.msgid == MAVLINK_MSG_ID_HIL_ACTUATOR_CONTROLS) {
					mavlink_hil_actuator_controls_t controls; mavlink_msg_hil_actuator_controls_decode(&message, &controls);
					model.act(controls); complete = true; answered = true;
					if (controls.time_usec != time) { bad++; }
				}
			}
		}
		const double t5 = now_us();
		if (complete && first_step == 0.) { first_step = t5; }

		if (phase == 2) {
			total.push_back(static_cast<float>(t5 - t0));
			if (stamps) { to_px4.push_back(static_cast<float>(stamps->received - t0)); inside.push_back(static_cast<float>(stamps->sending - stamps->received)); to_program.push_back(static_cast<float>(t5 - stamps->sending)); }
			if (++measured == count) { px4_after = usage(px4_pid ? px4_pid : self); self_after = usage(self); phase = 3; delete command; command = new Command(instance, "commander land"); }
		}
		top = std::max(top, model.height); hover += model.height > 2. ? Model::DT : 0.;
		if (command && command->done() && phase == 1) { takeoff_output = command->output; }
		if (phase == 0 && !model.armed && answered && step - asked > 1250) { asked = step; delete command; command = new Command(instance, "commander takeoff"); }
		if (phase == 0 && model.armed) { phase = 1; }
		if (phase == 1 && hover > 1.) { phase = 2; px4_before = usage(px4_pid ? px4_pid : self); self_before = usage(self); }
		if (phase == 3 && !model.armed) { break; }
	}

	const double n = static_cast<double>(measured); const bool good = phase == 3 && !model.armed && std::fabs(top - 2.5) < 0.3 && std::fabs(model.height) < 0.3;
	printf("%-22s %s, top %.2f m, %lu steps, first answer after %.0f ms, %ld answers with another time\n", label, good ? "good" : "BAD", top, step, (first_step - start) * 1e-3, bad);
	printf("%-22s step       %s us, %.0f steps/s\n", label, quantiles(total).c_str(), total.empty() ? 0. : 1e6 * n / std::accumulate(total.begin(), total.end(), 0.));
	if (stamps) { printf("%-22s to px4     %s\n%-22s inside px4 %s\n%-22s to program %s\n", label, quantiles(to_px4).c_str(), label, quantiles(inside).c_str(), label, quantiles(to_program).c_str()); }
	if (measured) {
		const bool one = px4_pid == 0;
		printf("%-22s switches   px4 %.2f per step (%.2f given up), program %.2f; CPU px4 %.1f us per step, program %.1f\n", label, (px4_after.switches - px4_before.switches) / n, (px4_after.voluntary - px4_before.voluntary) / n,
		       one ? 0. : (self_after.switches - self_before.switches) / n, (px4_after.cpu_us - px4_before.cpu_us) / n, one ? 0. : (self_after.cpu_us - self_before.cpu_us) / n);
		if (getenv("THREADS")) { for (const auto &t : px4_after.by_thread) { const auto &b = px4_before.by_thread[t.first]; const double s = (t.second.first - b.first) / n; if (s > 0.005) { printf("%-22s   %-16s %.3f switches, %.2f us CPU per step\n", label, t.first.c_str(), s, (t.second.second - b.second) / n); } } }
	}
	fflush(stdout); delete command; return good ? 0 : 1;
}
