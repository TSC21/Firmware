// Generated from msg/ParameterSetValueResponse.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct parameter_set_value_response_s {
	uint64_t timestamp;
	uint64_t request_timestamp;
	uint16_t parameter_index;
	uint8_t _padding0[6];
#ifdef __cplusplus

	static constexpr uint8_t ORB_QUEUE_LENGTH = 4;
#endif
};

PX4_MESSAGES_END

#ifndef __cplusplus
#define PARAMETER_SET_VALUE_RESPONSE_ORB_QUEUE_LENGTH 4
#endif

#define PX4_FIELDS_parameter_set_value_response "parameter_set_value_response:uint64_t timestamp;uint64_t request_timestamp;uint16_t parameter_index;uint8_t[6] _padding0;"

PX4_TOPIC(parameter_set_value_response, parameter_set_value_response_s, 24, 1743130906u, PX4_FIELDS_parameter_set_value_response)
PX4_TOPIC(parameter_remote_set_value_response, parameter_set_value_response_s, 24, 1743130906u, PX4_FIELDS_parameter_set_value_response)
PX4_TOPIC(parameter_primary_set_value_response, parameter_set_value_response_s, 24, 1743130906u, PX4_FIELDS_parameter_set_value_response)
