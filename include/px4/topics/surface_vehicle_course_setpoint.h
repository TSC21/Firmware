// Generated from msg/SurfaceVehicleCourseSetpoint.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct surface_vehicle_course_setpoint_s {
	uint64_t timestamp; ///< [us] Time since system start
	float course; ///< [rad] [@range -pi, pi] [@frame NED] [@invalid NaN No course; the position controller stays idle] Course over ground to hold
	float speed; ///< [m/s] [@range -inf, inf] [@invalid NaN Defaults to maximum speed] Cruising speed; a negative value drives the vehicle in reverse (rear first) along the course
	float yaw; ///< [rad] [@range -pi, pi] [@frame NED] [@invalid NaN Not considered] Currently unused. Only for omnidirectional vehicles: vehicle yaw while holding the course.
	uint8_t _padding0[4];
};

PX4_MESSAGES_END

#define PX4_FIELDS_surface_vehicle_course_setpoint "surface_vehicle_course_setpoint:uint64_t timestamp;float course;float speed;float yaw;uint8_t[4] _padding0;"

PX4_TOPIC(surface_vehicle_course_setpoint, surface_vehicle_course_setpoint_s, 24, 3820185507u, PX4_FIELDS_surface_vehicle_course_setpoint)
