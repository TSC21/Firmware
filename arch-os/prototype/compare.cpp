/** The same flight of the same px4 in three ways, step by step in time: how long does a step take?
 *
 *   compare PX4 ETC_FOLDER WORK_FOLDER ROUNDS STEPS [LIBRARY]
 *
 *   tcp      an unchanged px4 that this program starts, over the simulator port 4560 (what every simulator does today)
 *   process  px4_sitl::Vehicle: px4 with the connection as its standard input
 *   library  option A: libpx4_embed in this process, if LIBRARY is given
 *
 * Linux, macOS and Windows. Also counts how often the threads of both programs were switched, and their CPU time. */
#include "process.hpp"
#include "quadrotor.hpp"

#include <algorithm>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <functional>
#include <numeric>
#include <thread>

#include <mavlink.h>
#include "px4_embed.h"

#if defined(_WIN32)
#include <winsock2.h>
#include <windows.h>
#include <winternl.h>
using Socket = SOCKET;
static void close_socket(Socket s) { closesocket(s); }
#else
#include <arpa/inet.h>
#include <csignal>
#include <dirent.h>
#include <dlfcn.h>
#include <netinet/in.h>
#include <netinet/tcp.h>
#include <sys/socket.h>
#include <unistd.h>
#if defined(__APPLE__)
#include <libproc.h>
#include <mach/mach_time.h>
#endif
using Socket = int;
static void close_socket(Socket s) { close(s); }
#endif

using namespace px4_sitl;
using Clock = std::chrono::steady_clock;

struct Usage { double switches{0.}, cpu_us{0.}; };

/** Of all threads of a process since they have started */
static Usage usage(int pid)
{
	Usage u;
#if defined(__linux__)
	const std::string base = "/proc/" + std::to_string(pid) + "/task/"; DIR *const dir = opendir(base.c_str());
	while (const dirent *e = dir ? readdir(dir) : nullptr) {
		char line[256]; long n; unsigned long long run;
		if (FILE *f = e->d_name[0] != '.' ? fopen((base + e->d_name + "/status").c_str(), "r") : nullptr) { while (fgets(line, sizeof(line), f)) { if (sscanf(line, "voluntary_ctxt_switches: %ld", &n) == 1 || sscanf(line, "nonvoluntary_ctxt_switches: %ld", &n) == 1) { u.switches += n; } } fclose(f); }
		if (FILE *f = e->d_name[0] != '.' ? fopen((base + e->d_name + "/schedstat").c_str(), "r") : nullptr) { if (fscanf(f, "%llu", &run) == 1) { u.cpu_us += run * 1e-3; } fclose(f); }
	}
	if (dir) { closedir(dir); }
#elif defined(__APPLE__)
	proc_taskinfo info{};
	if (proc_pidinfo(pid, PROC_PIDTASKINFO, 0, &info, sizeof(info)) == sizeof(info)) { mach_timebase_info_data_t t; mach_timebase_info(&t); u.switches = info.pti_csw; u.cpu_us = (info.pti_total_user + info.pti_total_system) * 1e-3 * t.numer / t.denom; }
#elif defined(_WIN32)
	// The counters of threads are only in this list of all processes. The layout is in winternl.h only in part
	struct Thread { LARGE_INTEGER kernel, user, created; ULONG wait; PVOID start; HANDLE process, thread; LONG priority, base; ULONG switches, state, reason; };
	std::vector<char> buffer(1 << 20); ULONG size = 0;
	while (NtQuerySystemInformation(SystemProcessInformation, buffer.data(), static_cast<ULONG>(buffer.size()), &size) < 0 && buffer.size() < (1u << 28)) { buffer.resize(buffer.size() * 2); }
	for (const char *at = buffer.data();;) {
		const auto *p = reinterpret_cast<const SYSTEM_PROCESS_INFORMATION *>(at);
		if (p->UniqueProcessId == reinterpret_cast<HANDLE>(static_cast<intptr_t>(pid))) { const Thread *t = reinterpret_cast<const Thread *>(at + 256); for (ULONG i = 0; i < p->NumberOfThreads; i++) { u.switches += t[i].switches; u.cpu_us += (t[i].kernel.QuadPart + t[i].user.QuadPart) * 0.1; } }
		if (p->NextEntryOffset == 0) { break; }
		at += p->NextEntryOffset;
	}
#endif
	return u;
}

