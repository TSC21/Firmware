// Generated from msg/RateCtrlStatus.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct rate_ctrl_status_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	float rollspeed_integ;
	float pitchspeed_integ;
	float yawspeed_integ;
	uint8_t _padding0[4];
};

PX4_MESSAGES_END

#define PX4_FIELDS_rate_ctrl_status "rate_ctrl_status:uint64_t timestamp;float rollspeed_integ;float pitchspeed_integ;float yawspeed_integ;uint8_t[4] _padding0;"

PX4_TOPIC(rate_ctrl_status, rate_ctrl_status_s, 24, 4077398625u, PX4_FIELDS_rate_ctrl_status)
