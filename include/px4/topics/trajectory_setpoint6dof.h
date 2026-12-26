// Generated from msg/TrajectorySetpoint6dof.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct trajectory_setpoint6dof_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	float position[3]; ///< in meters
	float velocity[3]; ///< in meters/second
	float acceleration[3]; ///< in meters/second^2
	float jerk[3]; ///< in meters/second^3 (for logging only)
	float quaternion[4]; ///< unit quaternion
	float angular_velocity[3]; ///< angular velocity in radians/second
	uint8_t _padding0[4];
};

PX4_MESSAGES_END

#define PX4_FIELDS_trajectory_setpoint6dof "trajectory_setpoint6dof:uint64_t timestamp;float[3] position;float[3] velocity;float[3] acceleration;float[3] jerk;float[4] quaternion;float[3] angular_velocity;uint8_t[4] _padding0;"

PX4_TOPIC(trajectory_setpoint6dof, trajectory_setpoint6dof_s, 88, 1897515290u, PX4_FIELDS_trajectory_setpoint6dof)
