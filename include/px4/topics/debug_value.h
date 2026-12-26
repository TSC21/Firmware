// Generated from msg/DebugValue.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct debug_value_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	float value; ///< the value to send as debug output
	int8_t ind; ///< index of debug variable
	uint8_t _padding0[3];
};

PX4_MESSAGES_END

#define PX4_FIELDS_debug_value "debug_value:uint64_t timestamp;float value;int8_t ind;uint8_t[3] _padding0;"

PX4_TOPIC(debug_value, debug_value_s, 16, 2866962637u, PX4_FIELDS_debug_value)
