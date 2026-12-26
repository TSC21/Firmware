// Generated from msg/FollowTargetEstimator.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct follow_target_estimator_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	uint64_t last_filter_reset_timestamp; ///< time of last filter reset (microseconds)
	double lat_est; ///< Estimated target latitude
	double lon_est; ///< Estimated target longitude
	uint64_t prediction_count;
	uint64_t fusion_count;
	float alt_est; ///< Estimated target altitude
	float pos_est[3]; ///< Estimated target NED position (m)
	float vel_est[3]; ///< Estimated target NED velocity (m/s)
	float acc_est[3]; ///< Estimated target NED acceleration (m^2/s)
	bool valid; ///< True if estimator states are okay to be used
	bool stale; ///< True if estimator stopped receiving follow_target messages for some time. The estimate can still be valid, though it might be inaccurate.
	uint8_t _padding0[6];
};

PX4_MESSAGES_END

#define PX4_FIELDS_follow_target_estimator "follow_target_estimator:uint64_t timestamp;uint64_t last_filter_reset_timestamp;double lat_est;double lon_est;uint64_t prediction_count;uint64_t fusion_count;float alt_est;float[3] pos_est;float[3] vel_est;float[3] acc_est;bool valid;bool stale;uint8_t[6] _padding0;"

PX4_TOPIC(follow_target_estimator, follow_target_estimator_s, 96, 3388490069u, PX4_FIELDS_follow_target_estimator)
