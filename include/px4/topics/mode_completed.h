// Generated from msg/versioned/ModeCompleted.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct mode_completed_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	uint8_t result; ///< One of RESULT_*
	uint8_t nav_state; ///< Source mode (values in VehicleStatus)
	bool enable_handover_mode; ///< set to true to switch to handover_mode after completion. Only applied to external modes, and only while no mode executor is in charge
	uint8_t handover_mode; ///< vehicle_status::NAVIGATION_STATE_*
	uint8_t _padding0[4];
#ifdef __cplusplus

	static constexpr uint32_t MESSAGE_VERSION = 1;
	static constexpr uint8_t RESULT_SUCCESS = 0;
	static constexpr uint8_t RESULT_FAILURE_OTHER = 100; ///< Mode failed (generic error)
#endif
};

PX4_MESSAGES_END

#ifndef __cplusplus
#define MODE_COMPLETED_MESSAGE_VERSION 1
#define MODE_COMPLETED_RESULT_SUCCESS 0
#define MODE_COMPLETED_RESULT_FAILURE_OTHER 100
#endif

#define PX4_FIELDS_mode_completed "mode_completed:uint64_t timestamp;uint8_t result;uint8_t nav_state;bool enable_handover_mode;uint8_t handover_mode;uint8_t[4] _padding0;"

PX4_TOPIC(mode_completed, mode_completed_s, 16, 501636819u, PX4_FIELDS_mode_completed)
