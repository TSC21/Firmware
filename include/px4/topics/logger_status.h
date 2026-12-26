// Generated from msg/LoggerStatus.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct logger_status_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	float total_written_kb; ///< total written to log in kiloBytes
	float write_rate_kb_s; ///< write rate in kiloBytes/s
	uint32_t dropouts; ///< number of failed buffer writes due to buffer overflow
	uint32_t message_gaps; ///< messages misssed
	uint32_t buffer_used_bytes; ///< current buffer fill in Bytes
	uint32_t buffer_size_bytes; ///< total buffer size in Bytes
	uint8_t type;
	uint8_t backend;
	bool is_logging;
	uint8_t num_messages;
	uint8_t _padding0[4];
#ifdef __cplusplus

	static constexpr uint8_t LOGGER_TYPE_FULL = 0; ///< Normal, full size log
	static constexpr uint8_t LOGGER_TYPE_MISSION = 1; ///< reduced mission log (e.g. for geotagging)
	static constexpr uint8_t BACKEND_FILE = 1;
	static constexpr uint8_t BACKEND_MAVLINK = 2;
	static constexpr uint8_t BACKEND_ALL = 3;
#endif
};

PX4_MESSAGES_END

#ifndef __cplusplus
#define LOGGER_STATUS_LOGGER_TYPE_FULL 0
#define LOGGER_STATUS_LOGGER_TYPE_MISSION 1
#define LOGGER_STATUS_BACKEND_FILE 1
#define LOGGER_STATUS_BACKEND_MAVLINK 2
#define LOGGER_STATUS_BACKEND_ALL 3
#endif

#define PX4_FIELDS_logger_status "logger_status:uint64_t timestamp;float total_written_kb;float write_rate_kb_s;uint32_t dropouts;uint32_t message_gaps;uint32_t buffer_used_bytes;uint32_t buffer_size_bytes;uint8_t type;uint8_t backend;bool is_logging;uint8_t num_messages;uint8_t[4] _padding0;"

PX4_TOPIC(logger_status, logger_status_s, 40, 742868719u, PX4_FIELDS_logger_status)
