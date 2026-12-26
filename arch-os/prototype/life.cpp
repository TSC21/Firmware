/** Life and death of a vehicle.   life PX4 ETC_FOLDER WORK_FOLDER TEST [NUMBER]
 *  Tests: cycles N, crash, hang, pause, owner, orphan, same, failures, fork, forked */
#include "process.hpp"
#include "quadrotor.hpp"

#include <algorithm>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <thread>

#if defined(_WIN32)
#include <windows.h>
#include <psapi.h>
static bool alive(int pid) { const HANDLE p = OpenProcess(SYNCHRONIZE, FALSE, static_cast<DWORD>(pid)); const bool a = p && WaitForSingleObject(p, 0) == WAIT_TIMEOUT; if (p) { CloseHandle(p); } return a; }
static void crash(int pid) { const HANDLE p = OpenProcess(PROCESS_TERMINATE, FALSE, static_cast<DWORD>(pid)); TerminateProcess(p, 0xC0000005); CloseHandle(p); }
static long open_handles() { DWORD n = 0; GetProcessHandleCount(GetCurrentProcess(), &n); return static_cast<long>(n); }
static double memory_mb() { PROCESS_MEMORY_COUNTERS m{}; GetProcessMemoryInfo(GetCurrentProcess(), &m, sizeof(m)); return m.PagefileUsage / 1e6; }
#else
#include <csignal>
#include <fcntl.h>
#include <sys/wait.h>
#include <unistd.h>
static bool alive(int pid) { return kill(pid, 0) == 0; }
static void crash(int pid) { kill(pid, SIGSEGV); }
static long open_handles() { long n = 0; for (int fd = 0; fd < 1024; fd++) { n += fcntl(fd, F_GETFD) != -1; } return n; }
static double memory_mb() { long size = 0, resident = 0; std::ifstream("/proc/self/statm") >> size >> resident; return resident * 4096 / 1e6; }
#endif

using namespace px4_sitl;
using Clock = std::chrono::steady_clock;
static double ms_since(Clock::time_point t) { return std::chrono::duration<double, std::milli>(Clock::now() - t).count(); }
static Config config;
static int bad = 0;
#define CHECK(x) do { const bool ok = static_cast<bool>(x); printf("  %s  %s\n", ok ? "ok  " : "FAIL", #x); fflush(stdout); bad += !ok; } while (0)

static bool fly(Vehicle &vehicle, Quadrotor &body, Actuators &actuators, int steps)
{
	for (int i = 0; i < steps; i++) {
		const Result r = vehicle.step(body.measure(), actuators);
		if (!r) { printf("  step: %s\n", r.text.c_str()); return false; }
		body.move(actuators);
	}
	return true;
}

static std::string quantiles(std::vector<double> v) { std::sort(v.begin(), v.end()); char t[120]; snprintf(t, sizeof(t), "median %.0f ms, 99 of 100 %.0f ms, longest %.0f ms", v[v.size() / 2], v[v.size() * 99 / 100], v.back()); return t; }

