// Generated from msg/VehicleThrustSetpoint.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct vehicle_thrust_setpoint_s {
	uint64_t timestamp; ///< [us] Time since system start
	uint64_t timestamp_sample; ///< [us] Timestamp of the data sample on which this message is based
	float xyz[3]; ///< [-] [@range -1, 1] Thrust setpoint along X, Y, Z body axis. If set to NAN the motors affecting this axis are stopped.
	uint8_t _padding0[4];
};

PX4_MESSAGES_END

#define PX4_FIELDS_vehicle_thrust_setpoint "vehicle_thrust_setpoint:uint64_t timestamp;uint64_t timestamp_sample;float[3] xyz;uint8_t[4] _padding0;"

PX4_TOPIC(vehicle_thrust_setpoint, vehicle_thrust_setpoint_s, 32, 1728613989u, PX4_FIELDS_vehicle_thrust_setpoint)
PX4_TOPIC(vehicle_thrust_setpoint_virtual_fw, vehicle_thrust_setpoint_s, 32, 1728613989u, PX4_FIELDS_vehicle_thrust_setpoint)
PX4_TOPIC(vehicle_thrust_setpoint_virtual_mc, vehicle_thrust_setpoint_s, 32, 1728613989u, PX4_FIELDS_vehicle_thrust_setpoint)
