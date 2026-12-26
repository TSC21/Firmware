// Generated from msg/SurfaceVehicleRateStatus.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct surface_vehicle_rate_status_s {
	uint64_t timestamp; ///< [us] Time since system start
	float measured_yaw_rate; ///< [rad/s] [@range -inf, inf] [@frame NED] Measured yaw rate
	float adjusted_yaw_rate_setpoint; ///< [rad/s] [@range -inf, inf] [@frame NED] Yaw rate setpoint that is being tracked (Applied slew rates)
	float pid_yaw_rate_integral; ///< [-] [@range -1, 1] Integral of the PID for the closed loop yaw rate controller
	uint8_t _padding0[4];
};

PX4_MESSAGES_END

#define PX4_FIELDS_surface_vehicle_rate_status "surface_vehicle_rate_status:uint64_t timestamp;float measured_yaw_rate;float adjusted_yaw_rate_setpoint;float pid_yaw_rate_integral;uint8_t[4] _padding0;"

PX4_TOPIC(surface_vehicle_rate_status, surface_vehicle_rate_status_s, 24, 2654514226u, PX4_FIELDS_surface_vehicle_rate_status)
