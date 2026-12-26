// Generated from msg/RtlStatus.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct rtl_status_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	uint32_t safe_points_id; ///< unique ID of active set of safe_point_items
	bool is_evaluation_pending; ///< flag if the return point needs reevaluation (e.g. new safe points available, but need loading).
	bool has_vtol_approach; ///< flag if approaches are defined for current RTL_TYPE parameter setting
	uint8_t rtl_type; ///< Selected Return type
	uint8_t safe_point_index; ///< index of the chosen safe point, UINT8_MAX if no rally point was chosen
#ifdef __cplusplus

	static constexpr uint8_t RTL_STATUS_TYPE_NONE = 0; ///< Evaluation pending (e.g. rally points loading), or RTL_TYPE 7 has no route
	static constexpr uint8_t RTL_STATUS_TYPE_DIRECT_SAFE_POINT = 1; ///< chosen to directly go to a safe point or home position
	static constexpr uint8_t RTL_STATUS_TYPE_DIRECT_MISSION_LAND = 2; ///< going straight to the beginning of the mission landing
	static constexpr uint8_t RTL_STATUS_TYPE_FOLLOW_MISSION = 3; ///< Following the mission from start index to mission landing. Start index is current WP if in Mission mode, and closest WP otherwise.
	static constexpr uint8_t RTL_STATUS_TYPE_FOLLOW_MISSION_REVERSE = 4; ///< Following the mission in reverse from start index to the beginning of the mission. Start index is previous WP if in Mission mode, and closest WP otherwise.
	static constexpr uint8_t RTL_STATUS_TYPE_FOLLOW_MISSION_SAFE_POINT = 5; ///< Following the mission route to a rally point, the mission landing or Home (RTL_TYPE 7). NONE while it has no route.
#endif
};

PX4_MESSAGES_END

#ifndef __cplusplus
#define RTL_STATUS_RTL_STATUS_TYPE_NONE 0
#define RTL_STATUS_RTL_STATUS_TYPE_DIRECT_SAFE_POINT 1
#define RTL_STATUS_RTL_STATUS_TYPE_DIRECT_MISSION_LAND 2
#define RTL_STATUS_RTL_STATUS_TYPE_FOLLOW_MISSION 3
#define RTL_STATUS_RTL_STATUS_TYPE_FOLLOW_MISSION_REVERSE 4
#define RTL_STATUS_RTL_STATUS_TYPE_FOLLOW_MISSION_SAFE_POINT 5
#endif

#define PX4_FIELDS_rtl_status "rtl_status:uint64_t timestamp;uint32_t safe_points_id;bool is_evaluation_pending;bool has_vtol_approach;uint8_t rtl_type;uint8_t safe_point_index;"

PX4_TOPIC(rtl_status, rtl_status_s, 16, 2652528215u, PX4_FIELDS_rtl_status)