static int own_id()
{
#if defined(_WIN32)
	return static_cast<int>(GetCurrentProcessId());
#else
	return getpid();
#endif
}

/** One way to run px4 */
struct Way {
	virtual ~Way() = default;
	virtual std::string start(const Config &config) = 0; ///< a problem, or nothing
	virtual bool step(const Sensors &sensors, Actuators &actuators) = 0;
	virtual void command(const std::string &line) = 0;
	virtual int process_id() = 0; ///< of px4, 0 if it is this process
};

struct ByProcess : Way {
	Vehicle vehicle; Command last;
	std::string start(const Config &config) override { return vehicle.start(config).text; }
	bool step(const Sensors &s, Actuators &a) override { return bool(vehicle.step(s, a)); }
	void command(const std::string &line) override { last = vehicle.run(line); }
	int process_id() override { return vehicle.process_id(); }
};

static size_t pack(const Sensors &s, uint8_t *buffer)
{
	mavlink_message_t m; size_t size = 0; const auto &mag = s.magnetic_field_frd_gauss.value_or(Vector3{});
	if (s.gnss) {
		mavlink_msg_hil_gps_pack(1, 200, &m, s.time_us, 3, static_cast<int32_t>(s.gnss->latitude_deg * 1e7), static_cast<int32_t>(s.gnss->longitude_deg * 1e7), static_cast<int32_t>(s.gnss->altitude_m * 1e3), 30, 40, UINT16_MAX,
					 static_cast<int16_t>(s.gnss->velocity_ned_m_s[0] * 100), static_cast<int16_t>(s.gnss->velocity_ned_m_s[1] * 100), static_cast<int16_t>(s.gnss->velocity_ned_m_s[2] * 100), UINT16_MAX, 12, 0, 0);
		size += mavlink_msg_to_send_buffer(buffer, &m);
	}
	mavlink_msg_hil_sensor_pack(1, 200, &m, s.time_us, s.acceleration_frd_m_s2[0], s.acceleration_frd_m_s2[1], s.acceleration_frd_m_s2[2], s.angular_velocity_frd_rad_s[0], s.angular_velocity_frd_rad_s[1], s.angular_velocity_frd_rad_s[2],
				    mag[0], mag[1], mag[2], s.pressure_pa.value_or(0.f) * 0.01f, 0.f, 0.f, 20.f, s.pressure_pa ? 0x1bff : 0x3f, 0);
	return size + mavlink_msg_to_send_buffer(buffer + size, &m);
}

static bool unpack(const uint8_t *data, size_t size, mavlink_status_t &status, Actuators &a)
{
	mavlink_message_t m; bool found = false; static mavlink_message_t partial; mavlink_status_t unused;
	for (size_t i = 0; i < size; i++) {
		if (mavlink_frame_char_buffer(&partial, &status, data[i], &m, &unused) == MAVLINK_FRAMING_OK && m.msgid == MAVLINK_MSG_ID_HIL_ACTUATOR_CONTROLS) {
			mavlink_hil_actuator_controls_t c; mavlink_msg_hil_actuator_controls_decode(&m, &c); a.time_us = c.time_usec; a.armed = c.mode & MAV_MODE_FLAG_SAFETY_ARMED; memcpy(a.controls.data(), c.controls, sizeof(c.controls)); found = true;
		}
	}
	return found;
}

