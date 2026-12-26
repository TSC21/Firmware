// Generated from msg/VehicleConstraints.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct vehicle_constraints_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	float speed_up; ///< in meters/sec
	float speed_down; ///< in meters/sec
	bool want_takeoff; ///< tell the controller to initiate takeoff when idling (ignored during flight)
	uint8_t _padding0[7];
};

PX4_MESSAGES_END

#define PX4_FIELDS_vehicle_constraints "vehicle_constraints:uint64_t timestamp;float speed_up;float speed_down;bool want_takeoff;uint8_t[7] _padding0;"

PX4_TOPIC(vehicle_constraints, vehicle_constraints_s, 24, 4169621221u, PX4_FIELDS_vehicle_constraints)
