// Generated from msg/ParameterUpdate.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct parameter_update_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	uint32_t instance; ///< Instance count - constantly incrementing
	uint32_t get_count;
	uint32_t set_count;
	uint32_t find_count;
	uint32_t export_count;
	uint16_t active;
	uint16_t changed;
	uint16_t custom_default;
	uint8_t _padding0[6];
};

PX4_MESSAGES_END

#define PX4_FIELDS_parameter_update "parameter_update:uint64_t timestamp;uint32_t instance;uint32_t get_count;uint32_t set_count;uint32_t find_count;uint32_t export_count;uint16_t active;uint16_t changed;uint16_t custom_default;uint8_t[6] _padding0;"

PX4_TOPIC(parameter_update, parameter_update_s, 40, 697829280u, PX4_FIELDS_parameter_update)
