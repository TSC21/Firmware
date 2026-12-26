/**
 * @file bench.cpp
 *
 * N autopilots that take off and hover, all of them stepped by one thread.
 *
 *     bench PX4 N SECONDS [together|in-turn|overlap]
 *
 * overlap: the vehicles move while PX4 works, with the motor outputs of the step before. For motors with a delay
 * of one step or more that is no loss, and the program does not wait for PX4 with nothing to do.
 */

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <dirent.h>
#include <fstream>
#include <string>
#include <sys/resource.h>
#include <unistd.h>

#include "../examples/quadrotor.hpp"

using namespace px4::sitl;
using namespace std::chrono_literals;
using Clock = std::chrono::steady_clock;

static double seconds(const timeval &t) { return static_cast<double>(t.tv_sec) + static_cast<double>(t.tv_usec) * 1e-6; }

static double cpu_seconds()
{
	double sum = 0.;

	for (const int who : {RUSAGE_SELF, RUSAGE_CHILDREN}) {
		rusage usage{};
		getrusage(who, &usage);
		sum += seconds(usage.ru_utime) + seconds(usage.ru_stime);
	}

	return sum;
}

/** Of the px4 that belong to this program: number, memory in MB, threads, CPU time in s */
struct Children { int count{0}; double pss{0.}, private_memory{0.}; int threads{0}; double cpu{0.}; };

static Children children()
{
	Children result;
	DIR *proc = opendir("/proc");

	while (const dirent *entry = proc ? readdir(proc) : nullptr) { // Linux only
		const std::string folder = std::string{"/proc/"} + entry->d_name;
		std::ifstream stat{folder + "/stat"};
		std::string text;

		if (atoi(entry->d_name) == 0 || !std::getline(stat, text)) {
			continue;
		}

		char state;
		int parent = 0;
		unsigned long user = 0, system = 0;
		const char *rest = strrchr(text.c_str(), ')') + 2;
		std::sscanf(rest, "%c %d %*d %*d %*d %*d %*u %*u %*u %*u %*u %lu %lu", &state, &parent, &user, &system);

		if (parent != getpid()) {
			continue;
		}

		result.count++;
		result.cpu += static_cast<double>(user + system) / static_cast<double>(sysconf(_SC_CLK_TCK));

		for (std::ifstream file{folder + "/smaps_rollup"}; std::getline(file, text);) {
			if (text.rfind("Pss:", 0) == 0) { result.pss += atof(text.c_str() + 4) / 1024.; }
			if (text.rfind("Private_", 0) == 0) { result.private_memory += atof(strchr(text.c_str(), ':') + 1) / 1024.; }
		}

		for (std::ifstream file{folder + "/status"}; std::getline(file, text);) {
			if (text.rfind("Threads:", 0) == 0) { result.threads += atoi(text.c_str() + 8); }
		}
	}

	if (proc) { closedir(proc); }

	return result;
}

struct Vehicle {
	Autopilot autopilot;
	Quadrotor body;
	bool ordered{false};
};

int main(int argc, char **argv)
{
	const int count = argc > 2 ? atoi(argv[2]) : 1;
	const Time end = std::chrono::seconds(argc > 3 ? atoi(argv[3]) : 20);
	const bool together = argc < 5 || strcmp(argv[4], "in-turn") != 0;
	const bool overlap = argc > 4 && strcmp(argv[4], "overlap") == 0;
	std::deque<Vehicle> vehicles(static_cast<std::size_t>(count));
	const auto begin = Clock::now();

	for (Vehicle &vehicle : vehicles) {
		Config config;
		config.px4 = argv[1];
		config.parameters = {{"SDLOG_BACKEND", 0}, {"MIS_TAKEOFF_ALT", 5.f}};

		if (const Status status = vehicle.autopilot.start(config); !status) {
			std::printf("start: %s\n", status.text().c_str());
			return 1;
		}
	}

	const double start_ms = std::chrono::duration<double, std::milli>(Clock::now() - begin).count() / count;
	std::vector<float> step_us;
	Clock::time_point measured_from;
	double cpu_before = 0.;
	const Time warm_up = std::getenv("WARM_UP") ? std::chrono::seconds(atoi(std::getenv("WARM_UP"))) : 10s; // PX4 takes off in 10 s

	for (Time time = 4ms; time <= end; time += 4ms) {
		if (time == warm_up) {
			measured_from = Clock::now();
			cpu_before = cpu_seconds() + children().cpu;
		}

		const auto t = Clock::now();

		for (Vehicle &vehicle : vehicles) {
			if (const Status status = vehicle.autopilot.begin_step(time, vehicle.body.sensors()); !status) { std::printf("%s\n", status.text().c_str()); return 1; }

			if (!together) { (void)vehicle.autopilot.finish_step(); }
		}

		for (Vehicle &vehicle : vehicles) {
			if (overlap) { vehicle.body.advance(4ms, vehicle.autopilot.actuators()); }
		}

		for (Vehicle &vehicle : vehicles) {
			if (together) {
				if (const Status status = vehicle.autopilot.finish_step(); !status) { std::printf("%s\n", status.text().c_str()); return 1; }
			}
		}

		if (time >= warm_up) { step_us.push_back(std::chrono::duration<float, std::micro>(Clock::now() - t).count()); }

		for (Vehicle &vehicle : vehicles) {
			if (!overlap) { vehicle.body.advance(4ms, vehicle.autopilot.actuators()); }

			if (!vehicle.ordered && vehicle.autopilot.state().ready_to_arm) {
				vehicle.autopilot.send(takeoff());
				vehicle.autopilot.send(arm());
				vehicle.ordered = true;
			}
		}
	}

	const double wall = std::chrono::duration<double>(Clock::now() - measured_from).count();
	const Children px4 = children();
	const double cpu = cpu_seconds() + px4.cpu - cpu_before;
	const double steps = static_cast<double>(step_us.size()) * count;
	std::sort(step_us.begin(), step_us.end());
	int flying = 0;

	for (const Vehicle &vehicle : vehicles) { flying += vehicle.body.height() > 3.f; }

	std::printf("N %4d %s: flying %d, start %.0f ms each, one step of all: median %.0f us, 99 %% %.0f us; %.0f vehicle steps/s = %.1f x real time each, "
		    "CPU %.0f us per vehicle step; for each px4 %.1f MB PSS, %.1f MB private, %.0f threads\n", count, overlap ? "overlap " : together ? "together" : "in turn ", flying, start_ms,
		    static_cast<double>(step_us[step_us.size() / 2]), static_cast<double>(step_us[step_us.size() * 99 / 100]), steps / wall, steps / wall / count * 0.004,
		    cpu / steps * 1e6, px4.pss / count, px4.private_memory / count, static_cast<double>(px4.threads) / count);
	return 0;
}
