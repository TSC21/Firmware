// Generated from msg/LandingGearWheel.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct landing_gear_wheel_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	float normalized_wheel_setpoint; ///< negative is turning left, positive turning right [-1, 1]
	uint8_t _padding0[4];
};

PX4_MESSAGES_END

#define PX4_FIELDS_landing_gear_wheel "landing_gear_wheel:uint64_t timestamp;float normalized_wheel_setpoint;uint8_t[4] _padding0;"

PX4_TOPIC(landing_gear_wheel, landing_gear_wheel_s, 16, 449223948u, PX4_FIELDS_landing_gear_wheel)
