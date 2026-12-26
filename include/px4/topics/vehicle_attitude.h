// Generated from msg/versioned/VehicleAttitude.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct vehicle_attitude_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	uint64_t timestamp_sample; ///< the timestamp of the raw data (microseconds)
	float q[4]; ///< Quaternion rotation from the FRD body frame to the NED earth frame
	float delta_q_reset[4]; ///< Amount by which quaternion has changed during last reset
	uint8_t quat_reset_counter; ///< Quaternion reset counter
	uint8_t _padding0[7];
#ifdef __cplusplus

	static constexpr uint32_t MESSAGE_VERSION = 0;
#endif
};

PX4_MESSAGES_END

#ifndef __cplusplus
#define VEHICLE_ATTITUDE_MESSAGE_VERSION 0
#endif

#define PX4_FIELDS_vehicle_attitude "vehicle_attitude:uint64_t timestamp;uint64_t timestamp_sample;float[4] q;float[4] delta_q_reset;uint8_t quat_reset_counter;uint8_t[7] _padding0;"

PX4_TOPIC(vehicle_attitude, vehicle_attitude_s, 56, 180484045u, PX4_FIELDS_vehicle_attitude)
PX4_TOPIC(vehicle_attitude_groundtruth, vehicle_attitude_s, 56, 180484045u, PX4_FIELDS_vehicle_attitude)
PX4_TOPIC(external_ins_attitude, vehicle_attitude_s, 56, 180484045u, PX4_FIELDS_vehicle_attitude)
PX4_TOPIC(estimator_attitude, vehicle_attitude_s, 56, 180484045u, PX4_FIELDS_vehicle_attitude)
