// Generated from msg/ActuatorServosTrim.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct actuator_servos_trim_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	float trim[15]; ///< range: [-1, 1]
	uint8_t _padding0[4];
#ifdef __cplusplus

	static constexpr uint8_t NUM_CONTROLS = 15;
#endif
};

PX4_MESSAGES_END

#ifndef __cplusplus
#define ACTUATOR_SERVOS_TRIM_NUM_CONTROLS 15
#endif

#define PX4_FIELDS_actuator_servos_trim "actuator_servos_trim:uint64_t timestamp;float[15] trim;uint8_t[4] _padding0;"

PX4_TOPIC(actuator_servos_trim, actuator_servos_trim_s, 72, 2791529850u, PX4_FIELDS_actuator_servos_trim)
