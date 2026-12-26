// Generated from msg/versioned/VehicleAttitudeSetpoint.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct vehicle_attitude_setpoint_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	float yaw_sp_move_rate; ///< rad/s (commanded by user)
	float q_d[4]; ///< Desired quaternion for quaternion control
	float thrust_body[3]; ///< Normalized thrust command in body FRD frame [-1,1]
#ifdef __cplusplus

	static constexpr uint32_t MESSAGE_VERSION = 1;
#endif
};

PX4_MESSAGES_END

#ifndef __cplusplus
#define VEHICLE_ATTITUDE_SETPOINT_MESSAGE_VERSION 1
#endif

#define PX4_FIELDS_vehicle_attitude_setpoint "vehicle_attitude_setpoint:uint64_t timestamp;float yaw_sp_move_rate;float[4] q_d;float[3] thrust_body;"

PX4_TOPIC(vehicle_attitude_setpoint, vehicle_attitude_setpoint_s, 40, 93436762u, PX4_FIELDS_vehicle_attitude_setpoint)
PX4_TOPIC(mc_virtual_attitude_setpoint, vehicle_attitude_setpoint_s, 40, 93436762u, PX4_FIELDS_vehicle_attitude_setpoint)
PX4_TOPIC(fw_virtual_attitude_setpoint, vehicle_attitude_setpoint_s, 40, 93436762u, PX4_FIELDS_vehicle_attitude_setpoint)
