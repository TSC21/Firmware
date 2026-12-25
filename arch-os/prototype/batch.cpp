/** Many independent flights, as many at a time as makes sense.   batch PX4 ETC_FOLDER WORK_FOLDER FLIGHTS [AT_A_TIME] */
#include "px4_sitl.hpp"
#include "quadrotor.hpp"

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <mutex>
#include <thread>

/** One flight with its own takeoff height, as fast as it goes. @return the height that was reached, negative after an error */
static double fly(const px4_sitl::Config &config, uint64_t &steps, std::string &problem)
{
	px4_sitl::Vehicle vehicle;
	const px4_sitl::Result started = vehicle.start(config);

	if (!started) { problem = started.text; return -1.; }

	Quadrotor quadrotor;
	px4_sitl::Actuators actuators;
	px4_sitl::Command takeoff;
	double top_m = 0.;

	for (int step = 0; step < 5000; step++) { // 20 s
		const px4_sitl::Result result = vehicle.step(quadrotor.measure(), actuators);

		if (!result) { problem = result.text; return -1.; }

		quadrotor.move(actuators);
		top_m = std::max(top_m, quadrotor.height_m());
		steps++;

		if (!actuators.armed && step % 1250 == 1249) { takeoff = vehicle.run("commander takeoff"); }
	}

	return top_m;
}

int main(int argc, char **argv)
{
	if (argc < 5) { return 64; }

	const int flights = atoi(argv[4]), at_a_time = argc > 5 ? atoi(argv[5]) : 4;
	std::atomic<int> next{0}, good{0};
	std::atomic<uint64_t> all_steps{0};
	std::mutex printing;
	std::vector<std::thread> workers;
	const auto start = std::chrono::steady_clock::now();

	for (int worker = 0; worker < at_a_time; worker++) {
		workers.emplace_back([&, worker] {
			for (int flight = next++; flight < flights; flight = next++) {
				const double wanted_m = 2. + flight % 5;
				px4_sitl::Config config;
				config.px4 = argv[1];
				config.etc = argv[2];
				config.folder = argv[3] + std::string("/worker-") + std::to_string(worker);
				config.instance = worker;
				config.network = false;
				config.environment = {"PX4_PARAM_MIS_TAKEOFF_ALT=" + std::to_string(wanted_m)};
				uint64_t steps = 0;
				std::string problem;
				const double top_m = fly(config, steps, problem);
				all_steps += steps;

				if (std::fabs(top_m - wanted_m) < 0.4) {
					good++;

				} else {
					const std::lock_guard<std::mutex> lock(printing);
					printf("flight %d: %.2f m instead of %.0f m. %s\n", flight, top_m, wanted_m, problem.c_str());
				}
			}
		});
	}

	for (std::thread &worker : workers) { worker.join(); }

	const double seconds = std::chrono::duration<double>(std::chrono::steady_clock::now() - start).count();
	printf("%d of %d flights good, %d at a time: %.1f s, %.0f steps per second, %.0f times real time\n", good.load(), flights, at_a_time, seconds,
	       all_steps / seconds, all_steps * 0.004 / seconds);
	return good == flights ? 0 : 1;
}
