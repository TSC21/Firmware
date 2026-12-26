// Generated from msg/EstimatorAidSource3d.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct estimator_aid_source3d_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	uint64_t timestamp_sample; ///< the timestamp of the raw data (microseconds)
	uint64_t time_last_fuse;
	uint32_t device_id;
	float observation[3];
	float observation_variance[3];
	float innovation[3];
	float innovation_filtered[3];
	float innovation_variance[3];
	float test_ratio[3]; ///< normalized innovation squared
	float test_ratio_filtered[3]; ///< signed filtered test ratio
	uint8_t estimator_instance;
	bool innovation_rejected; ///< true if the observation has been rejected
	bool fused; ///< true if the sample was successfully fused
	uint8_t _padding0[5];
};

PX4_MESSAGES_END

#define PX4_FIELDS_estimator_aid_source3d "estimator_aid_source3d:uint64_t timestamp;uint64_t timestamp_sample;uint64_t time_last_fuse;uint32_t device_id;float[3] observation;float[3] observation_variance;float[3] innovation;float[3] innovation_filtered;float[3] innovation_variance;float[3] test_ratio;float[3] test_ratio_filtered;uint8_t estimator_instance;bool innovation_rejected;bool fused;uint8_t[5] _padding0;"

PX4_TOPIC(estimator_aid_src_ev_vel, estimator_aid_source3d_s, 120, 798949413u, PX4_FIELDS_estimator_aid_source3d)
PX4_TOPIC(estimator_aid_src_gnss_vel, estimator_aid_source3d_s, 120, 798949413u, PX4_FIELDS_estimator_aid_source3d)
PX4_TOPIC(estimator_aid_src_gravity, estimator_aid_source3d_s, 120, 798949413u, PX4_FIELDS_estimator_aid_source3d)
PX4_TOPIC(estimator_aid_src_mag, estimator_aid_source3d_s, 120, 798949413u, PX4_FIELDS_estimator_aid_source3d)
