// Generated from msg/ActuatorControlsStatus.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct actuator_controls_status_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	float control_power[3];
	uint8_t _padding0[4];
};

PX4_MESSAGES_END

#define PX4_FIELDS_actuator_controls_status "actuator_controls_status:uint64_t timestamp;float[3] control_power;uint8_t[4] _padding0;"

PX4_TOPIC(actuator_controls_status_0, actuator_controls_status_s, 24, 3267764006u, PX4_FIELDS_actuator_controls_status)
PX4_TOPIC(actuator_controls_status_1, actuator_controls_status_s, 24, 3267764006u, PX4_FIELDS_actuator_controls_status)
