// Generated from msg/EstimatorStates.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct estimator_states_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	uint64_t timestamp_sample; ///< the timestamp of the raw data (microseconds)
	float states[25]; ///< Internal filter states
	float covariances[24]; ///< Diagonal Elements of Covariance Matrix
	uint8_t n_states; ///< Number of states effectively used
	uint8_t _padding0[3];
};

PX4_MESSAGES_END

#define PX4_FIELDS_estimator_states "estimator_states:uint64_t timestamp;uint64_t timestamp_sample;float[25] states;float[24] covariances;uint8_t n_states;uint8_t[3] _padding0;"

PX4_TOPIC(estimator_states, estimator_states_s, 216, 951167960u, PX4_FIELDS_estimator_states)
