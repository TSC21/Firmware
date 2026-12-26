// Generated from msg/PositionSetpointTriplet.msg
#pragma once

#include <px4/topic.h>
#include <px4/topics/position_setpoint.h>

PX4_MESSAGES_BEGIN

struct position_setpoint_triplet_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	struct position_setpoint_s previous;
	struct position_setpoint_s current;
	struct position_setpoint_s next;
};

PX4_MESSAGES_END

#define PX4_FIELDS_position_setpoint_triplet "position_setpoint_triplet:uint64_t timestamp;position_setpoint previous;position_setpoint current;position_setpoint next;" "\n" PX4_FIELDS_position_setpoint

PX4_TOPIC(position_setpoint_triplet, position_setpoint_triplet_s, 272, 2822776243u, PX4_FIELDS_position_setpoint_triplet)
