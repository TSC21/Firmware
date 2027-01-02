/** Four in-app controls. PX4 and the vehicle model must confirm each step before the next becomes available. */
#pragma once

#include "flight.hpp"
#include "quadrotor.hpp"

#include <chrono>
#include <cmath>
#include <fstream>
#include <iomanip>
#include <optional>

class Controls
{
	using Command = px4_sitl::VehicleCommand;
	using Action = Flight::Action;
	using Status = px4_sitl::VehicleStatus;
	static constexpr uint32_t REPOSITION = 192; // VEHICLE_CMD_DO_REPOSITION
	static constexpr uint8_t HOLD = 4;
	static constexpr uint8_t IN_PROGRESS = 5;

public:
	explicit Controls(const std::string &path) : trace(path)
	{
		trace << "wall_s,sim_us,event,action,command,result,armed,nav,grounded,landed,north_m,east_m,height_m,latitude,longitude" << std::endl;
	}

	/** Called only by the simulation thread, after each completed step. The returned command goes into the next one. */
	template<typename Answers>
	std::optional<Command> update(uint64_t now, const Status &status, bool standing, bool landed, Flight::State &state,
				      Action request, const Answers &answers)
	{
		const bool armed = status.arming_state == Status::ARMED;
		const auto record = [&](const char *event, int result = -1) {
			const auto t = std::chrono::system_clock::now().time_since_epoch();
			trace << std::fixed << std::setprecision(6) << std::chrono::duration<double>(t).count() << ',' << now << ',' << event << ','
			      << state.completed << ',' << pending.command << ',' << result << ',' << armed << ',' << unsigned(status.nav_state)
			      << ',' << standing << ',' << landed << ',' << state.position_ned_m[0] << ',' << state.position_ned_m[1]
			      << ',' << state.height_m << ',' << pending.param5 << ',' << pending.param6 << std::endl;
		};

		const auto send = [&](const Command & command) {
			pending = command;
			waiting = true;
			sent = now;
			record("send");
			return command;
		};

		state.enabled = Action::None;

		if (!state.error.empty() || state.completed >= 4) { return {}; }

		if (now >= next_record) {
			record("state");
			next_record = now + 250000;
		}

		if (status.failsafe && armed) {
			state.error = "Failsafe";
			record("failsafe");
			return {};
		}

		for (const auto &ack : answers) {
			if (!waiting || ack.command != pending.command) { continue; }

			record("ack", ack.result);

			if (ack.result == IN_PROGRESS) { continue; }

			waiting = false;

			if (ack.result != 0) {
				state.error = "Rejected (" + std::to_string(ack.result) + ")";
				return {};
			}

			// As in examples/pilot.hpp, enter takeoff mode first. Only an accepted response permits arming.
			if (pending.command == Command::TAKE_OFF) {
				Command arm;
				arm.command = Command::ARM;
				arm.param1 = 1.f;
				arm.param2 = 0.f; // normal arming checks
				return send(arm);
			}

			if (pending.command == REPOSITION) {
				state.target_ned_m = Quadrotor::position_of(pending.param5, pending.param6);
				state.has_target = true;
			}

			accepted = true;
		}

		if (waiting && now - sent > 5000000) {
			state.error = "No response";
			record("timeout");
			return {};
		}

		if (accepted) {
			const float distance = std::hypot(state.position_ned_m[0] - state.target_ned_m[0], state.position_ned_m[1] - state.target_ned_m[1]);
			const bool hovering = armed && state.in_the_air && status.nav_state == HOLD;
			bool complete = false;

			switch (active) {
			case Action::Takeoff: complete = hovering && state.height_m > 1.4f; break;

			case Action::Out:
			case Action::Back: complete = hovering && state.has_target && distance < 0.85f; break;

			case Action::Land: complete = !armed && standing && landed; break;

			case Action::None: break;
			}

			if (complete) {
				record("complete");
				state.completed++;
				active = Action::None;
				accepted = false;

			} else if (now - sent > 30000000) {
				state.error = "Flight timeout";
				record("timeout");
			}
		}

		if (active != Action::None || state.completed >= 4) { return {}; }

		// Let the estimator settle. Acknowledgements alone do not establish lift, arrival, or landing.
		const bool ready = state.completed == 0 ? (!armed && standing && status.pre_flight_checks_pass && now >= 12000000)
				   : (armed && state.in_the_air && status.nav_state == HOLD);

		if (!ready) { return {}; }

		state.enabled = static_cast<Action>(state.completed);

		if (request != state.enabled) { return {}; }

		state.enabled = Action::None;
		active = request;
		Command command;

		switch (request) {
		case Action::Takeoff: command.command = Command::TAKE_OFF; break;

		case Action::Out:
		case Action::Back: {
				const bool outward = request == Action::Out;
				command.command = REPOSITION;
				command.param1 = -1.f;
				command.param2 = 1.f; // enter Hold and set a target
				command.param4 = outward ? 0.174532925f : 0.f; // radians
				command.param5 = outward ? 47.39780 : 47.397742;
				command.param6 = outward ? 8.54561 : 8.545594;
				command.param7 = 490.f; // m AMSL
			}
			break;

		case Action::Land: command.command = Command::LAND; break;

		case Action::None: return {};
		}

		return send(command);
	}

private:
	std::ofstream trace;
	Command pending{};
	Action active{Action::None};
	uint64_t sent{}, next_record{};
	bool waiting{}, accepted{};
};
