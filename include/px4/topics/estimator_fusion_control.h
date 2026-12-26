// Generated from msg/EstimatorFusionControl.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct estimator_fusion_control_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	bool gps_intended[2];
	bool of_intended;
	bool ev_intended;
	bool agp_intended[4];
	bool baro_intended;
	bool rng_intended;
	bool mag_intended;
	bool aspd_intended;
	bool rngbcn_intended;
	bool gps_active[2];
	bool of_active;
	bool ev_active;
	bool agp_active[4];
	bool baro_active;
	bool rng_active;
	bool mag_active;
	bool aspd_active;
	bool rngbcn_active;
	uint8_t _padding0[6];
};

PX4_MESSAGES_END

#define PX4_FIELDS_estimator_fusion_control "estimator_fusion_control:uint64_t timestamp;bool[2] gps_intended;bool of_intended;bool ev_intended;bool[4] agp_intended;bool baro_intended;bool rng_intended;bool mag_intended;bool aspd_intended;bool rngbcn_intended;bool[2] gps_active;bool of_active;bool ev_active;bool[4] agp_active;bool baro_active;bool rng_active;bool mag_active;bool aspd_active;bool rngbcn_active;uint8_t[6] _padding0;"

PX4_TOPIC(estimator_fusion_control, estimator_fusion_control_s, 40, 1935786038u, PX4_FIELDS_estimator_fusion_control)
