// Generated from msg/versioned/ArmingCheckReply.msg
#pragma once

#include <px4/topic.h>
#include <px4/topics/event.h>

PX4_MESSAGES_BEGIN

struct arming_check_reply_s {
	uint64_t timestamp; ///< [us] Time since system start.
	uint8_t request_id; ///< [-] Id of ArmingCheckRequest for which this is a response
	uint8_t registration_id; ///< [-] Id of external component emitting this response
	uint8_t health_component_index; ///< [@enum HEALTH_COMPONENT_INDEX]
	bool health_component_is_present; ///< Unused. Intended for use with health events interface (health_component_t in events.json)
	bool health_component_warning; ///< Unused. Intended for use with health events interface (health_component_t in events.json)
	bool health_component_error; ///< Unused. Intended for use with health events interface (health_component_t in events.json)
	bool can_arm_and_run; ///< True if the component can arm. For navigation mode components, true if the component can arm in the mode or switch to the mode when already armed
	uint8_t num_events; ///< Number of queued failure messages (Event) in the events field
	bool mode_req_angular_velocity; ///< Requires angular velocity estimate (e.g. from gyroscope)
	bool mode_req_attitude; ///< Requires an attitude estimate
	bool mode_req_local_alt; ///< Requires a local altitude estimate
	bool mode_req_local_position; ///< Requires a local position estimate
	bool mode_req_local_position_relaxed; ///< Requires a more relaxed global position estimate
	bool mode_req_global_position; ///< Requires a global position estimate
	bool mode_req_global_position_relaxed; ///< Requires a relaxed global position estimate
	bool mode_req_mission; ///< Requires an uploaded mission
	bool mode_req_home_position; ///< Requires a home position (such as Return mode)
	bool mode_req_prevent_arming; ///< Prevent arming (such as in Land mode)
	bool mode_req_manual_control; ///< Requires a manual controller
	uint8_t _padding0[5];
	struct event_s events[5]; ///< Arming failure reasons (Queue of events to report to GCS)
#ifdef __cplusplus

	static constexpr uint32_t MESSAGE_VERSION = 1;
	static constexpr uint8_t HEALTH_COMPONENT_INDEX_NONE = 0; ///< Index of health component for which this response applies
	static constexpr uint8_t ORB_QUEUE_LENGTH = 8;
#endif
};

PX4_MESSAGES_END

#ifndef __cplusplus
#define ARMING_CHECK_REPLY_MESSAGE_VERSION 1
#define ARMING_CHECK_REPLY_HEALTH_COMPONENT_INDEX_NONE 0
#define ARMING_CHECK_REPLY_ORB_QUEUE_LENGTH 8
#endif

#define PX4_FIELDS_arming_check_reply "arming_check_reply:uint64_t timestamp;uint8_t request_id;uint8_t registration_id;uint8_t health_component_index;bool health_component_is_present;bool health_component_warning;bool health_component_error;bool can_arm_and_run;uint8_t num_events;bool mode_req_angular_velocity;bool mode_req_attitude;bool mode_req_local_alt;bool mode_req_local_position;bool mode_req_local_position_relaxed;bool mode_req_global_position;bool mode_req_global_position_relaxed;bool mode_req_mission;bool mode_req_home_position;bool mode_req_prevent_arming;bool mode_req_manual_control;uint8_t[5] _padding0;event[5] events;" "\n" PX4_FIELDS_event

PX4_TOPIC(arming_check_reply, arming_check_reply_s, 232, 2083851748u, PX4_FIELDS_arming_check_reply)
