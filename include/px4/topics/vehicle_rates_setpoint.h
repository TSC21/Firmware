// Generated from msg/versioned/VehicleRatesSetpoint.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct vehicle_rates_setpoint_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	float roll; ///< [rad/s] roll rate setpoint
	float pitch; ///< [rad/s] pitch rate setpoint
	float yaw; ///< [rad/s] yaw rate setpoint
	float thrust_body[3]; ///< Normalized thrust command in body NED frame [-1,1]
	bool reset_integral; ///< Reset roll/pitch/yaw integrals (navigation logic change)
	uint8_t _padding0[7];
#ifdef __cplusplus

	static constexpr uint32_t MESSAGE_VERSION = 0;
#endif
};

PX4_MESSAGES_END

#ifndef __cplusplus
#define VEHICLE_RATES_SETPOINT_MESSAGE_VERSION 0
#endif

#define PX4_FIELDS_vehicle_rates_setpoint "vehicle_rates_setpoint:uint64_t timestamp;float roll;float pitch;float yaw;float[3] thrust_body;bool reset_integral;uint8_t[7] _padding0;"

PX4_TOPIC(vehicle_rates_setpoint, vehicle_rates_setpoint_s, 40, 2040078695u, PX4_FIELDS_vehicle_rates_setpoint)
