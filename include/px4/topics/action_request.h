// Generated from msg/ActionRequest.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct action_request_s {
	uint64_t timestamp; ///< [us] Time since system start
	uint8_t action; ///< [@enum ACTION] Requested action
	uint8_t source; ///< [@enum SOURCE] Request trigger type, such as a switch, button or gesture
	uint8_t mode; ///< Requested mode. Only applies when `action` is `ACTION_SWITCH_MODE`. Values for this field are defined by the `vehicle_status_s::NAVIGATION_STATE_*` enumeration.
	uint8_t _padding0[5];
#ifdef __cplusplus

	static constexpr uint8_t ACTION_DISARM = 0; ///< Disarm vehicle
	static constexpr uint8_t ACTION_ARM = 1; ///< Arm vehicle
	static constexpr uint8_t ACTION_TOGGLE_ARMING = 2; ///< Toggle arming
	static constexpr uint8_t ACTION_UNKILL = 3; ///< Revert a kill action
	static constexpr uint8_t ACTION_KILL = 4; ///< Kill vehicle (instantly stop the motors)
	static constexpr uint8_t ACTION_SWITCH_MODE = 5; ///< Switch mode. The target mode is set in the `mode` field.
	static constexpr uint8_t ACTION_VTOL_TRANSITION_TO_MULTICOPTER = 6; ///< Transition to hover flight
	static constexpr uint8_t ACTION_VTOL_TRANSITION_TO_FIXEDWING = 7; ///< Transition to fast forward flight
	static constexpr uint8_t ACTION_TERMINATION = 8; ///< Irreversibly output failsafe values on all outputs, trigger parachute
	static constexpr uint8_t SOURCE_STICK_GESTURE = 0; ///< Triggered by holding the sticks in a certain position
	static constexpr uint8_t SOURCE_RC_SWITCH = 1; ///< Triggered by an RC switch moving into a certain position
	static constexpr uint8_t SOURCE_RC_BUTTON = 2; ///< Triggered by a momentary button on the RC being pressed or held
	static constexpr uint8_t SOURCE_RC_MODE_SLOT = 3; ///< Mode change through the RC mode selection mechanism
	static constexpr uint8_t ORB_QUEUE_LENGTH = 4;
#endif
};

PX4_MESSAGES_END

#ifndef __cplusplus
#define ACTION_REQUEST_ACTION_DISARM 0
#define ACTION_REQUEST_ACTION_ARM 1
#define ACTION_REQUEST_ACTION_TOGGLE_ARMING 2
#define ACTION_REQUEST_ACTION_UNKILL 3
#define ACTION_REQUEST_ACTION_KILL 4
#define ACTION_REQUEST_ACTION_SWITCH_MODE 5
#define ACTION_REQUEST_ACTION_VTOL_TRANSITION_TO_MULTICOPTER 6
#define ACTION_REQUEST_ACTION_VTOL_TRANSITION_TO_FIXEDWING 7
#define ACTION_REQUEST_ACTION_TERMINATION 8
#define ACTION_REQUEST_SOURCE_STICK_GESTURE 0
#define ACTION_REQUEST_SOURCE_RC_SWITCH 1
#define ACTION_REQUEST_SOURCE_RC_BUTTON 2
#define ACTION_REQUEST_SOURCE_RC_MODE_SLOT 3
#define ACTION_REQUEST_ORB_QUEUE_LENGTH 4
#endif

#define PX4_FIELDS_action_request "action_request:uint64_t timestamp;uint8_t action;uint8_t source;uint8_t mode;uint8_t[5] _padding0;"

PX4_TOPIC(action_request, action_request_s, 16, 2458920293u, PX4_FIELDS_action_request)
