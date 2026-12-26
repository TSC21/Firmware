// Generated from msg/ActuatorOutputs.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct actuator_outputs_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	uint32_t noutputs; ///< valid outputs
	float output[16]; ///< output data, in natural output units
	uint8_t _padding0[4];
#ifdef __cplusplus

	static constexpr uint8_t NUM_ACTUATOR_OUTPUTS = 16;
	static constexpr uint8_t NUM_ACTUATOR_OUTPUT_GROUPS = 4; ///< for sanity checking
#endif
};

PX4_MESSAGES_END

#ifndef __cplusplus
#define ACTUATOR_OUTPUTS_NUM_ACTUATOR_OUTPUTS 16
#define ACTUATOR_OUTPUTS_NUM_ACTUATOR_OUTPUT_GROUPS 4
#endif

#define PX4_FIELDS_actuator_outputs "actuator_outputs:uint64_t timestamp;uint32_t noutputs;float[16] output;uint8_t[4] _padding0;"

PX4_TOPIC(actuator_outputs, actuator_outputs_s, 80, 4065073771u, PX4_FIELDS_actuator_outputs)
PX4_TOPIC(actuator_outputs_sim, actuator_outputs_s, 80, 4065073771u, PX4_FIELDS_actuator_outputs)
PX4_TOPIC(actuator_outputs_debug, actuator_outputs_s, 80, 4065073771u, PX4_FIELDS_actuator_outputs)
