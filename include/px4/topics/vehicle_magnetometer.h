// Generated from msg/VehicleMagnetometer.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct vehicle_magnetometer_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	uint64_t timestamp_sample; ///< the timestamp of the raw data (microseconds)
	uint32_t device_id; ///< unique device ID for the selected magnetometer
	float magnetometer_ga[3]; ///< Magnetic field in the FRD body frame XYZ-axis in Gauss
	uint8_t calibration_count; ///< Calibration changed counter. Monotonically increases whenever calibration changes.
	uint8_t _padding0[7];
};

PX4_MESSAGES_END

#define PX4_FIELDS_vehicle_magnetometer "vehicle_magnetometer:uint64_t timestamp;uint64_t timestamp_sample;uint32_t device_id;float[3] magnetometer_ga;uint8_t calibration_count;uint8_t[7] _padding0;"

PX4_TOPIC(vehicle_magnetometer, vehicle_magnetometer_s, 40, 981486736u, PX4_FIELDS_vehicle_magnetometer)
