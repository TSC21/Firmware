// Generated from msg/DatamanResponse.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct dataman_response_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	uint32_t index;
	uint16_t client_id;
	uint8_t request_type; ///< id/read/write/clear
	uint8_t item; ///< dm_item_t
	uint8_t data[56];
	uint8_t status;
	uint8_t _padding0[7];
#ifdef __cplusplus

	static constexpr uint8_t STATUS_SUCCESS = 0;
	static constexpr uint8_t STATUS_FAILURE_ID_ERR = 1;
	static constexpr uint8_t STATUS_FAILURE_NO_DATA = 2;
	static constexpr uint8_t STATUS_FAILURE_READ_FAILED = 3;
	static constexpr uint8_t STATUS_FAILURE_WRITE_FAILED = 4;
	static constexpr uint8_t STATUS_FAILURE_CLEAR_FAILED = 5;
#endif
};

PX4_MESSAGES_END

#ifndef __cplusplus
#define DATAMAN_RESPONSE_STATUS_SUCCESS 0
#define DATAMAN_RESPONSE_STATUS_FAILURE_ID_ERR 1
#define DATAMAN_RESPONSE_STATUS_FAILURE_NO_DATA 2
#define DATAMAN_RESPONSE_STATUS_FAILURE_READ_FAILED 3
#define DATAMAN_RESPONSE_STATUS_FAILURE_WRITE_FAILED 4
#define DATAMAN_RESPONSE_STATUS_FAILURE_CLEAR_FAILED 5
#endif

#define PX4_FIELDS_dataman_response "dataman_response:uint64_t timestamp;uint32_t index;uint16_t client_id;uint8_t request_type;uint8_t item;uint8_t[56] data;uint8_t status;uint8_t[7] _padding0;"

PX4_TOPIC(dataman_response, dataman_response_s, 80, 1827086878u, PX4_FIELDS_dataman_response)
