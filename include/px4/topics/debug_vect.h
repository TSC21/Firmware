// Generated from msg/DebugVect.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct debug_vect_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	float x; ///< x value
	float y; ///< y value
	float z; ///< z value
	char name[10]; ///< max. 10 characters as key / name
	uint8_t _padding0[2];
};

PX4_MESSAGES_END

#define PX4_FIELDS_debug_vect "debug_vect:uint64_t timestamp;float x;float y;float z;char[10] name;uint8_t[2] _padding0;"

PX4_TOPIC(debug_vect, debug_vect_s, 32, 785601647u, PX4_FIELDS_debug_vect)
