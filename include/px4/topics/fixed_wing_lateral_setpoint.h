// Generated from msg/versioned/FixedWingLateralSetpoint.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct fixed_wing_lateral_setpoint_s {
	uint64_t timestamp; ///< [us] Time since system start
	float course; ///< [rad] [@range -pi, pi] Desired direction of travel over ground w.r.t (true) North. NAN if not controlled directly.
	float airspeed_direction; ///< [rad] [@range -pi, pi] Desired horizontal angle of airspeed vector w.r.t. (true) North. Same as vehicle heading if in the absence of sideslip. NAN if not controlled directly, takes precedence over course if finite.
	float lateral_acceleration; ///< [m/s^2] [@frame FRD] Lateral acceleration setpoint. NAN if not controlled directly, used as feedforward if either course setpoint or airspeed_direction is finite.
	uint8_t _padding0[4];
#ifdef __cplusplus

	static constexpr uint32_t MESSAGE_VERSION = 0;
#endif
};

PX4_MESSAGES_END

#ifndef __cplusplus
#define FIXED_WING_LATERAL_SETPOINT_MESSAGE_VERSION 0
#endif

#define PX4_FIELDS_fixed_wing_lateral_setpoint "fixed_wing_lateral_setpoint:uint64_t timestamp;float course;float airspeed_direction;float lateral_acceleration;uint8_t[4] _padding0;"

PX4_TOPIC(fixed_wing_lateral_setpoint, fixed_wing_lateral_setpoint_s, 24, 3739748624u, PX4_FIELDS_fixed_wing_lateral_setpoint)
