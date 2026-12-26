// Generated from msg/SensorsStatus.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct sensors_status_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	uint32_t device_id_primary; ///< current primary device id for reference
	uint32_t device_ids[4];
	float inconsistency[4]; ///< magnitude of difference between sensor instance and mean
	bool healthy[4]; ///< sensor healthy
	uint8_t priority[4];
	bool enabled[4];
	bool external[4];
	uint8_t _padding0[4];
};

PX4_MESSAGES_END

#define PX4_FIELDS_sensors_status "sensors_status:uint64_t timestamp;uint32_t device_id_primary;uint32_t[4] device_ids;float[4] inconsistency;bool[4] healthy;uint8_t[4] priority;bool[4] enabled;bool[4] external;uint8_t[4] _padding0;"

PX4_TOPIC(sensors_status_baro, sensors_status_s, 64, 4047285676u, PX4_FIELDS_sensors_status)
PX4_TOPIC(sensors_status_mag, sensors_status_s, 64, 4047285676u, PX4_FIELDS_sensors_status)
