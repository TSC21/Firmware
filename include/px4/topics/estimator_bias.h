// Generated from msg/EstimatorBias.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct estimator_bias_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	uint64_t timestamp_sample; ///< the timestamp of the raw data (microseconds)
	uint32_t device_id; ///< unique device ID for the sensor that does not change between power cycles
	float bias; ///< estimated barometric altitude bias (m)
	float bias_var; ///< estimated barometric altitude bias variance (m^2)
	float innov; ///< innovation of the last measurement fusion (m)
	float innov_var; ///< innovation variance of the last measurement fusion (m^2)
	float innov_test_ratio; ///< normalized innovation squared test ratio
};

PX4_MESSAGES_END

#define PX4_FIELDS_estimator_bias "estimator_bias:uint64_t timestamp;uint64_t timestamp_sample;uint32_t device_id;float bias;float bias_var;float innov;float innov_var;float innov_test_ratio;"

PX4_TOPIC(estimator_baro_bias, estimator_bias_s, 40, 342387875u, PX4_FIELDS_estimator_bias)
PX4_TOPIC(estimator_gnss_hgt_bias, estimator_bias_s, 40, 342387875u, PX4_FIELDS_estimator_bias)
