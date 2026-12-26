// Generated from msg/SurfaceVehiclePositionSetpoint.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct surface_vehicle_position_setpoint_s {
	uint64_t timestamp; ///< [us] Time since system start
	float target_ned[2]; ///< [m] [@range -inf, inf] [@frame NED] [@invalid NaN No target; the position controller stays idle] Target position
	float start_ned[2]; ///< [m] [@range -inf, inf] [@frame NED] [@invalid NaN Defaults to the vehicle position when the setpoint is received] Start position of the desired track towards target_ned
	float cruising_speed; ///< [m/s] [@range -inf, inf] [@invalid NaN Defaults to maximum speed] Cruising speed; a negative value drives the rover in reverse (rear first) towards target_ned
	float arrival_speed; ///< [m/s] [@range 0, inf] [@invalid NaN Defaults to 0] Speed magnitude to arrive at the target with, independent of the direction of travel
	float yaw; ///< [rad] [@range -pi, pi] [@frame NED] [@invalid NaN Not considered] Currently unused. Only for omnidirectional vehicles: vehicle yaw during travel.
	uint8_t _padding0[4];
};

PX4_MESSAGES_END

#define PX4_FIELDS_surface_vehicle_position_setpoint "surface_vehicle_position_setpoint:uint64_t timestamp;float[2] target_ned;float[2] start_ned;float cruising_speed;float arrival_speed;float yaw;uint8_t[4] _padding0;"

PX4_TOPIC(surface_vehicle_position_setpoint, surface_vehicle_position_setpoint_s, 40, 4142699215u, PX4_FIELDS_surface_vehicle_position_setpoint)
