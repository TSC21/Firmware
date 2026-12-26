// Generated from msg/OrbTestLarge.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct orb_test_large_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	int32_t val;
	uint8_t junk[512];
	uint8_t _padding0[4];
};

PX4_MESSAGES_END

#define PX4_FIELDS_orb_test_large "orb_test_large:uint64_t timestamp;int32_t val;uint8_t[512] junk;uint8_t[4] _padding0;"

PX4_TOPIC(orb_test_large, orb_test_large_s, 528, 2467012566u, PX4_FIELDS_orb_test_large)