struct ByTcp : Way {
	Process px4; Socket link{}; mavlink_status_t status{}; bool answered{false}; Command last; std::string folder, commands; int instance{0};
	~ByTcp() override { px4.end(0); close_socket(link); }
	std::string start(const Config &config) override
	{
		folder = make_folder(config.folder); instance = config.instance; int yes = 1; sockaddr_in a{}; a.sin_family = AF_INET; a.sin_addr.s_addr = htonl(INADDR_LOOPBACK); a.sin_port = htons(static_cast<uint16_t>(4560 + instance));
		const Socket listener = socket(AF_INET, SOCK_STREAM, 0); setsockopt(listener, SOL_SOCKET, SO_REUSEADDR, reinterpret_cast<const char *>(&yes), sizeof(yes));
		if (bind(listener, reinterpret_cast<sockaddr *>(&a), sizeof(a)) || listen(listener, 1)) { return "port is taken"; }
		Stream unused, input; Stream::create_pair(unused, input); std::vector<std::string> environment{config.environment}; environment.push_back("PX4_SIM_MODEL=" + config.model); if (!config.network) { environment.push_back("PX4_ROS2_MIDDLEWARE=none"); environment.push_back("PX4_SIM_NETWORK=none"); }
		if (getenv("UNCHANGED")) { commands = getenv("TEMP") ? getenv("TEMP") : "/tmp"; } else { environment.push_back("PX4_RUNTIME_DIR=" + folder); commands = folder; } // where its command server is
		const Result r = px4.start(config.px4, {"-d", "-i", std::to_string(instance), "-w", folder, config.etc}, environment, input, folder + "/px4.log"); if (!r) { return r.text; }
		fd_set set; FD_ZERO(&set); FD_SET(listener, &set); timeval limit{20, 0}; if (select(static_cast<int>(listener) + 1, &set, nullptr, nullptr, &limit) != 1) { return "px4 does not connect"; }
		link = accept(listener, nullptr, nullptr); close_socket(listener); setsockopt(link, IPPROTO_TCP, TCP_NODELAY, reinterpret_cast<const char *>(&yes), sizeof(yes)); return "";
	}
	bool step(const Sensors &s, Actuators &a) override
	{
		uint8_t buffer[1024]; const size_t size = pack(s, buffer);
		if (send(link, reinterpret_cast<const char *>(buffer), static_cast<int>(size), 0) != static_cast<int>(size)) { return false; }
		for (;;) { // time runs while px4 still boots, as with every simulator: until its first answer a step takes 4 ms
			if (!answered) { fd_set set; FD_ZERO(&set); FD_SET(link, &set); timeval t{0, 4000}; if (select(static_cast<int>(link) + 1, &set, nullptr, nullptr, &t) == 0) { return true; } }
			const int n = static_cast<int>(recv(link, reinterpret_cast<char *>(buffer), sizeof(buffer), 0)); if (n <= 0) { return false; }
			if (unpack(buffer, static_cast<size_t>(n), status, a)) { answered = true; return true; }
			if (!answered) { return true; }
		}
	}
	void command(const std::string &line) override { last = Vehicle::run_at(commands, instance, line); }
	int process_id() override { return px4.id(); }
};

