// Generated from msg/LandingTargetPose.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct landing_target_pose_s {
	uint64_t timestamp; ///< [us] Time since system start
	float x_rel; ///< [m] X/north position of target, relative to vehicle (navigation frame)
	float y_rel; ///< [m] Y/east position of target, relative to vehicle (navigation frame)
	float z_rel; ///< [m] Z/down position of target, relative to vehicle (navigation frame)
	float vx_rel; ///< [m/s] X/north velocity of target, relative to vehicle (navigation frame)
	float vy_rel; ///< [m/s] Y/east velocity of target, relative to vehicle (navigation frame)
	float vz_rel; ///< [m/s] Z/down velocity of target, relative to vehicle (navigation frame)
	float cov_x_rel; ///< [m^2] X/north position variance
	float cov_y_rel; ///< [m^2] Y/east position variance
	float cov_z_rel; ///< [m^2] Z/down position variance
	float cov_vx_rel; ///< [(m/s)^2] X/north velocity variance
	float cov_vy_rel; ///< [(m/s)^2] Y/east velocity variance
	float cov_vz_rel; ///< [(m/s)^2] Z/down velocity variance
	float x_abs; ///< [m] X/north position of target, relative to origin (navigation frame)
	float y_abs; ///< [m] Y/east position of target, relative to origin (navigation frame)
	float z_abs; ///< [m] Z/down position of target, relative to origin (navigation frame)
	bool is_static; ///< [-] Flag indicating whether the landing target is static or moving with respect to the ground
	bool rel_pos_valid; ///< [-] Flag showing whether relative position is valid
	bool rel_vel_valid; ///< [-] Flag showing whether relative velocity is valid
	bool rel_vel_ekf2_valid; ///< [-] Flag showing whether relative velocity is valid for EKF2 auxiliary velocity aiding
	bool abs_pos_valid; ///< [-] Flag showing whether absolute position is valid
	uint8_t _padding0[7];
};

PX4_MESSAGES_END

#define PX4_FIELDS_landing_target_pose "landing_target_pose:uint64_t timestamp;float x_rel;float y_rel;float z_rel;float vx_rel;float vy_rel;float vz_rel;float cov_x_rel;float cov_y_rel;float cov_z_rel;float cov_vx_rel;float cov_vy_rel;float cov_vz_rel;float x_abs;float y_abs;float z_abs;bool is_static;bool rel_pos_valid;bool rel_vel_valid;bool rel_vel_ekf2_valid;bool abs_pos_valid;uint8_t[7] _padding0;"

PX4_TOPIC(landing_target_pose, landing_target_pose_s, 80, 2459263275u, PX4_FIELDS_landing_target_pose)
