// Generated from msg/DatamanRequest.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct dataman_request_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	uint32_t index;
	uint32_t data_length;
	uint16_t client_id;
	uint8_t request_type; ///< id/read/write/clear
	uint8_t item; ///< dm_item_t
	uint8_t data[56];
	uint8_t _padding0[4];
};

PX4_MESSAGES_END

#define PX4_FIELDS_dataman_request "dataman_request:uint64_t timestamp;uint32_t index;uint32_t data_length;uint16_t client_id;uint8_t request_type;uint8_t item;uint8_t[56] data;uint8_t[4] _padding0;"

PX4_TOPIC(dataman_request, dataman_request_s, 80, 3415693392u, PX4_FIELDS_dataman_request)
