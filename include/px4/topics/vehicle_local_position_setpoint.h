// Generated from msg/VehicleLocalPositionSetpoint.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct vehicle_local_position_setpoint_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	float x; ///< in meters NED
	float y; ///< in meters NED
	float z; ///< in meters NED
	float vx; ///< in meters/sec
	float vy; ///< in meters/sec
	float vz; ///< in meters/sec
	float acceleration[3]; ///< in meters/sec^2
	float thrust[3]; ///< normalized thrust vector in NED
	float yaw; ///< in radians NED -PI..+PI
	float yawspeed; ///< in radians/sec
};

PX4_MESSAGES_END

#define PX4_FIELDS_vehicle_local_position_setpoint "vehicle_local_position_setpoint:uint64_t timestamp;float x;float y;float z;float vx;float vy;float vz;float[3] acceleration;float[3] thrust;float yaw;float yawspeed;"

PX4_TOPIC(vehicle_local_position_setpoint, vehicle_local_position_setpoint_s, 64, 4071182568u, PX4_FIELDS_vehicle_local_position_setpoint)
