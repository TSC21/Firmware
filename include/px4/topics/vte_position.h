// Generated from msg/VtePosition.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct vte_position_s {
	uint64_t timestamp; ///< [us] Time since system start
	float rel_pos[3]; ///< [m] [@frame NED] Target position relative to vehicle
	float vel_uav[3]; ///< [m/s] [@frame NED] Vehicle velocity
	float vel_target[3]; ///< [m/s] [@frame NED] Target velocity
	float bias[3]; ///< [m] [@frame NED] GNSS bias between vehicle and target receivers
	float acc_target[3]; ///< [m/s^2] [@frame NED] Target acceleration
	float cov_rel_pos[3]; ///< [m^2] [@frame NED] Variance of rel_pos
	float cov_vel_uav[3]; ///< [(m/s)^2] [@frame NED] Variance of vel_uav
	float cov_bias[3]; ///< [m^2] [@frame NED] Variance of bias
	float cov_vel_target[3]; ///< [(m/s)^2] [@frame NED] Variance of vel_target
	float cov_acc_target[3]; ///< [(m/s^2)^2] [@frame NED] Variance of acc_target
	bool rel_pos_valid; ///< [-] Relative position estimate valid
	bool rel_vel_valid; ///< [-] Relative velocity estimate valid
	uint8_t _padding0[6];
};

PX4_MESSAGES_END

#define PX4_FIELDS_vte_position "vte_position:uint64_t timestamp;float[3] rel_pos;float[3] vel_uav;float[3] vel_target;float[3] bias;float[3] acc_target;float[3] cov_rel_pos;float[3] cov_vel_uav;float[3] cov_bias;float[3] cov_vel_target;float[3] cov_acc_target;bool rel_pos_valid;bool rel_vel_valid;uint8_t[6] _padding0;"

PX4_TOPIC(vte_position, vte_position_s, 136, 3813084311u, PX4_FIELDS_vte_position)
