// Generated from msg/Mission.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct mission_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	int32_t current_seq; ///< default -1, start at the one changed latest
	int32_t land_start_index; ///< Index of the land start marker, if unavailable index of the land item, -1 otherwise
	int32_t land_index; ///< Index of the land item, -1 otherwise
	uint32_t mission_id; ///< indicates updates to the mission, reload from dataman if changed
	uint32_t geofence_id; ///< indicates updates to the geofence, reload from dataman if changed
	uint32_t safe_points_id; ///< indicates updates to the safe points, reload from dataman if changed
	uint16_t count; ///< count of the missions stored in the dataman
	uint8_t mission_dataman_id; ///< default 0, there are two offboard storage places in the dataman: 0 or 1
	uint8_t fence_dataman_id; ///< default 0, there are two offboard storage places in the dataman: 0 or 1
	uint8_t safepoint_dataman_id; ///< default 0, there are two offboard storage places in the dataman: 0 or 1
	uint8_t _padding0[3];
};

PX4_MESSAGES_END

#define PX4_FIELDS_mission "mission:uint64_t timestamp;int32_t current_seq;int32_t land_start_index;int32_t land_index;uint32_t mission_id;uint32_t geofence_id;uint32_t safe_points_id;uint16_t count;uint8_t mission_dataman_id;uint8_t fence_dataman_id;uint8_t safepoint_dataman_id;uint8_t[3] _padding0;"

PX4_TOPIC(mission, mission_s, 40, 3477630560u, PX4_FIELDS_mission)
