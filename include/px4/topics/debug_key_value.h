// Generated from msg/DebugKeyValue.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct debug_key_value_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	float value; ///< the value to send as debug output
	char key[10]; ///< max. 10 characters as key / name
	uint8_t _padding0[2];
};

PX4_MESSAGES_END

#define PX4_FIELDS_debug_key_value "debug_key_value:uint64_t timestamp;float value;char[10] key;uint8_t[2] _padding0;"

PX4_TOPIC(debug_key_value, debug_key_value_s, 24, 903171731u, PX4_FIELDS_debug_key_value)
