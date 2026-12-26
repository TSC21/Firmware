// Generated from msg/PositionControllerLandingStatus.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct position_controller_landing_status_s {
	uint64_t timestamp; ///< [us] time since system start
	float lateral_touchdown_offset; ///< [m] lateral touchdown position offset manually commanded during landing
	bool flaring; ///< true if the aircraft is flaring
	uint8_t abort_status;
	uint8_t _padding0[2];
#ifdef __cplusplus

	static constexpr uint8_t NOT_ABORTED = 0;
	static constexpr uint8_t ABORTED_BY_OPERATOR = 1;
	static constexpr uint8_t TERRAIN_NOT_FOUND = 2; ///< FW_LND_ABORT (1 << 0)
	static constexpr uint8_t TERRAIN_TIMEOUT = 3; ///< FW_LND_ABORT (1 << 1)
	static constexpr uint8_t UNKNOWN_ABORT_CRITERION = 4;
#endif
};

PX4_MESSAGES_END

#ifndef __cplusplus
#define POSITION_CONTROLLER_LANDING_STATUS_NOT_ABORTED 0
#define POSITION_CONTROLLER_LANDING_STATUS_ABORTED_BY_OPERATOR 1
#define POSITION_CONTROLLER_LANDING_STATUS_TERRAIN_NOT_FOUND 2
#define POSITION_CONTROLLER_LANDING_STATUS_TERRAIN_TIMEOUT 3
#define POSITION_CONTROLLER_LANDING_STATUS_UNKNOWN_ABORT_CRITERION 4
#endif

#define PX4_FIELDS_position_controller_landing_status "position_controller_landing_status:uint64_t timestamp;float lateral_touchdown_offset;bool flaring;uint8_t abort_status;uint8_t[2] _padding0;"

PX4_TOPIC(position_controller_landing_status, position_controller_landing_status_s, 16, 1110620041u, PX4_FIELDS_position_controller_landing_status)
