// Generated from msg/OrbTest.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct orb_test_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	int32_t val;
	uint8_t _padding0[4];
};

PX4_MESSAGES_END

#define PX4_FIELDS_orb_test "orb_test:uint64_t timestamp;int32_t val;uint8_t[4] _padding0;"

PX4_TOPIC(orb_test, orb_test_s, 16, 1986767456u, PX4_FIELDS_orb_test)
PX4_TOPIC(orb_multitest, orb_test_s, 16, 1986767456u, PX4_FIELDS_orb_test)
