// Generated from msg/EstimatorAidSource1d.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct estimator_aid_source1d_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	uint64_t timestamp_sample; ///< the timestamp of the raw data (microseconds)
	uint64_t time_last_fuse;
	uint32_t device_id;
	float observation;
	float observation_variance;
	float innovation;
	float innovation_filtered;
	float innovation_variance;
	float test_ratio; ///< normalized innovation squared
	float test_ratio_filtered; ///< signed filtered test ratio
	uint8_t estimator_instance;
	bool innovation_rejected; ///< true if the observation has been rejected
	bool fused; ///< true if the sample was successfully fused
	uint8_t _padding0[5];
};

PX4_MESSAGES_END

#define PX4_FIELDS_estimator_aid_source1d "estimator_aid_source1d:uint64_t timestamp;uint64_t timestamp_sample;uint64_t time_last_fuse;uint32_t device_id;float observation;float observation_variance;float innovation;float innovation_filtered;float innovation_variance;float test_ratio;float test_ratio_filtered;uint8_t estimator_instance;bool innovation_rejected;bool fused;uint8_t[5] _padding0;"

PX4_TOPIC(estimator_aid_src_baro_hgt, estimator_aid_source1d_s, 64, 4008362038u, PX4_FIELDS_estimator_aid_source1d)
PX4_TOPIC(estimator_aid_src_ev_hgt, estimator_aid_source1d_s, 64, 4008362038u, PX4_FIELDS_estimator_aid_source1d)
PX4_TOPIC(estimator_aid_src_gnss_hgt, estimator_aid_source1d_s, 64, 4008362038u, PX4_FIELDS_estimator_aid_source1d)
PX4_TOPIC(estimator_aid_src_rng_hgt, estimator_aid_source1d_s, 64, 4008362038u, PX4_FIELDS_estimator_aid_source1d)
PX4_TOPIC(estimator_aid_src_ranging_beacon, estimator_aid_source1d_s, 64, 4008362038u, PX4_FIELDS_estimator_aid_source1d)
PX4_TOPIC(estimator_aid_src_airspeed, estimator_aid_source1d_s, 64, 4008362038u, PX4_FIELDS_estimator_aid_source1d)
PX4_TOPIC(estimator_aid_src_sideslip, estimator_aid_source1d_s, 64, 4008362038u, PX4_FIELDS_estimator_aid_source1d)
PX4_TOPIC(estimator_aid_src_fake_hgt, estimator_aid_source1d_s, 64, 4008362038u, PX4_FIELDS_estimator_aid_source1d)
PX4_TOPIC(estimator_aid_src_gnss_yaw, estimator_aid_source1d_s, 64, 4008362038u, PX4_FIELDS_estimator_aid_source1d)
PX4_TOPIC(estimator_aid_src_ev_yaw, estimator_aid_source1d_s, 64, 4008362038u, PX4_FIELDS_estimator_aid_source1d)
