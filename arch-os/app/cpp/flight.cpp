/**
 * @file flight.cpp
 *
 * One thread steps the physics and PX4 in lockstep, 250 times per second. Orders go to PX4 as vehicle_command, what it
 * says comes back as topics.
 */
#include "flight.hpp"

#include "px4_sitl.hpp"
#include "quadrotor.hpp"

#define __EXPORT // the generated headers need these and <uORB/uORB.h>
#if !defined(__BEGIN_DECLS)
#define __BEGIN_DECLS extern "C" {
#define __END_DECLS }
#endif
#include <uORB/topics/vehicle_command.h>
#include <uORB/topics/vehicle_command_ack.h>
#include <uORB/topics/vehicle_local_position.h>
#include <uORB/topics/vehicle_status.h>

#include <atomic>
#include <chrono>
#include <mutex>
#include <thread>
#include <vector>

using Clock = std::chrono::steady_clock;

struct Flight::Implementation {
	px4_sitl::Config config;
	mutable std::mutex mutex;
	State state;                           // with the mutex
	std::vector<vehicle_command_s> orders; // with the mutex
	std::atomic<bool> stop{false};
	std::thread thread;

	void order(uint32_t number, float param1 = NAN, float param2 = NAN, float param4 = NAN, double param5 = NAN, double param6 = NAN);
	void run();
};

Flight::Flight(const std::string &px4, const std::string &etc, const std::string &folder) : _implementation(new Implementation)
{
	px4_sitl::Config &config = _implementation->config;
	config.px4 = px4;
	config.etc = etc;
	config.folder = folder;
	config.network = false;
	config.environment = {"PX4_PARAM_MIS_TAKEOFF_ALT=2.3", "PX4_PARAM_MPC_TKO_RAMP_T=1.5", "PX4_PARAM_MPC_ACC_HOR=5", "PX4_PARAM_MPC_JERK_AUTO=10"}; // m, s, m/s^2, m/s^3: a lively flight
	_implementation->thread = std::thread(&Implementation::run, _implementation.get());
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

void Flight::take_off() { _implementation->order(vehicle_command_s::VEHICLE_CMD_NAV_TAKEOFF); }

void Flight::land() { _implementation->order(vehicle_command_s::VEHICLE_CMD_NAV_LAND); }

void Flight::go_to(float north_m, float east_m)
{
	const px4_sitl::Gnss point = Quadrotor::gnss_at(north_m, east_m, 0.f);
	const State now = state();
	const float yaw_rad = std::atan2(east_m - now.position_ned_m[1], north_m - now.position_ned_m[0]);
	_implementation->order(vehicle_command_s::VEHICLE_CMD_DO_REPOSITION, -1.f, 1.f, yaw_rad, point.latitude_deg,
			       point.longitude_deg); // at PX4's own speed, in Hold
}

void Flight::Implementation::order(uint32_t number, float param1, float param2, float param4, double param5, double param6)
{
	vehicle_command_s command{};
	command.command = number;
	command.param1 = param1;
	command.param2 = param2;
	command.param4 = param4;
	command.param3 = command.param7 = NAN;
	command.param5 = param5;
	command.param6 = param6;
	const std::lock_guard<std::mutex> lock(mutex);
	orders.push_back(command);
}

static const char *name_of(uint8_t flight_mode)
{
	switch (flight_mode) {
	case vehicle_status_s::NAVIGATION_STATE_AUTO_TAKEOFF: return "Takeoff";

	case vehicle_status_s::NAVIGATION_STATE_AUTO_LOITER: return "Hold";

	case vehicle_status_s::NAVIGATION_STATE_AUTO_LAND: return "Land";

	default: return "Flying";
	}
}

void Flight::Implementation::run()
{
	const auto begin = Clock::now();
	px4_sitl::Vehicle vehicle;
	px4_sitl::Result result = vehicle.start(config);

	const auto status = vehicle.subscribe<vehicle_status_s>("vehicle_status");
	const auto position = vehicle.subscribe<vehicle_local_position_s>("vehicle_local_position");
	const auto ack = vehicle.subscribe<vehicle_command_ack_s>("vehicle_command_ack");

	Quadrotor quadrotor;
	px4_sitl::Actuators actuators;
	bool ready = false, taking_off = false;
	uint64_t last_ack = 0; // before the order to take off
	auto next = Clock::now(), second = next;
	int steps = 0;

	while (result && !stop) {
		std::vector<vehicle_command_s> now;
		{
			const std::lock_guard<std::mutex> lock(mutex);
			now.swap(orders);
		}

		// PX4 takes off when it is armed in this mode, so the second order follows when the first one is accepted
		if (taking_off && ack->timestamp != last_ack && ack->command == vehicle_command_s::VEHICLE_CMD_NAV_TAKEOFF) {
			if (ack->result == vehicle_command_ack_s::VEHICLE_CMD_RESULT_ACCEPTED) {
				order(vehicle_command_s::VEHICLE_CMD_COMPONENT_ARM_DISARM, 1.f);
			}

			taking_off = false;
		}

		for (vehicle_command_s &command : now) {
			command.target_system = command.source_system = status->system_id;
			command.target_component = command.source_component = status->component_id;
			vehicle.publish("vehicle_command", command);

			if (command.command == vehicle_command_s::VEHICLE_CMD_NAV_TAKEOFF) {
				taking_off = true;
				last_ack = ack->timestamp;
			}
		}

		result = vehicle.step(quadrotor.measure(), actuators);
		quadrotor.move(actuators);
		steps++;

		// As fast as it goes until PX4 is ready, then in the pace of reality
		const auto wall = Clock::now();
		const bool first = !ready && status->pre_flight_checks_pass;
		ready |= first;

		if (ready) {
			next = std::max(next + std::chrono::milliseconds(4), wall - std::chrono::milliseconds(50));
			std::this_thread::sleep_until(next);

		} else {
			next = wall;
		}

		const std::lock_guard<std::mutex> lock(mutex);

		for (int i = 0; i < 4; i++) {
			state.attitude[i] = quadrotor.attitude()[i];
			state.motors[i] = actuators.armed ? actuators.controls[i] : 0.f;
		}

		if (first) { state.boot_s = std::chrono::duration<float>(wall - begin).count(); }

		state.position_ned_m = quadrotor.position_ned_m();
		state.height_m = position->z_valid ? -position->z : 0.f;
		state.simulated_s = static_cast<float>(actuators.time_us * 1e-6 - 1.);
		state.can_take_off = !actuators.armed && status->pre_flight_checks_pass;
		state.in_the_air = actuators.armed && !quadrotor.stands();
		state.can_go = state.in_the_air && status->nav_state == vehicle_status_s::NAVIGATION_STATE_AUTO_LOITER;
		state.text = actuators.armed ? name_of(status->nav_state) : state.can_take_off ? "Ready for takeoff" : ready ? "Landed" : "Getting ready";

		if (wall - second > std::chrono::milliseconds(500)) {
			state.pace = steps * Quadrotor::DT / std::chrono::duration<float>(wall - second).count();
			second = wall;
			steps = 0;
		}
	}

	if (!result) {
		const std::lock_guard<std::mutex> lock(mutex);
		state.text = result.text;
	}
}
