// Generated from msg/PositionControllerStatus.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct position_controller_status_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	float nav_roll; ///< Roll setpoint [rad]
	float nav_pitch; ///< Pitch setpoint [rad]
	float nav_bearing; ///< Bearing angle[rad]
	float target_bearing; ///< Bearing angle from aircraft to current target [rad]
	float xtrack_error; ///< Signed track error [m]
	float wp_dist; ///< Distance to active (next) waypoint [m]
	float acceptance_radius; ///< Current horizontal acceptance radius [m]
	uint8_t type; ///< Current (applied) position setpoint type (see PositionSetpoint.msg)
	uint8_t _padding0[3];
};

PX4_MESSAGES_END

#define PX4_FIELDS_position_controller_status "position_controller_status:uint64_t timestamp;float nav_roll;float nav_pitch;float nav_bearing;float target_bearing;float xtrack_error;float wp_dist;float acceptance_radius;uint8_t type;uint8_t[3] _padding0;"

PX4_TOPIC(position_controller_status, position_controller_status_s, 40, 3415828145u, PX4_FIELDS_position_controller_status)
