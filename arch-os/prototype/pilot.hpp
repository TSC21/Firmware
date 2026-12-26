/** Takes off as soon as PX4 says that it is ready. The structs are those that PX4 generates from its message files. */
#pragma once

#include "px4_sitl.hpp"

#define __EXPORT // the generated headers need these and <uORB/uORB.h>, nothing else
#if !defined(__BEGIN_DECLS)
#define __BEGIN_DECLS extern "C" {
#define __END_DECLS }
#endif
#include <uORB/topics/vehicle_command.h>
#include <uORB/topics/vehicle_command_ack.h>
#include <uORB/topics/vehicle_status.h>

#include <cmath>

class Pilot
{
public:
	explicit Pilot(px4_sitl::Vehicle &vehicle) : _vehicle(vehicle), _status(vehicle.subscribe<vehicle_status_s>("vehicle_status")),
		_ack(vehicle.subscribe<vehicle_command_ack_s>("vehicle_command_ack")) {}

	/** After each step */
	void take_off()
	{
		if (_phase == Phase::Waiting && _status->pre_flight_checks_pass) {
			send(vehicle_command_s::VEHICLE_CMD_NAV_TAKEOFF);
			_phase = Phase::Ordered;

		} else if (_phase == Phase::Ordered && _ack->command == vehicle_command_s::VEHICLE_CMD_NAV_TAKEOFF) {
			const bool accepted = _ack->result == vehicle_command_ack_s::VEHICLE_CMD_RESULT_ACCEPTED;

			if (accepted) { send(vehicle_command_s::VEHICLE_CMD_COMPONENT_ARM_DISARM, 1.f); }

			_phase = accepted ? Phase::Done : Phase::Waiting;
		}
	}

private:
	enum class Phase { Waiting, Ordered, Done };

	void send(uint32_t number, float param1 = NAN)
	{
		vehicle_command_s command{};
		command.command = number;
		command.param1 = param1;
		command.param2 = command.param3 = command.param4 = command.param7 = NAN;
		command.param5 = command.param6 = static_cast<double>(NAN);
		command.target_system = command.source_system = _status->system_id;
		command.target_component = command.source_component = _status->component_id;
		_vehicle.publish("vehicle_command", command);
	}

	px4_sitl::Vehicle &_vehicle;
	std::shared_ptr<const vehicle_status_s> _status;
	std::shared_ptr<const vehicle_command_ack_s> _ack;
	Phase _phase{Phase::Waiting};
};
