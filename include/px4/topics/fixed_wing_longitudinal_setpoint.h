// Generated from msg/versioned/FixedWingLongitudinalSetpoint.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct fixed_wing_longitudinal_setpoint_s {
	uint64_t timestamp; ///< [us] Time since system start
	float altitude; ///< [m] Altitude setpoint AMSL, not controlled directly if NAN or if height_rate is finite
	float height_rate; ///< [m/s] [@frame ENU] Scalar height rate setpoint. NAN if not controlled directly
	float equivalent_airspeed; ///< [m/s] [@range 0, inf] Scalar equivalent airspeed setpoint. NAN if system default should be used
	float pitch_direct; ///< [rad] [@range -pi/2, pi/2] Absolute pitch angle setpoint. NAN if not controlled, overrides total energy controller
	float throttle_direct; ///< [norm] [@range 0,1] NAN if not controlled, overrides total energy controller
	uint8_t _padding0[4];
#ifdef __cplusplus

	static constexpr uint32_t MESSAGE_VERSION = 0;
#endif
};

PX4_MESSAGES_END

#ifndef __cplusplus
#define FIXED_WING_LONGITUDINAL_SETPOINT_MESSAGE_VERSION 0
#endif

#define PX4_FIELDS_fixed_wing_longitudinal_setpoint "fixed_wing_longitudinal_setpoint:uint64_t timestamp;float altitude;float height_rate;float equivalent_airspeed;float pitch_direct;float throttle_direct;uint8_t[4] _padding0;"

PX4_TOPIC(fixed_wing_longitudinal_setpoint, fixed_wing_longitudinal_setpoint_s, 32, 3942119002u, PX4_FIELDS_fixed_wing_longitudinal_setpoint)
