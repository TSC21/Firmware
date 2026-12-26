// Generated from msg/OpenDroneIdSelfId.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct open_drone_id_self_id_s {
	uint64_t timestamp;
	uint8_t id_or_mac[20];
	uint8_t description_type;
	char description[23];
	uint8_t _padding0[4];
};

PX4_MESSAGES_END

#define PX4_FIELDS_open_drone_id_self_id "open_drone_id_self_id:uint64_t timestamp;uint8_t[20] id_or_mac;uint8_t description_type;char[23] description;uint8_t[4] _padding0;"

PX4_TOPIC(open_drone_id_self_id, open_drone_id_self_id_s, 56, 564657260u, PX4_FIELDS_open_drone_id_self_id)
