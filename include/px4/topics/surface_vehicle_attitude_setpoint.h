// Generated from msg/SurfaceVehicleAttitudeSetpoint.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct surface_vehicle_attitude_setpoint_s {
	uint64_t timestamp; ///< [us] Time since system start
	float yaw_setpoint; ///< [rad] [@range -inf, inf] [@frame NED] Yaw setpoint
	uint8_t _padding0[4];
};

PX4_MESSAGES_END

#define PX4_FIELDS_surface_vehicle_attitude_setpoint "surface_vehicle_attitude_setpoint:uint64_t timestamp;float yaw_setpoint;uint8_t[4] _padding0;"

PX4_TOPIC(surface_vehicle_attitude_setpoint, surface_vehicle_attitude_setpoint_s, 16, 782201366u, PX4_FIELDS_surface_vehicle_attitude_setpoint)
