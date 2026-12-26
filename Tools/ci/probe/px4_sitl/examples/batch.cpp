/**
 * @file batch.cpp
 *
 * Many independent flights as fast as the computer can: each one has its own
 * wind and loses its position for some seconds. Prints one line per flight.
 *
 *     batch PX4 FLIGHTS [THREADS]
 */

#include <atomic>
#include <cstdio>
#include <cstdlib>
#include <mutex>
#include <thread>

#include "quadrotor.hpp"

using namespace px4::sitl;
using namespace std::chrono_literals;

struct Result {
	Status status;
	float drift{0.f}; ///< [m] at the end of the hover without GNSS
	Time time{0};
};

static Result fly(const char *px4, unsigned seed)
{
	Config config;
	config.px4 = px4;
	config.parameters = {{"SDLOG_BACKEND", 0}, {"MIS_TAKEOFF_ALT", 5.f}}; // no log files

	Autopilot autopilot;
	Quadrotor vehicle{seed};
	std::minstd_rand random{seed};
	vehicle.set_wind(static_cast<float>(random() % 80) * 0.1f - 4.f, static_cast<float>(random() % 80) * 0.1f - 4.f);

	Result result{autopilot.start(config)};
	bool ordered = false;
	Time airborne{0};

	for (Time time = 4ms; result.status && airborne < 15s && time < 60s; time += 4ms) {
		Sensors sensors = vehicle.sensors();

		if (airborne > 5s && airborne < 10s) {
			sensors.gnss.reset();
		}

		result.status = autopilot.step(time, sensors);
		vehicle.advance(4ms, autopilot.actuators());
		airborne += vehicle.height() > 4.f ? 4ms : 0ms;
		result.time = time;
		result.drift = vehicle.distance();

		if (!ordered && autopilot.state().ready_to_arm) {
			(void)autopilot.send(takeoff());
			(void)autopilot.send(arm());
			ordered = true;
		}
	}

	if (result.status && airborne < 15s) {
		result.status = {Error::timeout, "did not get into the air"};
	}

	return result;
}

int main(int argc, char **argv)
{
	const char *px4 = argc > 1 ? argv[1] : "px4";
	const unsigned flights = argc > 2 ? std::strtoul(argv[2], nullptr, 10) : 12;
	const unsigned threads = argc > 3 ? std::strtoul(argv[3], nullptr, 10) : std::max(1u, std::thread::hardware_concurrency());
	const auto start = std::chrono::steady_clock::now();
	std::atomic<unsigned> next{0}, failed{0};
	std::atomic<std::int64_t> flown{0};
	std::mutex output;
	std::vector<std::thread> workers;

	for (unsigned i = 0; i < threads; i++) {
		workers.emplace_back([&] {
			for (unsigned flight; (flight = next++) < flights;)
			{
				const Result result = fly(px4, flight + 1);
				flown += result.time.count();
				failed += result.status ? 0 : 1;
				const std::lock_guard<std::mutex> lock{output};
				std::printf("flight %3u: %.2f m from the start, %s\n", flight, static_cast<double>(result.drift),
					    result.status ? "good" : result.status.text().c_str());
			}
		});
	}

	for (std::thread &worker : workers) {
		worker.join();
	}

	const double seconds = std::chrono::duration<double>(std::chrono::steady_clock::now() - start).count();
	std::printf("%u flights, %u failed, %.0f s of flight in %.1f s: %.0f times real time\n", flights, failed.load(),
		    static_cast<double>(flown) * 1e-6, seconds, static_cast<double>(flown) * 1e-6 / seconds);
	return failed ? 1 : 0;
}
