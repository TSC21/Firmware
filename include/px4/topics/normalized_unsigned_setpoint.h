// Generated from msg/NormalizedUnsignedSetpoint.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct normalized_unsigned_setpoint_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	float normalized_setpoint; ///< [0, 1]
	uint8_t _padding0[4];
};

PX4_MESSAGES_END

#define PX4_FIELDS_normalized_unsigned_setpoint "normalized_unsigned_setpoint:uint64_t timestamp;float normalized_setpoint;uint8_t[4] _padding0;"

PX4_TOPIC(flaps_setpoint, normalized_unsigned_setpoint_s, 16, 363109612u, PX4_FIELDS_normalized_unsigned_setpoint)
PX4_TOPIC(spoilers_setpoint, normalized_unsigned_setpoint_s, 16, 363109612u, PX4_FIELDS_normalized_unsigned_setpoint)
