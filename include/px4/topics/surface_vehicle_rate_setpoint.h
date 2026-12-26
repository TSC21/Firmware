// Generated from msg/SurfaceVehicleRateSetpoint.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct surface_vehicle_rate_setpoint_s {
	uint64_t timestamp; ///< [us] Time since system start
	float yaw_rate_setpoint; ///< [rad/s] [@range -inf, inf] [@frame NED] Yaw rate setpoint
	uint8_t _padding0[4];
};

PX4_MESSAGES_END

#define PX4_FIELDS_surface_vehicle_rate_setpoint "surface_vehicle_rate_setpoint:uint64_t timestamp;float yaw_rate_setpoint;uint8_t[4] _padding0;"

PX4_TOPIC(surface_vehicle_rate_setpoint, surface_vehicle_rate_setpoint_s, 16, 2027277143u, PX4_FIELDS_surface_vehicle_rate_setpoint)
