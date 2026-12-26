// Generated from msg/SurfaceVehicleSteeringSetpoint.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct surface_vehicle_steering_setpoint_s {
	uint64_t timestamp; ///< [us] Time since system start
	float normalized_steering_setpoint; ///< [-] [@range -1 (Left), 1 (Right)] [@frame Body] Ackermann: Normalized steering angle, Differential/Mecanum: Normalized speed difference between the left and right wheels
	uint8_t _padding0[4];
};

PX4_MESSAGES_END

#define PX4_FIELDS_surface_vehicle_steering_setpoint "surface_vehicle_steering_setpoint:uint64_t timestamp;float normalized_steering_setpoint;uint8_t[4] _padding0;"

PX4_TOPIC(surface_vehicle_steering_setpoint, surface_vehicle_steering_setpoint_s, 16, 1045651996u, PX4_FIELDS_surface_vehicle_steering_setpoint)
