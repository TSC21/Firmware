// Generated from msg/OpenDroneIdOperatorId.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct open_drone_id_operator_id_s {
	uint64_t timestamp;
	uint8_t id_or_mac[20];
	uint8_t operator_id_type;
	char operator_id[20];
	uint8_t _padding0[7];
};

PX4_MESSAGES_END

#define PX4_FIELDS_open_drone_id_operator_id "open_drone_id_operator_id:uint64_t timestamp;uint8_t[20] id_or_mac;uint8_t operator_id_type;char[20] operator_id;uint8_t[7] _padding0;"

PX4_TOPIC(open_drone_id_operator_id, open_drone_id_operator_id_s, 56, 3436198341u, PX4_FIELDS_open_drone_id_operator_id)
