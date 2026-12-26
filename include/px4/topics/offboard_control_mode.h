// Generated from msg/OffboardControlMode.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct offboard_control_mode_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	bool position;
	bool velocity;
	bool acceleration;
	bool attitude;
	bool body_rate;
	bool thrust_and_torque;
	bool direct_actuator;
	uint8_t _padding0[1];
};

PX4_MESSAGES_END

#define PX4_FIELDS_offboard_control_mode "offboard_control_mode:uint64_t timestamp;bool position;bool velocity;bool acceleration;bool attitude;bool body_rate;bool thrust_and_torque;bool direct_actuator;uint8_t[1] _padding0;"

PX4_TOPIC(offboard_control_mode, offboard_control_mode_s, 16, 804464992u, PX4_FIELDS_offboard_control_mode)
