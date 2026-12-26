// Generated from msg/VehicleTorqueSetpoint.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct vehicle_torque_setpoint_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	uint64_t timestamp_sample; ///< timestamp of the data sample on which this message is based (microseconds)
	float xyz[3]; ///< torque setpoint about X, Y, Z body axis (normalized)
	uint8_t _padding0[4];
};

PX4_MESSAGES_END

#define PX4_FIELDS_vehicle_torque_setpoint "vehicle_torque_setpoint:uint64_t timestamp;uint64_t timestamp_sample;float[3] xyz;uint8_t[4] _padding0;"

PX4_TOPIC(vehicle_torque_setpoint, vehicle_torque_setpoint_s, 32, 1728613989u, PX4_FIELDS_vehicle_torque_setpoint)
PX4_TOPIC(vehicle_torque_setpoint_virtual_fw, vehicle_torque_setpoint_s, 32, 1728613989u, PX4_FIELDS_vehicle_torque_setpoint)
PX4_TOPIC(vehicle_torque_setpoint_virtual_mc, vehicle_torque_setpoint_s, 32, 1728613989u, PX4_FIELDS_vehicle_torque_setpoint)
