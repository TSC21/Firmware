// Generated from msg/TiltrotorExtraControls.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct tiltrotor_extra_controls_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	float collective_tilt_normalized_setpoint; ///< Collective tilt angle of motors of tiltrotor, 0: vertical, 1: horizontal [0, 1]
	float collective_thrust_normalized_setpoint; ///< Collective thrust setpoint [0, 1]
};

PX4_MESSAGES_END

#define PX4_FIELDS_tiltrotor_extra_controls "tiltrotor_extra_controls:uint64_t timestamp;float collective_tilt_normalized_setpoint;float collective_thrust_normalized_setpoint;"

PX4_TOPIC(tiltrotor_extra_controls, tiltrotor_extra_controls_s, 16, 2199370860u, PX4_FIELDS_tiltrotor_extra_controls)
