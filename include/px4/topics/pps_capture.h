// Generated from msg/PpsCapture.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct pps_capture_s {
	uint64_t timestamp; ///< time since system start (microseconds) at PPS capture event
	uint64_t rtc_timestamp; ///< Corrected GPS UTC timestamp at PPS capture event
	uint8_t pps_rate_exceeded_counter; ///< Count of PPS pulses that arrived too soon after the previous one
	uint8_t _padding0[7];
};

PX4_MESSAGES_END

#define PX4_FIELDS_pps_capture "pps_capture:uint64_t timestamp;uint64_t rtc_timestamp;uint8_t pps_rate_exceeded_counter;uint8_t[7] _padding0;"

PX4_TOPIC(pps_capture, pps_capture_s, 24, 3333608066u, PX4_FIELDS_pps_capture)
