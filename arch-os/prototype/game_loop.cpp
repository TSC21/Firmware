/** A game engine that draws 60 frames per second, with four vehicles.   game_loop PX4 ETC_FOLDER WORK_FOLDER [VEHICLES] [SECONDS] */
#include "px4_sitl.hpp"
#include "quadrotor.hpp"

#include <algorithm>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <thread>

using Clock = std::chrono::steady_clock;

struct Drone {
	px4_sitl::Vehicle px4;
	Quadrotor body;
	px4_sitl::Actuators actuators;
	px4_sitl::Command command;
	double top_m{0.};
};

int main(int argc, char **argv)
{
	if (argc < 4) { return 64; }

	std::vector<Drone> drones(argc > 4 ? static_cast<size_t>(atoi(argv[4])) : 4);
	const double play_s = argc > 5 ? atof(argv[5]) : 12.;

	for (size_t i = 0; i < drones.size(); i++) {
		px4_sitl::Config config;
		config.px4 = argv[1];
		config.etc = argv[2];
		config.folder = argv[3] + std::string("/drone-") + std::to_string(i);
		config.instance = static_cast<int>(i);
		config.environment = {"PX4_PARAM_MIS_TAKEOFF_ALT=" + std::to_string(3 + i)};
		const px4_sitl::Result started = drones[i].px4.start(config);

		if (!started) {
			printf("%s\n", started.text.c_str());
			return 1;
		}
	}

	const auto frame = std::chrono::microseconds(16667);
	const auto start = Clock::now();
	std::vector<double> cost_ms;
	double simulated_s = 0.;

	for (int number = 1; simulated_s < play_s; number++) {
		const auto now = Clock::now();

		// Four or five steps of 4 ms, until the simulation has reached the time of this frame
		for (; simulated_s < number / 60.; simulated_s += Quadrotor::DT) {
			for (Drone &drone : drones) {
				if (!drone.px4.begin_step(drone.body.measure())) { return 1; }
			}

			// All of them compute at the same time from here on
			for (Drone &drone : drones) {
				if (!drone.px4.finish_step(drone.actuators)) { return 1; }

				drone.body.move(drone.actuators);
				drone.top_m = std::max(drone.top_m, drone.body.height_m());
			}
		}

		if (number == 5 * 60) {
			for (Drone &drone : drones) { drone.command = drone.px4.run("commander takeoff"); }
		}

		cost_ms.push_back(std::chrono::duration<double, std::milli>(Clock::now() - now).count());
		// draw(drones);
		std::this_thread::sleep_until(start + number * frame);
	}

	std::sort(cost_ms.begin(), cost_ms.end());
	printf("%zu vehicles, %zu frames: PX4 took %.2f ms of a frame in the median, %.2f ms in 99 of 100, %.2f ms at most; %.1f s of simulated time in %.1f s; heights",
	       drones.size(), cost_ms.size(), cost_ms[cost_ms.size() / 2], cost_ms[cost_ms.size() * 99 / 100], cost_ms.back(), simulated_s,
	       std::chrono::duration<double>(Clock::now() - start).count());

	for (const Drone &drone : drones) { printf(" %.1f", drone.top_m); }

	printf(" m\n");
	return 0;
}
