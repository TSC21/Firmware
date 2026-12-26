// Generated from msg/NeuralControl.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct neural_control_s {
	uint64_t timestamp; ///< [us] Time since system start
	float observation[15]; ///< Observation vector (pos error (3), att (6d), lin vel (3), ang vel (3))
	float network_output[4]; ///< Output from neural network
	int32_t controller_time; ///< [us] Time spent from input to output
	int32_t inference_time; ///< [us] Time spent for NN inference
	uint8_t _padding0[4];
};

PX4_MESSAGES_END

#define PX4_FIELDS_neural_control "neural_control:uint64_t timestamp;float[15] observation;float[4] network_output;int32_t controller_time;int32_t inference_time;uint8_t[4] _padding0;"

PX4_TOPIC(neural_control, neural_control_s, 96, 20715694u, PX4_FIELDS_neural_control)
