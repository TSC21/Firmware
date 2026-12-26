// Generated from msg/ActuatorArmed.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct actuator_armed_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	bool armed; ///< Set to true if system is armed
	bool prearmed; ///< Set to true if the actuator safety is disabled but motors are not armed
	bool ready_to_arm; ///< Set to true if system is ready to be armed
	bool lockdown; ///< Set to true if actuators are forced to being disabled (due to emergency or HIL)
	bool kill; ///< Set to true if manual throttle kill switch is engaged
	bool termination; ///< Send out failsafe (by default same as disarmed) output
	bool in_esc_calibration_mode; ///< IO/FMU should ignore messages from the actuator controls topics
	uint8_t _padding0[1];
};

PX4_MESSAGES_END

#define PX4_FIELDS_actuator_armed "actuator_armed:uint64_t timestamp;bool armed;bool prearmed;bool ready_to_arm;bool lockdown;bool kill;bool termination;bool in_esc_calibration_mode;uint8_t[1] _padding0;"

PX4_TOPIC(actuator_armed, actuator_armed_s, 16, 2004302853u, PX4_FIELDS_actuator_armed)
