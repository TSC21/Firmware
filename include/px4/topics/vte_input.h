// Generated from msg/VteInput.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct vte_input_s {
	uint64_t timestamp; ///< [us] Time since system start
	uint64_t timestamp_sample; ///< [us] Timestamp of the raw input data
	float acc_xyz[3]; ///< [m/s^2] [@frame NED] Downsampled UAV bias-corrected acceleration (including gravity)
	float q_att[4]; ///< [-] Downsampled UAV attitude quaternion (FRD body -> NED earth)
	uint32_t acc_sample_count; ///< [-] Number of raw samples averaged into acc_xyz this cycle
};

PX4_MESSAGES_END

#define PX4_FIELDS_vte_input "vte_input:uint64_t timestamp;uint64_t timestamp_sample;float[3] acc_xyz;float[4] q_att;uint32_t acc_sample_count;"

PX4_TOPIC(vte_input, vte_input_s, 48, 3384783768u, PX4_FIELDS_vte_input)