struct ByLibrary : Way {
	std::string library; px4_embed_t *vehicle{nullptr}; mavlink_status_t status{}; decltype(&px4_embed_start) f_start{}; decltype(&px4_embed_step) f_step{}; decltype(&px4_embed_command) f_command{}; decltype(&px4_embed_stop) f_stop{};
	explicit ByLibrary(std::string path) : library(std::move(path)) {}
	~ByLibrary() override { if (vehicle) { f_stop(vehicle); } }
	std::string start(const Config &config) override
	{
#if defined(_WIN32)
		const HMODULE l = LoadLibraryA(library.c_str()); const auto find = [l](const char *n) { return reinterpret_cast<void *>(GetProcAddress(l, n)); };
#else
		void *const l = dlopen(library.c_str(), RTLD_NOW | RTLD_LOCAL); const auto find = [l](const char *n) { return dlsym(l, n); };
#endif
		if (!l) { return "cannot load " + library; }
		f_start = reinterpret_cast<decltype(f_start)>(find("px4_embed_start")); f_step = reinterpret_cast<decltype(f_step)>(find("px4_embed_step")); f_command = reinterpret_cast<decltype(f_command)>(find("px4_embed_command")); f_stop = reinterpret_cast<decltype(f_stop)>(find("px4_embed_stop"));
		const std::string model = "PX4_SIM_MODEL=" + config.model; const char *environment[] {model.c_str(), nullptr}; char error[300] {}; px4_embed_config_t c{}; c.struct_size = sizeof(c); c.instance = static_cast<uint32_t>(config.instance); c.etc_dir = config.etc.c_str(); c.work_dir = config.folder.c_str(); c.environment = environment; c.network = config.network;
		return f_start(&c, &vehicle, error, sizeof(error)) == PX4_EMBED_OK ? "" : std::string("start: ") + error;
	}
	bool step(const Sensors &s, Actuators &a) override { uint8_t in[1024], out[1024]; size_t size = sizeof(out); if (f_step(vehicle, in, pack(s, in), out, &size) != PX4_EMBED_OK) { return false; } unpack(out, size, status, a); return true; }
	void command(const std::string &line) override { f_command(vehicle, line.c_str(), 0, nullptr); }
	int process_id() override { return 0; }
};

static int fly(const char *label, Way &way, const Config &config, long count)
{
	Quadrotor body; Actuators actuators; std::vector<float> us; double hover = 0., top = 0.; int phase = 0; long step = 0, asked = 0; Usage px4[2], self[2]; const auto begin = Clock::now();
	const std::string problem = way.start(config); if (!problem.empty()) { printf("%-8s %s\n", label, problem.c_str()); return 1; }
	const double ready_ms = std::chrono::duration<double, std::milli>(Clock::now() - begin).count(); double first_ms = 0.;
	for (; step < 400000; step++) {
		const Sensors sensors = body.measure(); const auto t = Clock::now();
		if (!way.step(sensors, actuators)) { printf("%-8s px4 has gone at step %ld\n", label, step); return 1; }
		const float took = std::chrono::duration<float, std::micro>(Clock::now() - t).count(); if (actuators.time_us > 0 && first_ms == 0.) { first_ms = std::chrono::duration<double, std::milli>(Clock::now() - begin).count(); }
		body.move(actuators); top = std::max(top, body.height_m()); hover += body.height_m() > 2. ? Quadrotor::DT : 0.;
		if (phase == 0 && !actuators.armed && actuators.time_us > 0 && step - asked > 1250) { asked = step; way.command("commander takeoff"); }
		if (phase == 0 && hover > 1.) { phase = 1; px4[0] = usage(way.process_id()); self[0] = usage(own_id()); continue; }
		if (phase == 1) { us.push_back(took); if (static_cast<long>(us.size()) == count) { px4[1] = usage(way.process_id()); self[1] = usage(own_id()); phase = 2; way.command("commander land"); } }
		if (phase == 2 && !actuators.armed) { break; }
	}
	const bool good = phase == 2 && !actuators.armed && std::fabs(top - 2.5) < 0.3 && std::fabs(body.height_m()) < 0.3; const double n = static_cast<double>(us.size()), sum = std::accumulate(us.begin(), us.end(), 0.); std::sort(us.begin(), us.end());
	if (us.empty()) { printf("%-8s BAD, never took off\n", label); return 1; }
	const auto q = [&us](double p) { return us[static_cast<size_t>(p * (us.size() - 1))]; };
	printf("%-8s %s  step: median %6.1f  p10 %6.1f  p90 %6.1f  p99 %6.1f  p99.9 %6.0f  max %7.0f us  %6.0f steps/s | switches per step %5.2f  CPU per step %5.1f us | start %4.0f ms, first answer %4.0f ms\n", label, good ? "good" : "BAD ", q(.5), q(.1), q(.9), q(.99), q(.999), us.back(), 1e6 * n / sum,
	       (px4[1].switches - px4[0].switches + self[1].switches - self[0].switches) / n, (px4[1].cpu_us - px4[0].cpu_us + self[1].cpu_us - self[0].cpu_us) / n, ready_ms, first_ms);
	fflush(stdout); return good ? 0 : 1;
}

