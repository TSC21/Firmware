// Generated from msg/TimesyncStatus.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct timesync_status_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	uint64_t remote_timestamp; ///< remote system timestamp (microseconds)
	int64_t observed_offset; ///< raw time offset directly observed from this timesync packet (microseconds)
	int64_t estimated_offset; ///< smoothed time offset between companion system and PX4 (microseconds)
	uint32_t round_trip_time; ///< round trip time of this timesync packet (microseconds)
	uint8_t source_protocol; ///< timesync source
	uint8_t _padding0[3];
#ifdef __cplusplus

	static constexpr uint8_t SOURCE_PROTOCOL_UNKNOWN = 0;
	static constexpr uint8_t SOURCE_PROTOCOL_MAVLINK = 1;
	static constexpr uint8_t SOURCE_PROTOCOL_DDS = 2;
#endif
};

PX4_MESSAGES_END

#ifndef __cplusplus
#define TIMESYNC_STATUS_SOURCE_PROTOCOL_UNKNOWN 0
#define TIMESYNC_STATUS_SOURCE_PROTOCOL_MAVLINK 1
#define TIMESYNC_STATUS_SOURCE_PROTOCOL_DDS 2
#endif

#define PX4_FIELDS_timesync_status "timesync_status:uint64_t timestamp;uint64_t remote_timestamp;int64_t observed_offset;int64_t estimated_offset;uint32_t round_trip_time;uint8_t source_protocol;uint8_t[3] _padding0;"

PX4_TOPIC(timesync_status, timesync_status_s, 40, 3493470941u, PX4_FIELDS_timesync_status)
