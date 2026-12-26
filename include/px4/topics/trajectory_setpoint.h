// Generated from msg/versioned/TrajectorySetpoint.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct trajectory_setpoint_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	float position[3]; ///< in meters
	float velocity[3]; ///< in meters/second
	float acceleration[3]; ///< in meters/second^2
	float jerk[3]; ///< in meters/second^3 (for logging only)
	float yaw; ///< euler angle of desired attitude in radians -PI..+PI
	float yawspeed; ///< angular velocity around NED frame z-axis in radians/second
#ifdef __cplusplus

	static constexpr uint32_t MESSAGE_VERSION = 0;
#endif
};

PX4_MESSAGES_END

#ifndef __cplusplus
#define TRAJECTORY_SETPOINT_MESSAGE_VERSION 0
#endif

#define PX4_FIELDS_trajectory_setpoint "trajectory_setpoint:uint64_t timestamp;float[3] position;float[3] velocity;float[3] acceleration;float[3] jerk;float yaw;float yawspeed;"

PX4_TOPIC(trajectory_setpoint, trajectory_setpoint_s, 64, 4128550110u, PX4_FIELDS_trajectory_setpoint)
