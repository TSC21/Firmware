// Generated from msg/SensorGyroFifo.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct sensor_gyro_fifo_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	uint64_t timestamp_sample;
	uint32_t device_id; ///< unique device ID for the sensor that does not change between power cycles
	float dt; ///< delta time between samples (microseconds)
	float scale; ///< rad/s per count
	int16_t x[32]; ///< FRD board frame X-axis raw counts (rad/s = x * scale)
	int16_t y[32]; ///< FRD board frame Y-axis raw counts (rad/s = y * scale)
	int16_t z[32]; ///< FRD board frame Z-axis raw counts (rad/s = z * scale)
	bool is_external; ///< true if the sensor is not mounted on the flight controller board itself
	uint8_t samples; ///< number of valid samples
	uint8_t _padding0[2];
#ifdef __cplusplus

	static constexpr uint8_t ORB_QUEUE_LENGTH = 4;
#endif
};

PX4_MESSAGES_END

#ifndef __cplusplus
#define SENSOR_GYRO_FIFO_ORB_QUEUE_LENGTH 4
#endif

#define PX4_FIELDS_sensor_gyro_fifo "sensor_gyro_fifo:uint64_t timestamp;uint64_t timestamp_sample;uint32_t device_id;float dt;float scale;int16_t[32] x;int16_t[32] y;int16_t[32] z;bool is_external;uint8_t samples;uint8_t[2] _padding0;"

PX4_TOPIC(sensor_gyro_fifo, sensor_gyro_fifo_s, 224, 4140038232u, PX4_FIELDS_sensor_gyro_fifo)
