// Generated from msg/RtlTimeEstimate.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct rtl_time_estimate_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	float time_estimate; ///< [s] Estimated time for Return
	float safe_time_estimate; ///< [s] Same as time_estimate, but with safety factor and safety margin included (factor*t + margin)
	float min_safe_time_estimate; ///< [s] Lowest safe_time_estimate of the possible Return destinations, used by the distance-aware return failsafe
	bool valid; ///< Flag indicating whether the time estimates are valid
	uint8_t _padding0[3];
};

PX4_MESSAGES_END

#define PX4_FIELDS_rtl_time_estimate "rtl_time_estimate:uint64_t timestamp;float time_estimate;float safe_time_estimate;float min_safe_time_estimate;bool valid;uint8_t[3] _padding0;"

PX4_TOPIC(rtl_time_estimate, rtl_time_estimate_s, 24, 3999319887u, PX4_FIELDS_rtl_time_estimate)
