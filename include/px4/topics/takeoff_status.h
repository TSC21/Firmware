// Generated from msg/TakeoffStatus.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct takeoff_status_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	float tilt_limit; ///< limited tilt feasibility during takeoff, contains maximum tilt otherwise
	uint8_t takeoff_state;
	uint8_t _padding0[3];
#ifdef __cplusplus

	static constexpr uint8_t TAKEOFF_STATE_UNINITIALIZED = 0;
	static constexpr uint8_t TAKEOFF_STATE_DISARMED = 1;
	static constexpr uint8_t TAKEOFF_STATE_SPOOLUP = 2;
	static constexpr uint8_t TAKEOFF_STATE_READY_FOR_TAKEOFF = 3;
	static constexpr uint8_t TAKEOFF_STATE_RAMPUP = 4;
	static constexpr uint8_t TAKEOFF_STATE_FLIGHT = 5;
#endif
};

PX4_MESSAGES_END

#ifndef __cplusplus
#define TAKEOFF_STATUS_TAKEOFF_STATE_UNINITIALIZED 0
#define TAKEOFF_STATUS_TAKEOFF_STATE_DISARMED 1
#define TAKEOFF_STATUS_TAKEOFF_STATE_SPOOLUP 2
#define TAKEOFF_STATUS_TAKEOFF_STATE_READY_FOR_TAKEOFF 3
#define TAKEOFF_STATUS_TAKEOFF_STATE_RAMPUP 4
#define TAKEOFF_STATUS_TAKEOFF_STATE_FLIGHT 5
#endif

#define PX4_FIELDS_takeoff_status "takeoff_status:uint64_t timestamp;float tilt_limit;uint8_t takeoff_state;uint8_t[3] _padding0;"

PX4_TOPIC(takeoff_status, takeoff_status_s, 16, 83183617u, PX4_FIELDS_takeoff_status)
