// Generated from msg/versioned/LateralControlConfiguration.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct lateral_control_configuration_s {
	uint64_t timestamp; ///< [us] Time since system start
	float lateral_accel_max; ///< [m/s^2] Currently maps to a maximum roll angle, accel_max = tan(roll_max) * GRAVITY
	uint8_t _padding0[4];
#ifdef __cplusplus

	static constexpr uint32_t MESSAGE_VERSION = 0;
#endif
};

PX4_MESSAGES_END

#ifndef __cplusplus
#define LATERAL_CONTROL_CONFIGURATION_MESSAGE_VERSION 0
#endif

#define PX4_FIELDS_lateral_control_configuration "lateral_control_configuration:uint64_t timestamp;float lateral_accel_max;uint8_t[4] _padding0;"

PX4_TOPIC(lateral_control_configuration, lateral_control_configuration_s, 16, 4112437155u, PX4_FIELDS_lateral_control_configuration)
