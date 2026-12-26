// Generated from msg/YawEstimatorStatus.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct yaw_estimator_status_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	uint64_t timestamp_sample; ///< the timestamp of the raw data (microseconds)
	float yaw_composite; ///< composite yaw from GSF (rad)
	float yaw_variance; ///< composite yaw variance from GSF (rad^2)
	float yaw[5]; ///< yaw estimate for each model in the filter bank (rad)
	float innov_vn[5]; ///< North velocity innovation for each model in the filter bank (m/s)
	float innov_ve[5]; ///< East velocity innovation for each model in the filter bank (m/s)
	float weight[5]; ///< weighting for each model in the filter bank
	bool yaw_composite_valid;
	uint8_t _padding0[7];
};

PX4_MESSAGES_END

#define PX4_FIELDS_yaw_estimator_status "yaw_estimator_status:uint64_t timestamp;uint64_t timestamp_sample;float yaw_composite;float yaw_variance;float[5] yaw;float[5] innov_vn;float[5] innov_ve;float[5] weight;bool yaw_composite_valid;uint8_t[7] _padding0;"

PX4_TOPIC(yaw_estimator_status, yaw_estimator_status_s, 112, 3686949170u, PX4_FIELDS_yaw_estimator_status)
