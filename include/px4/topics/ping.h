// Generated from msg/Ping.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct ping_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	uint64_t ping_time; ///< Timestamp of the ping packet
	uint32_t ping_sequence; ///< Sequence number of the ping packet
	uint32_t dropped_packets; ///< Number of dropped ping packets
	float rtt_ms; ///< Round trip time (in ms)
	uint32_t system_id; ///< System ID of the remote system
	uint8_t component_id; ///< Component ID of the remote system
	uint8_t _padding0[7];
};

PX4_MESSAGES_END

#define PX4_FIELDS_ping "ping:uint64_t timestamp;uint64_t ping_time;uint32_t ping_sequence;uint32_t dropped_packets;float rtt_ms;uint32_t system_id;uint8_t component_id;uint8_t[7] _padding0;"

PX4_TOPIC(ping, ping_s, 40, 3107741168u, PX4_FIELDS_ping)
