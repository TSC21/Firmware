// Generated from msg/PurePursuitStatus.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct pure_pursuit_status_s {
	uint64_t timestamp; ///< [us] Time since system start
	float lookahead_distance; ///< [m] [@range 0, inf] Lookahead distance of pure the pursuit controller
	float target_bearing; ///< [rad] [@range -pi, pi] [@frame NED] Target bearing calculated by the pure pursuit controller
	float crosstrack_error; ///< [m] [@range -inf (Left of the path), inf (Right of the path)] Shortest distance from the vehicle to the path
	float distance_to_waypoint; ///< [m] [@range -inf, inf]Distance from the vehicle to the current waypoint
	float bearing_to_waypoint; ///< [rad] [@range -pi, pi] [@frame NED]Bearing towards current waypoint
	uint8_t _padding0[4];
};

PX4_MESSAGES_END

#define PX4_FIELDS_pure_pursuit_status "pure_pursuit_status:uint64_t timestamp;float lookahead_distance;float target_bearing;float crosstrack_error;float distance_to_waypoint;float bearing_to_waypoint;uint8_t[4] _padding0;"

PX4_TOPIC(pure_pursuit_status, pure_pursuit_status_s, 32, 1855668171u, PX4_FIELDS_pure_pursuit_status)
