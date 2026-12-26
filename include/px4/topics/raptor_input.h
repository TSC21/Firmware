// Generated from msg/versioned/RaptorInput.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct raptor_input_s {
	uint64_t timestamp; ///< [us] Time since system start
	uint64_t timestamp_sample; ///< [us] Sampling timestamp of the data this control response is based on
	float position[3]; ///< [m] [@frame FLU] Position of the vehicle_local_position frame
	float orientation[4]; ///< [-] Orientation in the vehicle_attitude frame but using the FLU convention as a unit quaternion (w, x, y, z)
	float linear_velocity[3]; ///< [m/s] [@frame FLU] Linear velocity in the vehicle_local_position frame
	float angular_velocity[3]; ///< [rad/s]  [@frame FLU] Angular velocity in the body frame
	float previous_action[4]; ///< [@range -1, 1] Previous action. Motor commands normalized to [-1, 1]
	bool active; ///< Signals if the policy is active (aka publishing actuator_motors)
	uint8_t _padding0[3];
#ifdef __cplusplus

	static constexpr uint32_t MESSAGE_VERSION = 0;
	static constexpr uint8_t ACTION_DIM = 4; ///< Policy output dimensionality (for quadrotors)
#endif
};

PX4_MESSAGES_END

#ifndef __cplusplus
#define RAPTOR_INPUT_MESSAGE_VERSION 0
#define RAPTOR_INPUT_ACTION_DIM 4
#endif

#define PX4_FIELDS_raptor_input "raptor_input:uint64_t timestamp;uint64_t timestamp_sample;float[3] position;float[4] orientation;float[3] linear_velocity;float[3] angular_velocity;float[4] previous_action;bool active;uint8_t[3] _padding0;"

PX4_TOPIC(raptor_input, raptor_input_s, 88, 4000771376u, PX4_FIELDS_raptor_input)
