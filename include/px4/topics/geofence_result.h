// Generated from msg/GeofenceResult.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct geofence_result_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	bool geofence_emer_max_dist_triggered; ///< true if the emergency geofence check for max distance from Home is triggered
	bool geofence_emer_max_alt_triggered; ///< true if the emergency geofence check for max altitude above Home is triggered
	bool geofence_emer_custom_fence_triggered; ///< true if the emergency geofence check for custom inclusion/exclusion geofence(s) is triggered
	bool geofence_cont_max_dist_triggered; ///< true if the contingency geofence check for max distance from Home is triggered
	bool geofence_cont_custom_fence_triggered; ///< true if the contingency geofence check for custom inclusion/exclusion geofence(s) is triggered
	uint8_t geofence_emer_action; ///< action to take when the emergency geofence is breached
	uint8_t geofence_cont_action; ///< action to take when the contingency geofence is breached, GF_ACTION_NONE while it is disabled
	uint8_t _padding0[1];
#ifdef __cplusplus

	static constexpr uint8_t GF_ACTION_NONE = 0; ///< no action on geofence violation
	static constexpr uint8_t GF_ACTION_WARN = 1; ///< critical mavlink message
	static constexpr uint8_t GF_ACTION_LOITER = 2; ///< switch to AUTO|LOITER
	static constexpr uint8_t GF_ACTION_RTL = 3; ///< switch to AUTO|RTL
	static constexpr uint8_t GF_ACTION_TERMINATE = 4; ///< flight termination
	static constexpr uint8_t GF_ACTION_LAND = 5; ///< switch to AUTO|LAND
#endif
};

PX4_MESSAGES_END

#ifndef __cplusplus
#define GEOFENCE_RESULT_GF_ACTION_NONE 0
#define GEOFENCE_RESULT_GF_ACTION_WARN 1
#define GEOFENCE_RESULT_GF_ACTION_LOITER 2
#define GEOFENCE_RESULT_GF_ACTION_RTL 3
#define GEOFENCE_RESULT_GF_ACTION_TERMINATE 4
#define GEOFENCE_RESULT_GF_ACTION_LAND 5
#endif

#define PX4_FIELDS_geofence_result "geofence_result:uint64_t timestamp;bool geofence_emer_max_dist_triggered;bool geofence_emer_max_alt_triggered;bool geofence_emer_custom_fence_triggered;bool geofence_cont_max_dist_triggered;bool geofence_cont_custom_fence_triggered;uint8_t geofence_emer_action;uint8_t geofence_cont_action;uint8_t[1] _padding0;"

PX4_TOPIC(geofence_result, geofence_result_s, 16, 3600697119u, PX4_FIELDS_geofence_result)
