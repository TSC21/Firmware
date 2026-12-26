// Generated from msg/versioned/Event.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct event_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	uint32_t id; ///< Event ID
	uint16_t event_sequence; ///< Event sequence number
	uint8_t arguments[25]; ///< (optional) arguments, depend on event id
	uint8_t log_levels; ///< Log levels: 4 bits MSB: internal, 4 bits LSB: external
#ifdef __cplusplus

	static constexpr uint32_t MESSAGE_VERSION = 1;
	static constexpr uint8_t ORB_QUEUE_LENGTH = 16;
#endif
};

PX4_MESSAGES_END

#ifndef __cplusplus
#define EVENT_MESSAGE_VERSION 1
#define EVENT_ORB_QUEUE_LENGTH 16
#endif

#define PX4_FIELDS_event "event:uint64_t timestamp;uint32_t id;uint16_t event_sequence;uint8_t[25] arguments;uint8_t log_levels;"

PX4_TOPIC(event, event_s, 40, 2076212785u, PX4_FIELDS_event)
