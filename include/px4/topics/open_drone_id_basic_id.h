// Generated from msg/OpenDroneIdBasicId.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct open_drone_id_basic_id_s {
	uint64_t timestamp;
	uint8_t id_or_mac[20]; ///< Only used for drone ID data received from other UAs, no null termination, null filled if shorter
	uint8_t id_type; ///< MAV_ODID_ID_TYPE: indicates the format for the uas_id field
	uint8_t ua_type; ///< MAV_ODID_UA_TYPE: indicates the type of UA (Unmanned Aircraft)
	uint8_t uas_id[20]; ///< UAS (Unmanned Aircraft System) ID following the format specified by id_type, no null termination, null filled if shorter
	uint8_t _padding0[6];
};

PX4_MESSAGES_END

#define PX4_FIELDS_open_drone_id_basic_id "open_drone_id_basic_id:uint64_t timestamp;uint8_t[20] id_or_mac;uint8_t id_type;uint8_t ua_type;uint8_t[20] uas_id;uint8_t[6] _padding0;"

PX4_TOPIC(open_drone_id_basic_id, open_drone_id_basic_id_s, 56, 1542001400u, PX4_FIELDS_open_drone_id_basic_id)
