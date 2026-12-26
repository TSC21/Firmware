// Generated from msg/SurfaceVehicleSpeedSetpoint.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct surface_vehicle_speed_setpoint_s {
	uint64_t timestamp; ///< [us] Time since system start
	float x; ///< [m/s] [@range -inf (Backwards), inf (Forwards)] [@frame Body] Speed setpoint along the body X axis
	float y; ///< [m/s] [@range -inf (Left), inf (Right)] [@frame Body] [@invalid NaN If not omnidirectional] Omnidirectional vehicles only: Speed setpoint along the body Y axis
};

PX4_MESSAGES_END

#define PX4_FIELDS_surface_vehicle_speed_setpoint "surface_vehicle_speed_setpoint:uint64_t timestamp;float x;float y;"

PX4_TOPIC(surface_vehicle_speed_setpoint, surface_vehicle_speed_setpoint_s, 16, 4037021938u, PX4_FIELDS_surface_vehicle_speed_setpoint)
