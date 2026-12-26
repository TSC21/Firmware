// Generated from msg/SensorGyro.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct sensor_gyro_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	uint64_t timestamp_sample;
	uint32_t device_id; ///< unique device ID for the sensor that does not change between power cycles
	float x; ///< angular velocity in the FRD board frame X-axis in rad/s
	float y; ///< angular velocity in the FRD board frame Y-axis in rad/s
	float z; ///< angular velocity in the FRD board frame Z-axis in rad/s
	float temperature; ///< temperature in degrees Celsius
	uint32_t error_count;
	bool is_external; ///< true if the sensor is not mounted on the flight controller board itself
	uint8_t clip_counter[3]; ///< clip count per axis in the sample period
	uint8_t samples; ///< number of raw samples that went into this message
	uint8_t _padding0[3];
#ifdef __cplusplus

	static constexpr uint8_t ORB_QUEUE_LENGTH = 8;
#endif
};

PX4_MESSAGES_END

#ifndef __cplusplus
#define SENSOR_GYRO_ORB_QUEUE_LENGTH 8
#endif

#define PX4_FIELDS_sensor_gyro "sensor_gyro:uint64_t timestamp;uint64_t timestamp_sample;uint32_t device_id;float x;float y;float z;float temperature;uint32_t error_count;bool is_external;uint8_t[3] clip_counter;uint8_t samples;uint8_t[3] _padding0;"

PX4_TOPIC(sensor_gyro, sensor_gyro_s, 48, 1881913022u, PX4_FIELDS_sensor_gyro)
