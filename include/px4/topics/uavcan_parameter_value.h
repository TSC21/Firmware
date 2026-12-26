// Generated from msg/UavcanParameterValue.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct uavcan_parameter_value_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	int64_t int_value; ///< current value if param_type is int-like
	float real_value; ///< current value if param_type is float-like
	int16_t param_index; ///< parameter index, if known
	uint16_t param_count; ///< number of parameters exposed by the node
	uint8_t node_id; ///< UAVCAN node ID mapped from MAVLink component ID
	char param_id[17]; ///< MAVLink/UAVCAN parameter name
	uint8_t param_type; ///< MAVLink parameter type
	uint8_t _padding0[5];
};

PX4_MESSAGES_END

#define PX4_FIELDS_uavcan_parameter_value "uavcan_parameter_value:uint64_t timestamp;int64_t int_value;float real_value;int16_t param_index;uint16_t param_count;uint8_t node_id;char[17] param_id;uint8_t param_type;uint8_t[5] _padding0;"

PX4_TOPIC(uavcan_parameter_value, uavcan_parameter_value_s, 48, 2382953257u, PX4_FIELDS_uavcan_parameter_value)
