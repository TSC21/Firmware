// Generated from msg/versioned/ActuatorMotors.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct actuator_motors_s {
	uint64_t timestamp; ///< [us] Time since system start
	uint64_t timestamp_sample; ///< [us] Sampling timestamp of the data this control response is based on
	float control[12]; ///< [@range -1, 1] Normalized thrust. Where 1 means maximum positive thrust, -1 maximum negative (if not supported by the output, <0 maps to NaN). NaN maps to disarmed (stop the motors)
	uint16_t reversible_flags; ///< [-] Bitset indicating which motors are configured to be reversible
	uint8_t _padding0[6];
#ifdef __cplusplus

	static constexpr uint32_t MESSAGE_VERSION = 0;
	static constexpr uint8_t ACTUATOR_FUNCTION_MOTOR1 = 101; ///< output_functions.yaml Motor.start
	static constexpr uint8_t NUM_CONTROLS = 12; ///< output_functions.yaml Motor.count
#endif
};

PX4_MESSAGES_END

#ifndef __cplusplus
#define ACTUATOR_MOTORS_MESSAGE_VERSION 0
#define ACTUATOR_MOTORS_ACTUATOR_FUNCTION_MOTOR1 101
#define ACTUATOR_MOTORS_NUM_CONTROLS 12
#endif

#define PX4_FIELDS_actuator_motors "actuator_motors:uint64_t timestamp;uint64_t timestamp_sample;float[12] control;uint16_t reversible_flags;uint8_t[6] _padding0;"

PX4_TOPIC(actuator_motors, actuator_motors_s, 72, 3401338181u, PX4_FIELDS_actuator_motors)
