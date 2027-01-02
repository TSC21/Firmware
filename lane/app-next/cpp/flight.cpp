/**
 * @file flight.cpp
 *
 * One thread steps the physics and PX4, 250 times per second. All that the app shows comes from PX4's topics.
 */
#include "flight.hpp"

#include "quadrotor.hpp"

#include <atomic>
#include <chrono>
#include <mutex>
#include <thread>

using Clock = std::chrono::steady_clock;

/** What a ground station has ordered, for a mark on the ground */
struct Command {
	double param5{}, param6{}; ///< latitude and longitude [deg]
	uint32_t command{};
	uint8_t _padding0[4]{};

	static constexpr uint32_t REPOSITION = 192;
	static constexpr char topic[] = "vehicle_command";
	static constexpr char fields[] = "double param5;double param6;uint32_t command;uint8_t[4] _padding0;";
};

struct Flight::Implementation {
	mutable std::mutex mutex;
	State state; // with the mutex
	std::atomic<bool> stop{false};
	std::thread thread;

	void run(const px4_sitl::Options &options);
};

Flight::Flight(const px4_sitl::Options &options) : _implementation(new Implementation)
{
	_implementation->thread = std::thread(&Implementation::run, _implementation.get(), options);
}

Flight::~Flight()
{
	_implementation->stop = true;
	_implementation->thread.join();
}

Flight::State Flight::state() const
{
	const std::lock_guard<std::mutex> lock(_implementation->mutex);
	return _implementation->state;
}

/** vehicle_status_s::NAVIGATION_STATE_* */
static const char *name_of(uint8_t nav_state)
{
	switch (nav_state) {
	case 3: return "Mission";

	case 4: return "Hold";

	case 5: return "Return";

	case 17: return "Takeoff";

	case 18: return "Land";

	default: return "Flying";
	}
}

void Flight::Implementation::run(const px4_sitl::Options &options)
{
	px4_sitl::Vehicle vehicle;
	Quadrotor quadrotor{vehicle};
	const px4_sitl::Reader<px4_sitl::VehicleStatus> status = vehicle.reader<px4_sitl::VehicleStatus>();
	const px4_sitl::Reader<px4_sitl::VehicleLocalPosition> position = vehicle.reader<px4_sitl::VehicleLocalPosition>();
	const px4_sitl::Reader<Command> commands = vehicle.reader<Command>();

	px4_sitl::Result result = vehicle.start(options);
	bool ready = false, has_flown = false;
	auto next = Clock::now(), second = next;
	int steps = 0;

	for (uint64_t time = 4000; result == px4_sitl::Result::Ok && !stop; time += 4000) {
		quadrotor.step();
		result = vehicle.step(time);
		steps++;

		// As fast as it goes until PX4 is ready, then in the pace of reality
		const auto wall = Clock::now();
		const bool armed = status.latest().arming_state == 2;
		ready |= status.latest().pre_flight_checks_pass;
		has_flown |= armed;
		next = ready ? std::max(next + std::chrono::milliseconds(4), wall - std::chrono::milliseconds(50)) : wall;
		std::this_thread::sleep_until(next);

		const std::lock_guard<std::mutex> lock(mutex);
		state.position_ned_m = quadrotor.position_ned_m();
		state.motors = quadrotor.motors();

		for (int i = 0; i < 4; i++) { state.attitude[i] = quadrotor.attitude()[i]; }

		for (const Command &command : commands) {
			if (command.command == Command::REPOSITION) {
				state.target_ned_m = Quadrotor::position_of(command.param5, command.param6);
				state.has_target = true;
			}
		}

		state.in_the_air = armed && !quadrotor.stands();
		state.has_target &= state.in_the_air;
		state.height_m = position.latest().z_valid ? -position.latest().z : 0.f;
		state.simulated_s = static_cast<float>(static_cast<double>(time) * 1e-6);
		state.text = armed ? name_of(status.latest().nav_state) : !ready ? "Getting ready" : has_flown ? "Landed" : "Ready for takeoff";

		if (wall - second > std::chrono::milliseconds(500)) {
			state.pace = static_cast<float>(steps) * Quadrotor::DT / std::chrono::duration<float>(wall - second).count();
			second = wall;
			steps = 0;
		}
	}

	if (result != px4_sitl::Result::Ok) {
		const std::lock_guard<std::mutex> lock(mutex);
		state.text = vehicle.problem();
	}
}
