// Generated from msg/versioned/RegisterExtComponentReply.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct register_ext_component_reply_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	uint64_t request_id; ///< ID from the request
	uint16_t px4_ros2_api_version;
	char name[25]; ///< name from the request
	bool success;
	int8_t arming_check_id; ///< arming check registration ID (-1 if invalid)
	int8_t mode_id; ///< assigned mode ID (-1 if invalid)
	int8_t mode_executor_id; ///< assigned mode executor ID (-1 if invalid)
	bool not_user_selectable; ///< mode cannot be selected by the user
#ifdef __cplusplus

	static constexpr uint32_t MESSAGE_VERSION = 1;
	static constexpr uint8_t ORB_QUEUE_LENGTH = 2;
#endif
};

PX4_MESSAGES_END

#ifndef __cplusplus
#define REGISTER_EXT_COMPONENT_REPLY_MESSAGE_VERSION 1
#define REGISTER_EXT_COMPONENT_REPLY_ORB_QUEUE_LENGTH 2
#endif

#define PX4_FIELDS_register_ext_component_reply "register_ext_component_reply:uint64_t timestamp;uint64_t request_id;uint16_t px4_ros2_api_version;char[25] name;bool success;int8_t arming_check_id;int8_t mode_id;int8_t mode_executor_id;bool not_user_selectable;"

PX4_TOPIC(register_ext_component_reply, register_ext_component_reply_s, 48, 1247045045u, PX4_FIELDS_register_ext_component_reply)
