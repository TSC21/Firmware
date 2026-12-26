// Generated from msg/UavcanParameterRequest.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct uavcan_parameter_request_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	int64_t int_value; ///< current value if param_type is int-like
	float real_value; ///< current value if param_type is float-like
	int16_t param_index; ///< -1 if the param_id field should be used as identifier
	uint8_t message_type; ///< MAVLink message type: PARAM_REQUEST_READ, PARAM_REQUEST_LIST, PARAM_SET
	uint8_t node_id; ///< UAVCAN node ID mapped from MAVLink component ID
	char param_id[17]; ///< MAVLink/UAVCAN parameter name
	uint8_t param_type; ///< MAVLink parameter type
	uint8_t _padding0[6];
#ifdef __cplusplus

	static constexpr uint8_t MESSAGE_TYPE_PARAM_REQUEST_READ = 20; ///< MAVLINK_MSG_ID_PARAM_REQUEST_READ
	static constexpr uint8_t MESSAGE_TYPE_PARAM_REQUEST_LIST = 21; ///< MAVLINK_MSG_ID_PARAM_REQUEST_LIST
	static constexpr uint8_t MESSAGE_TYPE_PARAM_SET = 23; ///< MAVLINK_MSG_ID_PARAM_SET
	static constexpr uint8_t NODE_ID_ALL = 0; ///< MAV_COMP_ID_ALL
	static constexpr uint8_t PARAM_TYPE_UINT8 = 1; ///< MAV_PARAM_TYPE_UINT8
	static constexpr uint8_t PARAM_TYPE_INT64 = 8; ///< MAV_PARAM_TYPE_INT64
	static constexpr uint8_t PARAM_TYPE_REAL32 = 9; ///< MAV_PARAM_TYPE_REAL32
	static constexpr uint8_t ORB_QUEUE_LENGTH = 4;
#endif
};

PX4_MESSAGES_END

#ifndef __cplusplus
#define UAVCAN_PARAMETER_REQUEST_MESSAGE_TYPE_PARAM_REQUEST_READ 20
#define UAVCAN_PARAMETER_REQUEST_MESSAGE_TYPE_PARAM_REQUEST_LIST 21
#define UAVCAN_PARAMETER_REQUEST_MESSAGE_TYPE_PARAM_SET 23
#define UAVCAN_PARAMETER_REQUEST_NODE_ID_ALL 0
#define UAVCAN_PARAMETER_REQUEST_PARAM_TYPE_UINT8 1
#define UAVCAN_PARAMETER_REQUEST_PARAM_TYPE_INT64 8
#define UAVCAN_PARAMETER_REQUEST_PARAM_TYPE_REAL32 9
#define UAVCAN_PARAMETER_REQUEST_ORB_QUEUE_LENGTH 4
#endif

#define PX4_FIELDS_uavcan_parameter_request "uavcan_parameter_request:uint64_t timestamp;int64_t int_value;float real_value;int16_t param_index;uint8_t message_type;uint8_t node_id;char[17] param_id;uint8_t param_type;uint8_t[6] _padding0;"

PX4_TOPIC(uavcan_parameter_request, uavcan_parameter_request_s, 48, 2347190513u, PX4_FIELDS_uavcan_parameter_request)
