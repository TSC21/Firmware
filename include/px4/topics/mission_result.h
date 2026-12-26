// Generated from msg/MissionResult.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct mission_result_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	uint32_t mission_id; ///< Id for the mission for which the result was generated
	uint32_t geofence_id; ///< Id for the corresponding geofence for which the result was generated (used for mission feasibility)
	uint32_t home_position_counter; ///< Counter of the home position for which the result was generated (used for mission feasibility)
	int32_t seq_reached; ///< Sequence of the mission item which has been reached, default -1
	uint16_t seq_current; ///< Sequence of the current mission item
	uint16_t seq_total; ///< Total number of mission items
	uint16_t item_changed_index; ///< indicate which item has changed
	uint16_t item_do_jump_remaining; ///< set to the number of do jumps remaining for that item
	bool valid; ///< true if mission is valid
	bool warning; ///< true if mission is valid, but has potentially problematic items leading to safety warnings
	bool finished; ///< true if mission has been completed
	bool failure; ///< true if the mission cannot continue or be completed for some reason
	bool item_do_jump_changed; ///< true if the number of do jumps remaining has changed
	uint8_t execution_mode; ///< indicates the mode in which the mission is executed
	uint8_t _padding0[2];
};

PX4_MESSAGES_END

#define PX4_FIELDS_mission_result "mission_result:uint64_t timestamp;uint32_t mission_id;uint32_t geofence_id;uint32_t home_position_counter;int32_t seq_reached;uint16_t seq_current;uint16_t seq_total;uint16_t item_changed_index;uint16_t item_do_jump_remaining;bool valid;bool warning;bool finished;bool failure;bool item_do_jump_changed;uint8_t execution_mode;uint8_t[2] _padding0;"

PX4_TOPIC(mission_result, mission_result_s, 40, 1892347794u, PX4_FIELDS_mission_result)
