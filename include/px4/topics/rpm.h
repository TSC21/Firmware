// Generated from msg/Rpm.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct rpm_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	float rpm_estimate; ///< filtered revolutions per minute
	float rpm_raw;
};

PX4_MESSAGES_END

#define PX4_FIELDS_rpm "rpm:uint64_t timestamp;float rpm_estimate;float rpm_raw;"

PX4_TOPIC(rpm, rpm_s, 16, 3453061163u, PX4_FIELDS_rpm)
