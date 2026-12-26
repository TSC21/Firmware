// Generated from msg/WheelEncoders.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct wheel_encoders_s {
	uint64_t timestamp; ///< [us] Time since system start
	int64_t encoder_counts[4]; ///< [-] Wheel position in encoder counts since boot. Positive is forward rotation; negative is reverse rotation.
	float wheel_speed[4]; ///< [rad/s] Wheel angular speed. Positive is forward rotation.
	float wheel_angle[4]; ///< [rad] Unwrapped wheel angle since boot, 2 * pi * encoder_counts / counts_per_rev
	uint32_t counts_per_rev[4]; ///< [-] Encoder counts per wheel revolution
};

PX4_MESSAGES_END

#define PX4_FIELDS_wheel_encoders "wheel_encoders:uint64_t timestamp;int64_t[4] encoder_counts;float[4] wheel_speed;float[4] wheel_angle;uint32_t[4] counts_per_rev;"

PX4_TOPIC(wheel_encoders, wheel_encoders_s, 88, 1664613574u, PX4_FIELDS_wheel_encoders)
