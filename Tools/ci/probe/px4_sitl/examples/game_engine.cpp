/**
 * @file game_engine.cpp
 *
 * Four vehicles in a game: 60 frames a second, and once in a while a frame
 * takes much longer. Physics and PX4 run in fixed steps of 4 ms.
 */

#include <algorithm>
#include <array>
#include <cstdio>
#include <thread>

#include "quadrotor.hpp"

using namespace px4::sitl;
using namespace std::chrono_literals;

/** What the game calls a component or a subsystem */
class DroneSubsystem
{
public:
	bool begin_play(const char *px4)
	{
		for (std::size_t i = 0; i < _drones.size(); i++) {
			Config config;
			config.px4 = px4;
			config.parameters = {{"MIS_TAKEOFF_ALT", 3.f + static_cast<float>(i)}};

			if (const Status status = _drones[i].autopilot.start(config); !status) {
				std::printf("drone %zu: %s\n", i, status.text().c_str());
				return false;
			}
		}

		return true;
	}

	/** Once per frame, with the time since the last one. The world runs slower after a hitch, it does not jump */
	void tick(Time frame)
	{
		static constexpr Time STEP = 4ms;
		static constexpr Time LONGEST_FRAME = 50ms;

		for (_behind += std::min(frame, LONGEST_FRAME); _behind >= STEP; _behind -= STEP) {
			_time += STEP;

			for (Drone &drone : _drones) { // all four autopilots work at the same time
				drone.fails = !drone.autopilot.begin_step(_time, drone.body.sensors());
			}

			for (Drone &drone : _drones) {
				if (drone.fails || !drone.autopilot.finish_step()) {
					continue; // it falls, like a real one whose autopilot fails
				}

				drone.body.advance(STEP, drone.autopilot.actuators());

				if (!drone.has_orders && drone.autopilot.state().ready_to_arm) {
					(void)drone.autopilot.send(takeoff());
					(void)drone.autopilot.send(arm());
					drone.has_orders = true;
				}
			}
		}
	}

	float height(std::size_t i) const { return _drones[i].body.height(); }
	Time time() const { return _time; }

private:
	struct Drone {
		Autopilot autopilot;
		Quadrotor body;
		bool has_orders{false};
		bool fails{false};
	};

	std::array<Drone, 4> _drones;
	Time _time{0};
	Time _behind{0};
};

int main(int argc, char **argv)
{
	DroneSubsystem drones;

	if (!drones.begin_play(argc > 1 ? argv[1] : "px4")) {
		return 1;
	}

	using Clock = std::chrono::steady_clock;
	Clock::time_point last = Clock::now(), next = last;
	Clock::duration total{0}, longest{0};
	int frames = 0;

	for (; drones.time() < 25s; frames++) {
		const Clock::time_point now = Clock::now();
		drones.tick(std::chrono::duration_cast<Time>(now - last));
		last = now;
		const Clock::duration used = Clock::now() - now;
		total += used;
		longest = std::max(longest, used);

		next += (frames % 120 == 119) ? 46ms : 16667us; // drawing the picture, now and then with a hitch of 30 ms
		std::this_thread::sleep_until(next);
	}

	std::printf("%d frames, four PX4 took %.2f ms of a frame, at most %.2f ms. Heights %.1f %.1f %.1f %.1f m\n", frames,
		    std::chrono::duration<double, std::milli>(total).count() / frames, std::chrono::duration<double, std::milli>(longest).count(),
		    static_cast<double>(drones.height(0)), static_cast<double>(drones.height(1)), static_cast<double>(drones.height(2)),
		    static_cast<double>(drones.height(3)));
	return 0;
}
