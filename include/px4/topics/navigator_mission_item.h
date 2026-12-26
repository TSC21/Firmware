// Generated from msg/NavigatorMissionItem.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct navigator_mission_item_s {
	uint64_t timestamp; ///< [us] Time since system start
	float latitude; ///< [deg] Latitude
	float longitude; ///< [deg] Longitude
	float time_inside; ///< [s] Time the vehicle has to stay inside the acceptance radius before the item is considered reached
	float acceptance_radius; ///< [m] Radius around the item position within which the item is considered reached
	float loiter_radius; ///< [m] Loiter radius. 0 for a VTOL to hover, negative for counter-clockwise
	float yaw; ///< [rad] [@range -pi, pi] [@frame NED] [@invalid NaN to not change yaw] Yaw setpoint
	float altitude; ///< [m] Altitude, referenced as defined by `frame`
	uint16_t sequence_current; ///< [-] Sequence number of the current mission item
	uint16_t nav_cmd; ///< [-] Navigation command, as defined by MAVLink MAV_CMD
	uint8_t frame; ///< [@enum FRAME] Frame of the item, a subset of MAVLink MAV_FRAME. Defines how `altitude` is referenced
	uint8_t origin; ///< [@enum ORIGIN] Where the mission item was generated
	bool loiter_exit_xtrack; ///< Loiter exit location. False: from the center of the loiter, true: from the exit location
	bool force_heading; ///< True if the heading needs to be reached before the item is considered reached
	bool autocontinue; ///< True if the next mission item should follow after this one
	bool vtol_back_transition; ///< True if the item is part of a VTOL back transition sequence
	uint8_t _padding0[2];
#ifdef __cplusplus

	static constexpr uint8_t FRAME_GLOBAL = 0; ///< Altitude above mean sea level (AMSL)
	static constexpr uint8_t FRAME_MISSION = 2; ///< Item without a position, such as a DO command. `latitude`, `longitude` and `altitude` are unused
	static constexpr uint8_t FRAME_GLOBAL_RELATIVE_ALT = 3; ///< Altitude relative to the home position
	static constexpr uint8_t FRAME_GLOBAL_INT = 5; ///< Deprecated MAVLink synonym of FRAME_GLOBAL
	static constexpr uint8_t FRAME_GLOBAL_RELATIVE_ALT_INT = 6; ///< Deprecated MAVLink synonym of FRAME_GLOBAL_RELATIVE_ALT
	static constexpr uint8_t FRAME_GLOBAL_TERRAIN_ALT = 10; ///< Altitude above the terrain below the item
	static constexpr uint8_t FRAME_GLOBAL_TERRAIN_ALT_INT = 11; ///< Deprecated MAVLink synonym of FRAME_GLOBAL_TERRAIN_ALT
	static constexpr uint8_t ORIGIN_MAVLINK = 0; ///< Uploaded through MAVLink
	static constexpr uint8_t ORIGIN_ONBOARD = 1; ///< Generated onboard by navigator
#endif
};

PX4_MESSAGES_END

#ifndef __cplusplus
#define NAVIGATOR_MISSION_ITEM_FRAME_GLOBAL 0
#define NAVIGATOR_MISSION_ITEM_FRAME_MISSION 2
#define NAVIGATOR_MISSION_ITEM_FRAME_GLOBAL_RELATIVE_ALT 3
#define NAVIGATOR_MISSION_ITEM_FRAME_GLOBAL_INT 5
#define NAVIGATOR_MISSION_ITEM_FRAME_GLOBAL_RELATIVE_ALT_INT 6
#define NAVIGATOR_MISSION_ITEM_FRAME_GLOBAL_TERRAIN_ALT 10
#define NAVIGATOR_MISSION_ITEM_FRAME_GLOBAL_TERRAIN_ALT_INT 11
#define NAVIGATOR_MISSION_ITEM_ORIGIN_MAVLINK 0
#define NAVIGATOR_MISSION_ITEM_ORIGIN_ONBOARD 1
#endif

#define PX4_FIELDS_navigator_mission_item "navigator_mission_item:uint64_t timestamp;float latitude;float longitude;float time_inside;float acceptance_radius;float loiter_radius;float yaw;float altitude;uint16_t sequence_current;uint16_t nav_cmd;uint8_t frame;uint8_t origin;bool loiter_exit_xtrack;bool force_heading;bool autocontinue;bool vtol_back_transition;uint8_t[2] _padding0;"

PX4_TOPIC(navigator_mission_item, navigator_mission_item_s, 48, 3926805317u, PX4_FIELDS_navigator_mission_item)
