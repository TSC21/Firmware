// Generated from msg/FixedWingTakeoffStatus.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct fixed_wing_takeoff_status_s {
	uint64_t timestamp; ///< [us] time since system start
	bool climbout_completed; ///< Whether the takeoff climbout is finished (altitude, or time if FW_TKO_CLMB_T is set)
	uint8_t _padding0[7];
};

PX4_MESSAGES_END

#define PX4_FIELDS_fixed_wing_takeoff_status "fixed_wing_takeoff_status:uint64_t timestamp;bool climbout_completed;uint8_t[7] _padding0;"

PX4_TOPIC(fixed_wing_takeoff_status, fixed_wing_takeoff_status_s, 16, 1354757302u, PX4_FIELDS_fixed_wing_takeoff_status)
