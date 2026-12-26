// Generated from msg/Cpuload.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct cpuload_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	float load; ///< processor load from 0 to 1
	float ram_usage; ///< RAM usage from 0 to 1
};

PX4_MESSAGES_END

#define PX4_FIELDS_cpuload "cpuload:uint64_t timestamp;float load;float ram_usage;"

PX4_TOPIC(cpuload, cpuload_s, 16, 428253719u, PX4_FIELDS_cpuload)
