// Generated from msg/OpenDroneIdSystem.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct open_drone_id_system_s {
	uint64_t timestamp;
	int32_t operator_latitude;
	int32_t operator_longitude;
	float area_ceiling;
	float area_floor;
	float operator_altitude_geo;
	uint16_t area_count;
	uint16_t area_radius;
	uint8_t id_or_mac[20];
	uint8_t operator_location_type;
	uint8_t classification_type;
	uint8_t category_eu;
	uint8_t class_eu;
};

PX4_MESSAGES_END

#define PX4_FIELDS_open_drone_id_system "open_drone_id_system:uint64_t timestamp;int32_t operator_latitude;int32_t operator_longitude;float area_ceiling;float area_floor;float operator_altitude_geo;uint16_t area_count;uint16_t area_radius;uint8_t[20] id_or_mac;uint8_t operator_location_type;uint8_t classification_type;uint8_t category_eu;uint8_t class_eu;"

PX4_TOPIC(open_drone_id_system, open_drone_id_system_s, 56, 3293815591u, PX4_FIELDS_open_drone_id_system)
