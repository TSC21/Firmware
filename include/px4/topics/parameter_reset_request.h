// Generated from msg/ParameterResetRequest.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct parameter_reset_request_s {
	uint64_t timestamp;
	uint16_t parameter_index;
	bool reset_all; ///< If this is true then ignore parameter_index
	uint8_t _padding0[5];
#ifdef __cplusplus

	static constexpr uint8_t ORB_QUEUE_LENGTH = 4;
#endif
};

PX4_MESSAGES_END

#ifndef __cplusplus
#define PARAMETER_RESET_REQUEST_ORB_QUEUE_LENGTH 4
#endif

#define PX4_FIELDS_parameter_reset_request "parameter_reset_request:uint64_t timestamp;uint16_t parameter_index;bool reset_all;uint8_t[5] _padding0;"

PX4_TOPIC(parameter_reset_request, parameter_reset_request_s, 16, 4128427617u, PX4_FIELDS_parameter_reset_request)
