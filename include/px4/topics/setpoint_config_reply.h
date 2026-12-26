// Generated from msg/versioned/SetpointConfigReply.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct setpoint_config_reply_s {
	uint64_t timestamp; ///< [us] Time since system start
	uint16_t type; ///< See SetpointConfig::TYPE_*
	uint8_t source_id; ///< nav_state of the mode that sent the SetpointConfig
	uint8_t result; ///< [@enum RESULT]
	bool mode_req_angular_velocity;
	bool mode_req_attitude;
	bool mode_req_local_alt;
	bool mode_req_local_position;
#ifdef __cplusplus

	static constexpr uint32_t MESSAGE_VERSION = 0;
	static constexpr uint8_t RESULT_SUCCESS = 0;
	static constexpr uint8_t RESULT_FAILURE_OTHER = 1;
	static constexpr uint8_t RESULT_UNSUPPORTED = 2; ///< Setpoint type is unsupported for the current vehicle
	static constexpr uint8_t RESULT_UNKNOWN_SETPOINT_TYPE = 3; ///< The setpoint type is not known
#endif
};

PX4_MESSAGES_END

#ifndef __cplusplus
#define SETPOINT_CONFIG_REPLY_MESSAGE_VERSION 0
#define SETPOINT_CONFIG_REPLY_RESULT_SUCCESS 0
#define SETPOINT_CONFIG_REPLY_RESULT_FAILURE_OTHER 1
#define SETPOINT_CONFIG_REPLY_RESULT_UNSUPPORTED 2
#define SETPOINT_CONFIG_REPLY_RESULT_UNKNOWN_SETPOINT_TYPE 3
#endif

#define PX4_FIELDS_setpoint_config_reply "setpoint_config_reply:uint64_t timestamp;uint16_t type;uint8_t source_id;uint8_t result;bool mode_req_angular_velocity;bool mode_req_attitude;bool mode_req_local_alt;bool mode_req_local_position;"

PX4_TOPIC(setpoint_config_reply, setpoint_config_reply_s, 16, 3350524660u, PX4_FIELDS_setpoint_config_reply)
