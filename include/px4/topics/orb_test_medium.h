// Generated from msg/OrbTestMedium.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct orb_test_medium_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	int32_t val;
	uint8_t junk[64];
	uint8_t _padding0[4];
#ifdef __cplusplus

	static constexpr uint8_t ORB_QUEUE_LENGTH = 16;
#endif
};

PX4_MESSAGES_END

#ifndef __cplusplus
#define ORB_TEST_MEDIUM_ORB_QUEUE_LENGTH 16
#endif

#define PX4_FIELDS_orb_test_medium "orb_test_medium:uint64_t timestamp;int32_t val;uint8_t[64] junk;uint8_t[4] _padding0;"

PX4_TOPIC(orb_test_medium, orb_test_medium_s, 80, 482053066u, PX4_FIELDS_orb_test_medium)
PX4_TOPIC(orb_test_medium_multi, orb_test_medium_s, 80, 482053066u, PX4_FIELDS_orb_test_medium)
PX4_TOPIC(orb_test_medium_wrap_around, orb_test_medium_s, 80, 482053066u, PX4_FIELDS_orb_test_medium)
PX4_TOPIC(orb_test_medium_queue, orb_test_medium_s, 80, 482053066u, PX4_FIELDS_orb_test_medium)
PX4_TOPIC(orb_test_medium_queue_poll, orb_test_medium_s, 80, 482053066u, PX4_FIELDS_orb_test_medium)
