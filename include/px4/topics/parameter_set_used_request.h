// Generated from msg/ParameterSetUsedRequest.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct parameter_set_used_request_s {
	uint64_t timestamp;
	uint16_t parameter_index;
	uint8_t _padding0[6];
#ifdef __cplusplus

	static constexpr uint8_t ORB_QUEUE_LENGTH = 64;
#endif
};

PX4_MESSAGES_END

#ifndef __cplusplus
#define PARAMETER_SET_USED_REQUEST_ORB_QUEUE_LENGTH 64
#endif

#define PX4_FIELDS_parameter_set_used_request "parameter_set_used_request:uint64_t timestamp;uint16_t parameter_index;uint8_t[6] _padding0;"

PX4_TOPIC(parameter_set_used_request, parameter_set_used_request_s, 16, 2470069798u, PX4_FIELDS_parameter_set_used_request)
