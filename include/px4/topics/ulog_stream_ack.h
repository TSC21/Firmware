// Generated from msg/UlogStreamAck.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct ulog_stream_ack_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	uint16_t msg_sequence;
	uint8_t _padding0[6];
#ifdef __cplusplus

	static constexpr int32_t ACK_TIMEOUT = 50; ///< timeout waiting for an ack until we retry to send the message [ms]
	static constexpr int32_t ACK_MAX_TRIES = 50; ///< maximum amount of tries to (re-)send a message, each time waiting ACK_TIMEOUT ms
#endif
};

PX4_MESSAGES_END

#ifndef __cplusplus
#define ULOG_STREAM_ACK_ACK_TIMEOUT 50
#define ULOG_STREAM_ACK_ACK_MAX_TRIES 50
#endif

#define PX4_FIELDS_ulog_stream_ack "ulog_stream_ack:uint64_t timestamp;uint16_t msg_sequence;uint8_t[6] _padding0;"

PX4_TOPIC(ulog_stream_ack, ulog_stream_ack_s, 16, 3131320455u, PX4_FIELDS_ulog_stream_ack)
