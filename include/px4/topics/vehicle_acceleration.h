// Generated from msg/VehicleAcceleration.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct vehicle_acceleration_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	uint64_t timestamp_sample; ///< the timestamp of the raw data (microseconds)
	float xyz[3]; ///< Bias corrected acceleration (including gravity) in the FRD body frame XYZ-axis in m/s^2
	uint8_t _padding0[4];
};

PX4_MESSAGES_END

#define PX4_FIELDS_vehicle_acceleration "vehicle_acceleration:uint64_t timestamp;uint64_t timestamp_sample;float[3] xyz;uint8_t[4] _padding0;"

PX4_TOPIC(vehicle_acceleration, vehicle_acceleration_s, 32, 1728613989u, PX4_FIELDS_vehicle_acceleration)
