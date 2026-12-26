// Generated from msg/CollisionConstraints.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct collision_constraints_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	float original_setpoint[2]; ///< velocities demanded
	float adapted_setpoint[2]; ///< velocities allowed
};

PX4_MESSAGES_END

#define PX4_FIELDS_collision_constraints "collision_constraints:uint64_t timestamp;float[2] original_setpoint;float[2] adapted_setpoint;"

PX4_TOPIC(collision_constraints, collision_constraints_s, 24, 4167181265u, PX4_FIELDS_collision_constraints)
