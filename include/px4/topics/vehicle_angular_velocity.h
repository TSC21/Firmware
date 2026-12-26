// Generated from msg/versioned/VehicleAngularVelocity.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct vehicle_angular_velocity_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	uint64_t timestamp_sample; ///< timestamp of the data sample on which this message is based (microseconds)
	float xyz[3]; ///< Bias corrected angular velocity about the FRD body frame XYZ-axis in rad/s
	float xyz_derivative[3]; ///< angular acceleration about the FRD body frame XYZ-axis in rad/s^2
#ifdef __cplusplus

	static constexpr uint32_t MESSAGE_VERSION = 0;
#endif
};

PX4_MESSAGES_END

#ifndef __cplusplus
#define VEHICLE_ANGULAR_VELOCITY_MESSAGE_VERSION 0
#endif

#define PX4_FIELDS_vehicle_angular_velocity "vehicle_angular_velocity:uint64_t timestamp;uint64_t timestamp_sample;float[3] xyz;float[3] xyz_derivative;"

PX4_TOPIC(vehicle_angular_velocity, vehicle_angular_velocity_s, 40, 1221301608u, PX4_FIELDS_vehicle_angular_velocity)
PX4_TOPIC(vehicle_angular_velocity_groundtruth, vehicle_angular_velocity_s, 40, 1221301608u, PX4_FIELDS_vehicle_angular_velocity)
PX4_TOPIC(vehicle_angular_velocity_imu, vehicle_angular_velocity_s, 40, 1221301608u, PX4_FIELDS_vehicle_angular_velocity)
