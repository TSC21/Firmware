// Generated from msg/DebugArray.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct debug_array_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	float data[58]; ///< data
	uint16_t id; ///< unique ID of debug array, used to discriminate between arrays
	char name[10]; ///< name of the debug array (max. 10 characters)
	uint8_t _padding0[4];
#ifdef __cplusplus

	static constexpr uint8_t ARRAY_SIZE = 58;
#endif
};

PX4_MESSAGES_END

#ifndef __cplusplus
#define DEBUG_ARRAY_ARRAY_SIZE 58
#endif

#define PX4_FIELDS_debug_array "debug_array:uint64_t timestamp;float[58] data;uint16_t id;char[10] name;uint8_t[4] _padding0;"

PX4_TOPIC(debug_array, debug_array_s, 256, 3072821469u, PX4_FIELDS_debug_array)
