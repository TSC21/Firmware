// Generated from msg/versioned/VtolVehicleStatus.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct vtol_vehicle_status_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	uint8_t vehicle_vtol_state; ///< current state of the vtol, see VEHICLE_VTOL_STATE
	bool fixed_wing_system_failure; ///< vehicle in fixed-wing system failure failsafe mode (after quad-chute)
	uint8_t _padding0[6];
#ifdef __cplusplus

	static constexpr uint32_t MESSAGE_VERSION = 0;
	static constexpr uint8_t VEHICLE_VTOL_STATE_UNDEFINED = 0;
	static constexpr uint8_t VEHICLE_VTOL_STATE_TRANSITION_TO_FW = 1;
	static constexpr uint8_t VEHICLE_VTOL_STATE_TRANSITION_TO_MC = 2;
	static constexpr uint8_t VEHICLE_VTOL_STATE_MC = 3;
	static constexpr uint8_t VEHICLE_VTOL_STATE_FW = 4;
#endif
};

PX4_MESSAGES_END

#ifndef __cplusplus
#define VTOL_VEHICLE_STATUS_MESSAGE_VERSION 0
#define VTOL_VEHICLE_STATUS_VEHICLE_VTOL_STATE_UNDEFINED 0
#define VTOL_VEHICLE_STATUS_VEHICLE_VTOL_STATE_TRANSITION_TO_FW 1
#define VTOL_VEHICLE_STATUS_VEHICLE_VTOL_STATE_TRANSITION_TO_MC 2
#define VTOL_VEHICLE_STATUS_VEHICLE_VTOL_STATE_MC 3
#define VTOL_VEHICLE_STATUS_VEHICLE_VTOL_STATE_FW 4
#endif

#define PX4_FIELDS_vtol_vehicle_status "vtol_vehicle_status:uint64_t timestamp;uint8_t vehicle_vtol_state;bool fixed_wing_system_failure;uint8_t[6] _padding0;"

PX4_TOPIC(vtol_vehicle_status, vtol_vehicle_status_s, 16, 239149478u, PX4_FIELDS_vtol_vehicle_status)
