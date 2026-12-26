// Generated from msg/VteBiasInitStatus.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct vte_bias_init_status_s {
	uint64_t timestamp; ///< [us] Time since system start
	float raw_bias[3]; ///< [m] [@frame NED] Current GNSS-vision bias sample
	float filtered_bias[3]; ///< [m] [@frame NED] Low-pass filtered bias sample
	float delta_norm; ///< [m] norm(raw_bias_k - raw_bias_k-1)
	uint8_t _padding0[4];
};

PX4_MESSAGES_END

#define PX4_FIELDS_vte_bias_init_status "vte_bias_init_status:uint64_t timestamp;float[3] raw_bias;float[3] filtered_bias;float delta_norm;uint8_t[4] _padding0;"

PX4_TOPIC(vte_bias_init_status, vte_bias_init_status_s, 40, 2499626798u, PX4_FIELDS_vte_bias_init_status)
