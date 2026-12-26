// Generated from msg/EstimatorBias3d.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct estimator_bias3d_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	uint64_t timestamp_sample; ///< the timestamp of the raw data (microseconds)
	uint32_t device_id; ///< unique device ID for the sensor that does not change between power cycles
	float bias[3]; ///< estimated barometric altitude bias (m)
	float bias_var[3]; ///< estimated barometric altitude bias variance (m^2)
	float innov[3]; ///< innovation of the last measurement fusion (m)
	float innov_var[3]; ///< innovation variance of the last measurement fusion (m^2)
	float innov_test_ratio[3]; ///< normalized innovation squared test ratio
};

PX4_MESSAGES_END

#define PX4_FIELDS_estimator_bias3d "estimator_bias3d:uint64_t timestamp;uint64_t timestamp_sample;uint32_t device_id;float[3] bias;float[3] bias_var;float[3] innov;float[3] innov_var;float[3] innov_test_ratio;"

PX4_TOPIC(estimator_bias3d, estimator_bias3d_s, 80, 3792341590u, PX4_FIELDS_estimator_bias3d)
PX4_TOPIC(estimator_ev_pos_bias, estimator_bias3d_s, 80, 3792341590u, PX4_FIELDS_estimator_bias3d)
