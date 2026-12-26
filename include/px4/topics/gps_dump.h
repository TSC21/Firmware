// Generated from msg/GpsDump.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct gps_dump_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	uint32_t device_id;
	uint8_t instance; ///< Instance of GNSS receiver
	uint8_t len; ///< length of data, MSB bit set = message to the gps device,
	uint8_t data[79]; ///< data to write to the log
	uint8_t _padding0[3];
#ifdef __cplusplus

	static constexpr uint8_t INSTANCE_MAIN = 0;
	static constexpr uint8_t INSTANCE_SECONDARY = 1;
	static constexpr uint8_t ORB_QUEUE_LENGTH = 16;
#endif
};

PX4_MESSAGES_END

#ifndef __cplusplus
#define GPS_DUMP_INSTANCE_MAIN 0
#define GPS_DUMP_INSTANCE_SECONDARY 1
#define GPS_DUMP_ORB_QUEUE_LENGTH 16
#endif

#define PX4_FIELDS_gps_dump "gps_dump:uint64_t timestamp;uint32_t device_id;uint8_t instance;uint8_t len;uint8_t[79] data;uint8_t[3] _padding0;"

PX4_TOPIC(gps_dump, gps_dump_s, 96, 2924935400u, PX4_FIELDS_gps_dump)
