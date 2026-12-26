// Generated from msg/versioned/GotoSetpoint.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct goto_setpoint_s {
	uint64_t timestamp; ///< [us] Time since system start
	float position[3]; ///< [m] [@frame NED] NED local world frame
	float heading; ///< (optional) [rad] [-pi,pi] from North
	float max_horizontal_speed; ///< [m/s] (optional) Maximum speed (absolute) in the NE-plane
	float max_vertical_speed; ///< [m/s] (optional) Maximum speed (absolute) in the D-axis
	float max_heading_rate; ///< [rad/s] (optional) Maximum heading rate (absolute)
	bool flag_control_heading; ///< true if heading is to be controlled
	bool flag_set_max_horizontal_speed; ///< true if setting a non-default horizontal speed limit
	bool flag_set_max_vertical_speed; ///< true if setting a non-default vertical speed limit
	bool flag_set_max_heading_rate; ///< true if setting a non-default heading rate limit
#ifdef __cplusplus

	static constexpr uint32_t MESSAGE_VERSION = 0;
#endif
};

PX4_MESSAGES_END

#ifndef __cplusplus
#define GOTO_SETPOINT_MESSAGE_VERSION 0
#endif

#define PX4_FIELDS_goto_setpoint "goto_setpoint:uint64_t timestamp;float[3] position;float heading;float max_horizontal_speed;float max_vertical_speed;float max_heading_rate;bool flag_control_heading;bool flag_set_max_horizontal_speed;bool flag_set_max_vertical_speed;bool flag_set_max_heading_rate;"

PX4_TOPIC(goto_setpoint, goto_setpoint_s, 40, 1349415265u, PX4_FIELDS_goto_setpoint)
