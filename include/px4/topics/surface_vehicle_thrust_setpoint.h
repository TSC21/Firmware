// Generated from msg/SurfaceVehicleThrustSetpoint.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct surface_vehicle_thrust_setpoint_s {
	uint64_t timestamp; ///< [us] Time since system start
	float x; ///< [-] [@range -1 (Backwards), 1 (Forwards)] [@frame Body] Normalized thrust setpoint along the body X axis
	float y; ///< [-] [@range -1 (Left), 1 (Right)] [@frame Body] [@invalid NaN If not omnidirectional] Omnidirectional vehicles only: Normalized thrust setpoint along the body Y axis
};

PX4_MESSAGES_END

#define PX4_FIELDS_surface_vehicle_thrust_setpoint "surface_vehicle_thrust_setpoint:uint64_t timestamp;float x;float y;"

PX4_TOPIC(surface_vehicle_thrust_setpoint, surface_vehicle_thrust_setpoint_s, 16, 4037021938u, PX4_FIELDS_surface_vehicle_thrust_setpoint)
