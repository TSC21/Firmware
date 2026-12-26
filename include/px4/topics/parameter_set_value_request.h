// Generated from msg/ParameterSetValueRequest.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct parameter_set_value_request_s {
	uint64_t timestamp;
	int32_t int_value; ///< Optional value for an integer parameter
	float float_value; ///< Optional value for a float parameter
	uint16_t parameter_index;
	uint8_t _padding0[6];
#ifdef __cplusplus

	static constexpr uint8_t ORB_QUEUE_LENGTH = 32;
#endif
};

PX4_MESSAGES_END

#ifndef __cplusplus
#define PARAMETER_SET_VALUE_REQUEST_ORB_QUEUE_LENGTH 32
#endif

#define PX4_FIELDS_parameter_set_value_request "parameter_set_value_request:uint64_t timestamp;int32_t int_value;float float_value;uint16_t parameter_index;uint8_t[6] _padding0;"

PX4_TOPIC(parameter_set_value_request, parameter_set_value_request_s, 24, 2288981198u, PX4_FIELDS_parameter_set_value_request)
PX4_TOPIC(parameter_remote_set_value_request, parameter_set_value_request_s, 24, 2288981198u, PX4_FIELDS_parameter_set_value_request)
PX4_TOPIC(parameter_primary_set_value_request, parameter_set_value_request_s, 24, 2288981198u, PX4_FIELDS_parameter_set_value_request)