#if defined(__linux__)
/** Memory that would be free again if the process ended: what it shares with others counts in part */
static double pss_mb(int pid)
{
	double kb = 0.; char line[200]; FILE *f = fopen(("/proc/" + std::to_string(pid) + "/smaps_rollup").c_str(), "r");
	while (f && fgets(line, sizeof(line), f)) { if (sscanf(line, "Pss: %lf", &kb) == 1) { break; } }
	if (f) { fclose(f); }
	return kb / 1024.;
}

/** compare ... MEMORY=8: that many vehicles at once */
template<typename Kind, typename... Arguments>
static void memory(const char *label, Config config, int count, Arguments... arguments)
{
	std::vector<std::unique_ptr<Kind>> ways; double before = pss_mb(getpid()), own = 0., total = 0.;
	for (int i = 0; i < count; i++) {
		ways.emplace_back(new Kind(arguments...)); config.instance++; config.folder += "x"; const std::string problem = ways.back()->start(config); if (!problem.empty()) { printf("%s\n", problem.c_str()); return; }
		Quadrotor body; Actuators actuators; for (int step = 0; step < 1000 && ways.back()->step(body.measure(), actuators); step++) { body.move(actuators); }
	}
	for (auto &way : ways) { total += way->process_id() ? pss_mb(way->process_id()) : 0.; }
	own = pss_mb(getpid()); long threads = 0; if (DIR *d = opendir("/proc/self/task")) { while (readdir(d)) { threads++; } closedir(d); }
	printf("%-8s %d vehicles: %.1f MB in this program (%.1f before), %.1f MB in px4 processes: %.1f MB for each vehicle; %ld threads in this program\n", label, count, own, before, total, (own - before + total) / count, threads - 2);
}
#endif

int main(int argc, char **argv)
{
	if (argc < 6) { return 64; }
#if defined(__linux__)
	if (const char *count = getenv("MEMORY")) {
		Config c; c.px4 = argv[1]; c.etc = argv[2]; c.folder = std::string(argv[3]) + "/p"; c.instance = 100; c.network = false;
		memory<ByProcess>("process", c, atoi(count)); c.folder = std::string(argv[3]) + "/l"; c.instance = 100; if (argc > 6) { memory<ByLibrary>("library", c, atoi(count), std::string(argv[6])); } return 0;
	}
#endif
#if defined(_WIN32)
	WSADATA data; WSAStartup(MAKEWORD(2, 2), &data);
#else
	signal(SIGPIPE, SIG_IGN);
#endif
	Config config; config.px4 = argv[1]; config.etc = argv[2]; config.instance = 60; int bad = 0;
	for (int round = 0; round < atoi(argv[4]); round++) {
		for (const bool network : {false, true}) {
			config.network = network; const long count = atol(argv[5]); config.folder = std::string(argv[3]) + "/" + std::to_string(round) + (network ? "n" : "l"); printf("round %d, %s\n", round, network ? "MAVLink and uXRCE-DDS on" : "no ports");
			{ ByTcp way; config.folder += "-tcp"; bad += fly("tcp", way, config, count); }
			if (getenv("UNCHANGED")) { config.instance++; continue; } // a px4 that knows only TCP
			{ ByProcess way; config.folder += "-process"; bad += fly("process", way, config, count); }
			if (argc > 6) { ByLibrary way{argv[6]}; config.folder += "-library"; bad += fly("library", way, config, count); }
			config.instance++;
		}
	}
	return bad != 0;
}
