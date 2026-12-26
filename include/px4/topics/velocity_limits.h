// Generated from msg/VelocityLimits.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct velocity_limits_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	float horizontal_velocity; ///< [m/s]
	float vertical_velocity; ///< [m/s]
	float yaw_rate; ///< [rad/s]
	uint8_t _padding0[4];
};

PX4_MESSAGES_END

#define PX4_FIELDS_velocity_limits "velocity_limits:uint64_t timestamp;float horizontal_velocity;float vertical_velocity;float yaw_rate;uint8_t[4] _padding0;"

PX4_TOPIC(velocity_limits, velocity_limits_s, 24, 2162289444u, PX4_FIELDS_velocity_limits)
