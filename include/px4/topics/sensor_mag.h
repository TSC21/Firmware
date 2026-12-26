// Generated from msg/SensorMag.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct sensor_mag_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	uint64_t timestamp_sample;
	uint32_t device_id; ///< unique device ID for the sensor that does not change between power cycles
	float x; ///< [Gauss] magnetic field in the FRD board frame X-axis
	float y; ///< [Gauss] magnetic field in the FRD board frame Y-axis
	float z; ///< [Gauss] magnetic field in the FRD board frame Z-axis
	float temperature; ///< [°C] Temperature.
	float range; ///< [Gauss] full-scale measurement range, 0 if unknown
	uint32_t error_count;
	bool is_external; ///< true if the sensor is not mounted on the flight controller board itself
	uint8_t _padding0[3];
#ifdef __cplusplus

	static constexpr uint8_t ORB_QUEUE_LENGTH = 4;
#endif
};

PX4_MESSAGES_END

#ifndef __cplusplus
#define SENSOR_MAG_ORB_QUEUE_LENGTH 4
#endif

#define PX4_FIELDS_sensor_mag "sensor_mag:uint64_t timestamp;uint64_t timestamp_sample;uint32_t device_id;float x;float y;float z;float temperature;float range;uint32_t error_count;bool is_external;uint8_t[3] _padding0;"

PX4_TOPIC(sensor_mag, sensor_mag_s, 48, 199568013u, PX4_FIELDS_sensor_mag)
