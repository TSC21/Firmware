// Generated from msg/versioned/ActuatorServos.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct actuator_servos_s {
	uint64_t timestamp; ///< [us] Time since system start
	uint64_t timestamp_sample; ///< [us] Sampling timestamp of the data this control response is based on
	float control[15]; ///< [-] [@range -1, 1] Normalized output. 1 means maximum positive position. -1 maximum negative position (if not supported by the output, <0 maps to NaN). NaN maps to disarmed.
	uint8_t _padding0[4];
#ifdef __cplusplus

	static constexpr uint32_t MESSAGE_VERSION = 1;
	static constexpr uint8_t NUM_CONTROLS = 15;
#endif
};

PX4_MESSAGES_END

#ifndef __cplusplus
#define ACTUATOR_SERVOS_MESSAGE_VERSION 1
#define ACTUATOR_SERVOS_NUM_CONTROLS 15
#endif

#define PX4_FIELDS_actuator_servos "actuator_servos:uint64_t timestamp;uint64_t timestamp_sample;float[15] control;uint8_t[4] _padding0;"

PX4_TOPIC(actuator_servos, actuator_servos_s, 80, 2364752108u, PX4_FIELDS_actuator_servos)
