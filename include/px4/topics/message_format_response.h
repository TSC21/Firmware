// Generated from msg/MessageFormatResponse.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct message_format_response_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	uint32_t message_hash; ///< hash over all message fields
	uint16_t protocol_version; ///< Must be set to LATEST_PROTOCOL_VERSION. Do not change this field, it must be the first field after the timestamp
	char topic_name[50]; ///< E.g. /fmu/in/vehicle_command
	bool success;
	uint8_t _padding0[7];
};

PX4_MESSAGES_END

#define PX4_FIELDS_message_format_response "message_format_response:uint64_t timestamp;uint32_t message_hash;uint16_t protocol_version;char[50] topic_name;bool success;uint8_t[7] _padding0;"

PX4_TOPIC(message_format_response, message_format_response_s, 72, 1621134381u, PX4_FIELDS_message_format_response)
