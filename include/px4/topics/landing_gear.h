// Generated from msg/LandingGear.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct landing_gear_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	int8_t landing_gear;
	uint8_t _padding0[7];
#ifdef __cplusplus

	static constexpr int8_t GEAR_UP = 1; ///< landing gear up
	static constexpr int8_t GEAR_DOWN = -1; ///< landing gear down
	static constexpr int8_t GEAR_KEEP = 0; ///< keep the current state
#endif
};

PX4_MESSAGES_END

#ifndef __cplusplus
#define LANDING_GEAR_GEAR_UP 1
#define LANDING_GEAR_GEAR_DOWN -1
#define LANDING_GEAR_GEAR_KEEP 0
#endif

#define PX4_FIELDS_landing_gear "landing_gear:uint64_t timestamp;int8_t landing_gear;uint8_t[7] _padding0;"

PX4_TOPIC(landing_gear, landing_gear_s, 16, 52936031u, PX4_FIELDS_landing_gear)
