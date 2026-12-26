// Generated from msg/LogMessage.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct log_message_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	uint8_t severity; ///< log level (same as in the linux kernel, starting with 0)
	char text[127];
#ifdef __cplusplus

	static constexpr uint8_t ORB_QUEUE_LENGTH = 4;
#endif
};

PX4_MESSAGES_END

#ifndef __cplusplus
#define LOG_MESSAGE_ORB_QUEUE_LENGTH 4
#endif

#define PX4_FIELDS_log_message "log_message:uint64_t timestamp;uint8_t severity;char[127] text;"

PX4_TOPIC(log_message, log_message_s, 136, 503200195u, PX4_FIELDS_log_message)
