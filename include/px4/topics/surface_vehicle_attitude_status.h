// Generated from msg/SurfaceVehicleAttitudeStatus.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct surface_vehicle_attitude_status_s {
	uint64_t timestamp; ///< [us] Time since system start
	float measured_yaw; ///< [rad] [@range -pi, pi] [@frame NED]Measured yaw
	float adjusted_yaw_setpoint; ///< [rad] [@range -pi, pi] [@frame NED] Yaw setpoint that is being tracked (Applied slew rates)
};

PX4_MESSAGES_END

#define PX4_FIELDS_surface_vehicle_attitude_status "surface_vehicle_attitude_status:uint64_t timestamp;float measured_yaw;float adjusted_yaw_setpoint;"

PX4_TOPIC(surface_vehicle_attitude_status, surface_vehicle_attitude_status_s, 16, 3821093784u, PX4_FIELDS_surface_vehicle_attitude_status)
