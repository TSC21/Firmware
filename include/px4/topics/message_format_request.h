// Generated from msg/MessageFormatRequest.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct message_format_request_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	uint16_t protocol_version; ///< Must be set to LATEST_PROTOCOL_VERSION. Do not change this field, it must be the first field after the timestamp
	char topic_name[50]; ///< E.g. /fmu/in/vehicle_command
	uint8_t _padding0[4];
#ifdef __cplusplus

	static constexpr uint16_t LATEST_PROTOCOL_VERSION = 1; ///< Current version of this protocol. Increase this whenever the MessageFormatRequest or MessageFormatResponse changes.
#endif
};

PX4_MESSAGES_END

#ifndef __cplusplus
#define MESSAGE_FORMAT_REQUEST_LATEST_PROTOCOL_VERSION 1
#endif

#define PX4_FIELDS_message_format_request "message_format_request:uint64_t timestamp;uint16_t protocol_version;char[50] topic_name;uint8_t[4] _padding0;"

PX4_TOPIC(message_format_request, message_format_request_s, 64, 618794167u, PX4_FIELDS_message_format_request)
