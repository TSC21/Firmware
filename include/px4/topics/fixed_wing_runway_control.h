// Generated from msg/FixedWingRunwayControl.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct fixed_wing_runway_control_s {
	uint64_t timestamp; ///< [us] time since system start
	float wheel_steering_yaw_setpoint; ///< [rad] [@range -pi, pi] For the wheel controller to track. NAN means hold the heading captured when steering engaged.
	float wheel_steering_nudging_rate; ///< [norm] [@range -1, 1] [FRD] Manual wheel nudging, added to controller output. NAN is interpreted as 0.
	uint8_t runway_takeoff_state; ///< Current state of runway takeoff state machine
	bool wheel_steering_enabled; ///< Flag that enables the wheel steering.
	uint8_t _padding0[6];
#ifdef __cplusplus

	static constexpr uint8_t STATE_THROTTLE_RAMP = 0; ///< ramping up throttle
	static constexpr uint8_t STATE_CLAMPED_TO_RUNWAY = 1; ///< clamped to runway, controlling yaw directly (wheel or rudder)
	static constexpr uint8_t STATE_CLIMBOUT = 2; ///< climbout to safe height before navigation
	static constexpr uint8_t STATE_FLYING = 3; ///< navigate freely
#endif
};

PX4_MESSAGES_END

#ifndef __cplusplus
#define FIXED_WING_RUNWAY_CONTROL_STATE_THROTTLE_RAMP 0
#define FIXED_WING_RUNWAY_CONTROL_STATE_CLAMPED_TO_RUNWAY 1
#define FIXED_WING_RUNWAY_CONTROL_STATE_CLIMBOUT 2
#define FIXED_WING_RUNWAY_CONTROL_STATE_FLYING 3
#endif

#define PX4_FIELDS_fixed_wing_runway_control "fixed_wing_runway_control:uint64_t timestamp;float wheel_steering_yaw_setpoint;float wheel_steering_nudging_rate;uint8_t runway_takeoff_state;bool wheel_steering_enabled;uint8_t[6] _padding0;"

PX4_TOPIC(fixed_wing_runway_control, fixed_wing_runway_control_s, 24, 49270774u, PX4_FIELDS_fixed_wing_runway_control)
