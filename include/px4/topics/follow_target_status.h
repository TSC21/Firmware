// Generated from msg/FollowTargetStatus.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct follow_target_status_s {
	uint64_t timestamp; ///< [microseconds] time since system start
	float tracked_target_course; ///< [rad] Tracked target course in NED local frame (North is course zero)
	float follow_angle; ///< [rad] Current follow angle setting
	float orbit_angle_setpoint; ///< [rad] Current orbit angle setpoint from the smooth trajectory generator
	float angular_rate_setpoint; ///< [rad/s] Angular rate commanded from Jerk-limited Orbit Angle trajectory for Orbit Angle
	float desired_position_raw[3]; ///< [m] Raw 'idealistic' desired drone position if a drone could teleport from place to places
	float gimbal_pitch; ///< [rad] Gimbal pitch commanded to track target in the center of the frame
	bool in_emergency_ascent; ///< [bool] True when doing emergency ascent (when distance to ground is below safety altitude)
	uint8_t _padding0[7];
};

PX4_MESSAGES_END

#define PX4_FIELDS_follow_target_status "follow_target_status:uint64_t timestamp;float tracked_target_course;float follow_angle;float orbit_angle_setpoint;float angular_rate_setpoint;float[3] desired_position_raw;float gimbal_pitch;bool in_emergency_ascent;uint8_t[7] _padding0;"

PX4_TOPIC(follow_target_status, follow_target_status_s, 48, 356496172u, PX4_FIELDS_follow_target_status)
