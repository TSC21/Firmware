// Generated from msg/ButtonEvent.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct button_event_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	bool triggered; ///< Set to true if the event is triggered
	uint8_t _padding0[7];
#ifdef __cplusplus

	static constexpr uint8_t ORB_QUEUE_LENGTH = 2;
#endif
};

PX4_MESSAGES_END

#ifndef __cplusplus
#define BUTTON_EVENT_ORB_QUEUE_LENGTH 2
#endif

#define PX4_FIELDS_button_event "button_event:uint64_t timestamp;bool triggered;uint8_t[7] _padding0;"

PX4_TOPIC(button_event, button_event_s, 16, 1572394780u, PX4_FIELDS_button_event)
PX4_TOPIC(safety_button, button_event_s, 16, 1572394780u, PX4_FIELDS_button_event)
