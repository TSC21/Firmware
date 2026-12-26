// Generated from msg/VteOrientation.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct vte_orientation_s {
	uint64_t timestamp; ///< [us] Time since system start
	float yaw; ///< [rad] [@frame NED] Target yaw angle
	float cov_yaw; ///< [rad^2] Variance of yaw
	float yaw_rate; ///< [rad/s] [@frame NED] Target yaw rate
	float cov_yaw_rate; ///< [(rad/s)^2] Variance of yaw_rate
	bool orientation_valid; ///< [-] Relative orientation estimate valid
	uint8_t _padding0[7];
};

PX4_MESSAGES_END

#define PX4_FIELDS_vte_orientation "vte_orientation:uint64_t timestamp;float yaw;float cov_yaw;float yaw_rate;float cov_yaw_rate;bool orientation_valid;uint8_t[7] _padding0;"

PX4_TOPIC(vte_orientation, vte_orientation_s, 32, 3504836006u, PX4_FIELDS_vte_orientation)
