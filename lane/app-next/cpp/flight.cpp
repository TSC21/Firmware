/**
 * @file flight.cpp
 *
 * One thread steps the physics and PX4, 250 times per second. All that the app shows comes from PX4's topics.
 */
#include "flight.hpp"

#include "controls.hpp"
#include <filesystem>

#include <atomic>
#include <chrono>
#include <mutex>
#include <thread>

using Clock = std::chrono::steady_clock;

struct Flight::Implementation {
	mutable std::mutex mutex;
	State state; // with the mutex
	Action requested{Action::None};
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

bool Flight::request(Action action)
{
	const std::lock_guard<std::mutex> lock(_implementation->mutex);

	if (action == Action::None || action != _implementation->state.enabled || _implementation->requested != Action::None) {
		return false;
	}

	_implementation->requested = action;
	_implementation->state.enabled = Action::None;
	return true;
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
	const auto commands = vehicle.writer<px4_sitl::VehicleCommand>();
	const auto answers = vehicle.reader<px4_sitl::VehicleCommandAck>();
	const auto landing = vehicle.reader<px4_sitl::VehicleLandDetected>();
	Controls controls{(std::filesystem::path(options.folder).parent_path() / "commands.csv").string()};

	px4_sitl::Result result = vehicle.start(options);
	bool ready = false, has_flown = false;
	auto next = Clock::now(), second = next;
	int steps = 0;

	for (uint64_t time = 4000; result == px4_sitl::Result::Ok && !stop; time += 4000) {
		quadrotor.step();
		result = vehicle.step(time);

		if (result != px4_sitl::Result::Ok) { break; }

		steps++;

		// As fast as it goes until PX4 is ready, then in the pace of reality
		const auto wall = Clock::now();
		const bool armed = status.latest().arming_state == 2;
		ready |= status.latest().pre_flight_checks_pass;
		has_flown |= armed && !quadrotor.stands();
		next = ready ? std::max(next + std::chrono::milliseconds(4), wall - std::chrono::milliseconds(50)) : wall;
		std::this_thread::sleep_until(next);

		const std::lock_guard<std::mutex> lock(mutex);
		state.position_ned_m = quadrotor.position_ned_m();
		state.motors = quadrotor.motors();

		for (int i = 0; i < 4; i++) { state.attitude[i] = quadrotor.attitude()[i]; }

		state.in_the_air = armed && !quadrotor.stands();
		state.has_target &= state.in_the_air;
		state.height_m = position.latest().z_valid ? -position.latest().z : 0.f;
		state.simulated_s = static_cast<float>(static_cast<double>(time) * 1e-6);
		const auto send = controls.update(time, status.latest(), quadrotor.stands(), landing.latest().landed, state, requested, answers);
		requested = Action::None;

		if (send) { commands.write(*send); }

		state.text = armed ? name_of(status.latest().nav_state) : state.completed == 4 && has_flown ? "Landed" :
			     state.enabled == Action::Takeoff ? "Ready for takeoff" : has_flown ? "Disarmed" : "Getting ready";

		if (!state.error.empty()) { state.text = state.error; }

		if (wall - second > std::chrono::milliseconds(500)) {
			state.pace = static_cast<float>(steps) * Quadrotor::DT / std::chrono::duration<float>(wall - second).count();
			second = wall;
			steps = 0;
		}
	}

	if (result != px4_sitl::Result::Ok) {
		const std::lock_guard<std::mutex> lock(mutex);
		state.enabled = Action::None;
		state.text = vehicle.problem();
	}
}
