// Generated from msg/EstimatorAidSource2d.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct estimator_aid_source2d_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	uint64_t timestamp_sample; ///< the timestamp of the raw data (microseconds)
	uint64_t time_last_fuse;
	double observation[2];
	uint32_t device_id;
	float observation_variance[2];
	float innovation[2];
	float innovation_filtered[2];
	float innovation_variance[2];
	float test_ratio[2]; ///< normalized innovation squared
	float test_ratio_filtered[2]; ///< signed filtered test ratio
	uint8_t estimator_instance;
	bool innovation_rejected; ///< true if the observation has been rejected
	bool fused; ///< true if the sample was successfully fused
	uint8_t _padding0[1];
};

PX4_MESSAGES_END

#define PX4_FIELDS_estimator_aid_source2d "estimator_aid_source2d:uint64_t timestamp;uint64_t timestamp_sample;uint64_t time_last_fuse;double[2] observation;uint32_t device_id;float[2] observation_variance;float[2] innovation;float[2] innovation_filtered;float[2] innovation_variance;float[2] test_ratio;float[2] test_ratio_filtered;uint8_t estimator_instance;bool innovation_rejected;bool fused;uint8_t[1] _padding0;"

PX4_TOPIC(estimator_aid_src_ev_pos, estimator_aid_source2d_s, 96, 2002376771u, PX4_FIELDS_estimator_aid_source2d)
PX4_TOPIC(estimator_aid_src_fake_pos, estimator_aid_source2d_s, 96, 2002376771u, PX4_FIELDS_estimator_aid_source2d)
PX4_TOPIC(estimator_aid_src_gnss_pos, estimator_aid_source2d_s, 96, 2002376771u, PX4_FIELDS_estimator_aid_source2d)
PX4_TOPIC(estimator_aid_src_aux_global_position, estimator_aid_source2d_s, 96, 2002376771u, PX4_FIELDS_estimator_aid_source2d)
PX4_TOPIC(estimator_aid_src_aux_vel, estimator_aid_source2d_s, 96, 2002376771u, PX4_FIELDS_estimator_aid_source2d)
PX4_TOPIC(estimator_aid_src_optical_flow, estimator_aid_source2d_s, 96, 2002376771u, PX4_FIELDS_estimator_aid_source2d)
PX4_TOPIC(estimator_aid_src_drag, estimator_aid_source2d_s, 96, 2002376771u, PX4_FIELDS_estimator_aid_source2d)
