// Generated from msg/versioned/ArmingCheckRequest.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct arming_check_request_s {
	uint64_t timestamp; ///< [us] Time since system start
	uint32_t valid_registrations_mask; ///< [-] Bitmask of valid registration ID's (the bit is also cleared if flagged as unresponsive)
	uint8_t request_id; ///< [-] Id of this request. Allows correlation with associated ArmingCheckReply messages.
	uint8_t _padding0[3];
#ifdef __cplusplus

	static constexpr uint32_t MESSAGE_VERSION = 1;
#endif
};

PX4_MESSAGES_END

#ifndef __cplusplus
#define ARMING_CHECK_REQUEST_MESSAGE_VERSION 1
#endif

#define PX4_FIELDS_arming_check_request "arming_check_request:uint64_t timestamp;uint32_t valid_registrations_mask;uint8_t request_id;uint8_t[3] _padding0;"

PX4_TOPIC(arming_check_request, arming_check_request_s, 16, 1848233421u, PX4_FIELDS_arming_check_request)