int main(int argc, char **argv)
{
	if (argc < 5) { return 64; }

	config.px4 = argv[1]; config.etc = argv[2]; config.folder = argv[3]; config.instance = 40; config.network = false;
	const std::string test = argv[4], root = argv[3]; const int number = argc > 5 ? atoi(argv[5]) : 1;
	printf("%s\n", test.c_str());

	if (test == "cycles") { // start and stop, by turns right away, after 3 and after 250 steps
		std::vector<double> starts, stops; long handles = 0; double memory = 0.; int failed = 0;
		for (int i = 0; i < number; i++) {
			Vehicle vehicle; Quadrotor body; Actuators actuators; auto t = Clock::now();
			const Result r = vehicle.start(config);
			if (!r) { failed++; printf("  start %d: %s\n", i, r.text.c_str()); continue; }
			starts.push_back(ms_since(t)); failed += !fly(vehicle, body, actuators, i % 3 == 0 ? 0 : i % 3 == 1 ? 3 : 250);
			t = Clock::now(); const int pid = vehicle.process_id(); vehicle.stop(); stops.push_back(ms_since(t)); failed += alive(pid);
			if (i == std::min(9, number - 1)) { handles = open_handles(); memory = memory_mb(); }
		}
		printf("  %d vehicles, %d failed; start %s; stop %s; handles of this program %ld and %ld at the end, memory %.1f and %.1f MB\n", number, failed, quantiles(starts).c_str(), quantiles(stops).c_str(), handles, open_handles(), memory, memory_mb());
		CHECK(failed == 0); CHECK(open_handles() <= handles);

	} else if (test == "crash") { // one px4 crashes in the air, the other one and this program go on
		Vehicle a, b; Quadrotor body_a, body_b; Actuators act_a, act_b; Config second = config; second.folder += "/b"; second.instance++; config.folder += "/a";
		CHECK(a.start(config)); CHECK(b.start(second)); CHECK(fly(a, body_a, act_a, 500)); CHECK(fly(b, body_b, act_b, 500));
		crash(a.process_id()); const auto t = Clock::now(); Result r;
		while ((r = a.step(body_a.measure(), act_a))) { body_a.move(act_a); }
		printf("  %s, after %.1f ms\n", r.text.c_str(), ms_since(t)); CHECK(r.error == Error::Ended);
		for (int i = 0; i < 1000 && a.exit_status().running; i++) { std::this_thread::sleep_for(std::chrono::milliseconds(1)); }
		printf("  exit status: running %d, code %d, signal %d (0x%X)\n", a.exit_status().running, a.exit_status().code, a.exit_status().signal, static_cast<unsigned>(a.exit_status().signal));
		CHECK(!a.exit_status().running && a.exit_status().signal != 0); CHECK(fly(b, body_b, act_b, 500));
		Quadrotor again; CHECK(a.start(config)); CHECK(fly(a, again, act_a, 500)); // the same folder and number

#if !defined(_WIN32)
	} else if (test == "hang") { // px4 does not answer: an error after the time that the program has chosen, and nothing is lost
		config.timeout_ms = 500; config.timeout_ms = 3000; Vehicle vehicle; Quadrotor body; Actuators actuators; CHECK(vehicle.start(config)); CHECK(fly(vehicle, body, actuators, 500));
		kill(vehicle.process_id(), SIGSTOP); const auto t = Clock::now(); Result r = vehicle.step(body.measure(), actuators); printf("  %s\n", r.text.c_str());
		CHECK(r.error == Error::Timeout && ms_since(t) > 2900 && ms_since(t) < 3500); kill(vehicle.process_id(), SIGCONT);
		CHECK(vehicle.finish_step(actuators)); body.move(actuators); CHECK(fly(vehicle, body, actuators, 500));
		kill(vehicle.process_id(), SIGSTOP); const int pid = vehicle.process_id(); const auto s = Clock::now(); vehicle.stop(); printf("  stop() of a px4 that hangs: %.0f ms\n", ms_since(s)); CHECK(!alive(pid));

	} else if (test == "fork") { // a child of this program has copies of everything. It must not end the vehicle, and not keep it alive
		Vehicle vehicle; Quadrotor body; Actuators actuators; CHECK(vehicle.start(config)); CHECK(fly(vehicle, body, actuators, 100));
		fflush(stdout); const pid_t child = fork(); if (child == 0) { vehicle.stop(); sleep(3); _exit(0); }
		usleep(200000); CHECK(fly(vehicle, body, actuators, 500)); const int pid = vehicle.process_id(); const auto t = Clock::now(); vehicle.stop();
		printf("  stop() while the child lives: %.0f ms\n", ms_since(t)); CHECK(ms_since(t) < 900); CHECK(!alive(pid)); int status; waitpid(child, &status, 0);
#endif

	} else if (test == "pause") { // the program stands in a debugger
		Vehicle vehicle; Quadrotor body; Actuators actuators; CHECK(vehicle.start(config)); CHECK(fly(vehicle, body, actuators, 500)); const uint64_t before = actuators.time_us;
		std::this_thread::sleep_for(std::chrono::seconds(number)); CHECK(fly(vehicle, body, actuators, 1)); CHECK(actuators.time_us == before + 4000); CHECK(fly(vehicle, body, actuators, 500));

	} else if (test == "owner") { // starts vehicles, writes down who they are, and waits for its death. NUMBER 0: dies while they still start
		std::vector<Vehicle> vehicles(4); std::ofstream file(root + "/processes.new"); Quadrotor body; Actuators actuators;
		for (size_t i = 0; i < vehicles.size(); i++) { Config c = config; c.folder += "/" + std::to_string(i); c.instance += static_cast<int>(i); if (!vehicles[i].start(c)) { return 1; } file << vehicles[i].process_id() << ' '; }
		file.close(); rename((root + "/processes.new").c_str(), (root + "/processes").c_str());
		for (;;) { if (!vehicles[0].step(body.measure(), actuators)) { return 1; } body.move(actuators); }

	} else if (test == "orphan") { // the program is killed: its vehicles must not stay
		std::vector<double> times;
		for (int i = 0; i < number; i++) {
			const std::string folder = make_folder(root + "/orphan"); remove((folder + "/processes").c_str());
			Stream ours, theirs; Process owner; Stream::create_pair(ours, theirs);
			if (!owner.start(argv[0], {argv[1], argv[2], folder, "owner"}, {}, theirs, folder + "/owner.log")) { return 1; }
			std::ifstream file; for (int wait = 0; wait < 10000 && !file.is_open(); wait++) { std::this_thread::sleep_for(std::chrono::milliseconds(1)); file.open(folder + "/processes"); }
			std::vector<int> ids; for (int id; file >> id;) { ids.push_back(id); }
			file.close(); if (ids.size() != 4) { printf("  no vehicles\n"); return 1; }
			owner.end(0); const auto t = Clock::now(); // SIGKILL, TerminateProcess()
			while (ms_since(t) < 5000 && std::any_of(ids.begin(), ids.end(), alive)) { std::this_thread::sleep_for(std::chrono::microseconds(200)); }
			times.push_back(ms_since(t)); if (std::any_of(ids.begin(), ids.end(), alive)) { printf("  still there after 5 s\n"); bad++; }
		}
		printf("  %d programs with 4 vehicles each killed, the last px4 has gone after: %s\n", number, quantiles(times).c_str());

	} else if (test == "same") { // two vehicles with the same number, as when two programs know nothing of each other
		Vehicle a, b; Quadrotor body_a, body_b; Actuators act_a, act_b; Config second = config; second.folder += "/b"; config.folder += "/a";
		CHECK(a.start(config)); const Result r = b.start(second); if (!r) { printf("  %s\n", r.text.c_str()); } CHECK(bool(r)); CHECK(fly(a, body_a, act_a, 500)); CHECK(fly(b, body_b, act_b, 500));
		Command ca = a.run("param set MIS_TAKEOFF_ALT 11"), cb = b.run("param set MIS_TAKEOFF_ALT 22");
		while (!ca.ended() || !cb.ended()) { if (!fly(a, body_a, act_a, 1) || !fly(b, body_b, act_b, 1)) { break; } }
		ca = a.run("param show -q MIS_TAKEOFF_ALT"); cb = b.run("param show -q MIS_TAKEOFF_ALT"); while (!ca.ended() || !cb.ended()) { std::this_thread::yield(); }
		printf("  %s and %s\n", ca.output().c_str(), cb.output().c_str()); CHECK(ca.exit_code() == 0 && ca.output().find("11") == 0); CHECK(cb.output().find("22") == 0);
		Vehicle c; const Result same_folder = c.start(config); printf("  third one in the folder of the first: %s\n", same_folder.text.c_str()); CHECK(!same_folder); CHECK(fly(a, body_a, act_a, 500));

	} else if (test == "failures") { // what the program is told when something is wrong
		Vehicle vehicle; Actuators actuators; Config c = config; c.px4 += "-does-not-exist"; Result r = vehicle.start(c); printf("  no px4: %s\n", r.text.c_str()); CHECK(r.error == Error::Argument);
		c = config; c.model = "no_such_model"; auto t = Clock::now(); r = vehicle.start(c); printf("  no such model: %s (%.0f ms)\n", r.text.c_str(), ms_since(t)); CHECK(r.error == Error::Startup);
		c = config; c.etc += "-does-not-exist"; r = vehicle.start(c); printf("  no etc folder: %s\n", r.text.c_str()); CHECK(r.error == Error::Argument);
		CHECK(vehicle.step({}, actuators).error == Error::Ended); CHECK(vehicle.start(config)); Sensors s; CHECK(vehicle.step(s, actuators).error == Error::Argument); // time 0
		Quadrotor body; CHECK(fly(vehicle, body, actuators, 300)); s.time_us = 1000; CHECK(vehicle.step(s, actuators).error == Error::Argument); CHECK(fly(vehicle, body, actuators, 10));
		Command command = vehicle.run("no_such_command"); while (!command.ended()) { std::this_thread::yield(); } printf("  no such command: exit code %d\n", command.exit_code()); CHECK(command.exit_code() != 0);
		command = vehicle.run("ver all"); while (!command.ended()) { std::this_thread::yield(); } printf("  ver all: exit code %d, %zu bytes: %.60s...\n", command.exit_code(), command.output().size(), command.output().c_str()); CHECK(command.exit_code() == 0 && command.output().size() > 100);
		command = vehicle.run("shutdown"); do { r = vehicle.step(body.measure(), actuators); if (r) { body.move(actuators); } } while (r); printf("  shutdown: %s\n", r.text.c_str()); CHECK(r.error == Error::Ended);
	}

	printf("%s: %s\n", test.c_str(), bad ? "BAD" : "good"); return bad != 0;
}
