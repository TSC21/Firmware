/**
 * @file physics_loop.cpp
 *
 * One vehicle: take off, hover for ten seconds, land.
 */

#include <cstdlib>
#include <iostream>

#include "quadrotor.hpp"

using namespace px4::sitl;
using namespace std::chrono_literals;

int main(int argc, char **argv)
{
	Config config;
	config.px4 = argc > 1 ? argv[1] : "px4";
	config.airframe = "none_iris";
	config.parameters = {{"MIS_TAKEOFF_ALT", 5.f}};

	if (std::getenv("RUN_LIBRARY") != nullptr) {
		config.run = Run::library; // config.px4 is then the library, and nothing else is different
		config.etc = std::getenv("RUN_LIBRARY");
	}

	config.log = [](std::string_view line) { std::cout << "px4: " << line << '\n'; };

	Autopilot autopilot;

	if (const Status status = autopilot.start(config); !status) {
		std::cerr << status.text() << '\n';
		return 1;
	}

	Quadrotor vehicle;
	Time airborne{0};
	enum { WAITING, FLYING, LANDING } phase = WAITING;

	for (Time time = 4ms; time < 120s; time += 4ms) {
		if (const Status status = autopilot.step(time, vehicle.sensors()); !status) {
			std::cerr << status.text() << '\n';
			return 1;
		}

		vehicle.advance(4ms, autopilot.actuators());
		const State &state = autopilot.state();

		if (phase == WAITING && state.ready_to_arm) {
			(void)autopilot.send(takeoff());
			(void)autopilot.send(arm());
			phase = FLYING;

		} else if (phase == FLYING && vehicle.height() > 4.5f && (airborne += 4ms) > 10s) {
			(void)autopilot.send(land());
			phase = LANDING;

		} else if (phase == LANDING && !state.armed) {
			std::cout << "landed after " << time.count() * 1e-6 << " s, " << vehicle.distance() << " m from the start\n";
			return 0;
		}
	}

	std::cerr << "not landed after 120 s, height " << vehicle.height() << " m\n";
	return 1;
}
