// Generated from msg/CameraTrigger.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct camera_trigger_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	uint64_t timestamp_utc; ///< UTC timestamp
	uint32_t seq; ///< Image sequence number
	bool feedback; ///< Trigger feedback from camera
	uint8_t seq_reset_counter; ///< Incremented each time the trigger sequence is reset, not set if feedback is true
	uint8_t _padding0[2];
#ifdef __cplusplus

	static constexpr uint32_t ORB_QUEUE_LENGTH = 2;
#endif
};

PX4_MESSAGES_END

#ifndef __cplusplus
#define CAMERA_TRIGGER_ORB_QUEUE_LENGTH 2
#endif

#define PX4_FIELDS_camera_trigger "camera_trigger:uint64_t timestamp;uint64_t timestamp_utc;uint32_t seq;bool feedback;uint8_t seq_reset_counter;uint8_t[2] _padding0;"

PX4_TOPIC(camera_trigger, camera_trigger_s, 24, 916621335u, PX4_FIELDS_camera_trigger)
