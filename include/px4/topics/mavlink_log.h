// Generated from msg/MavlinkLog.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct mavlink_log_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	char text[127];
	uint8_t severity; ///< log level (same as in the linux kernel, starting with 0)
#ifdef __cplusplus

	static constexpr uint8_t ORB_QUEUE_LENGTH = 8;
#endif
};

PX4_MESSAGES_END

#ifndef __cplusplus
#define MAVLINK_LOG_ORB_QUEUE_LENGTH 8
#endif

#define PX4_FIELDS_mavlink_log "mavlink_log:uint64_t timestamp;char[127] text;uint8_t severity;"

PX4_TOPIC(mavlink_log, mavlink_log_s, 136, 2789835155u, PX4_FIELDS_mavlink_log)
