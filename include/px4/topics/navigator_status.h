// Generated from msg/NavigatorStatus.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct navigator_status_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	uint8_t nav_state; ///< Source mode (values in VehicleStatus)
	uint8_t failure; ///< Navigator failure enum
	uint8_t _padding0[6];
#ifdef __cplusplus

	static constexpr uint8_t FAILURE_NONE = 0;
	static constexpr uint8_t FAILURE_HAGL = 1; ///< Target altitude exceeds maximum height above ground
#endif
};

PX4_MESSAGES_END

#ifndef __cplusplus
#define NAVIGATOR_STATUS_FAILURE_NONE 0
#define NAVIGATOR_STATUS_FAILURE_HAGL 1
#endif

#define PX4_FIELDS_navigator_status "navigator_status:uint64_t timestamp;uint8_t nav_state;uint8_t failure;uint8_t[6] _padding0;"

PX4_TOPIC(navigator_status, navigator_status_s, 16, 1191175804u, PX4_FIELDS_navigator_status)
