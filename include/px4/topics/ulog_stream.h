// Generated from msg/UlogStream.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct ulog_stream_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	uint16_t msg_sequence; ///< allows determine drops
	uint8_t length; ///< length of data
	uint8_t first_message_offset; ///< offset into data where first message starts. This
	uint8_t flags; ///< see FLAGS_*
	uint8_t data[249]; ///< ulog data
	uint8_t _padding0[2];
#ifdef __cplusplus

	static constexpr uint8_t FLAGS_NEED_ACK = 1; ///< if set, this message requires to be acked.
	static constexpr uint8_t ORB_QUEUE_LENGTH = 16; ///< TODO: we might be able to reduce this if mavlink polled on the topic
#endif
};

PX4_MESSAGES_END

#ifndef __cplusplus
#define ULOG_STREAM_FLAGS_NEED_ACK 1
#define ULOG_STREAM_ORB_QUEUE_LENGTH 16
#endif

#define PX4_FIELDS_ulog_stream "ulog_stream:uint64_t timestamp;uint16_t msg_sequence;uint8_t length;uint8_t first_message_offset;uint8_t flags;uint8_t[249] data;uint8_t[2] _padding0;"

PX4_TOPIC(ulog_stream, ulog_stream_s, 264, 2622446699u, PX4_FIELDS_ulog_stream)
