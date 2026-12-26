// Generated from msg/SensorAccelFifo.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct sensor_accel_fifo_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	uint64_t timestamp_sample;
	uint32_t device_id; ///< unique device ID for the sensor that does not change between power cycles
	float dt; ///< delta time between samples (microseconds)
	float scale; ///< m/s^2 per count
	int16_t x[32]; ///< FRD board frame X-axis raw counts (m/s^2 = x * scale)
	int16_t y[32]; ///< FRD board frame Y-axis raw counts (m/s^2 = y * scale)
	int16_t z[32]; ///< FRD board frame Z-axis raw counts (m/s^2 = z * scale)
	bool is_external; ///< true if the sensor is not mounted on the flight controller board itself
	uint8_t samples; ///< number of valid samples
	uint8_t _padding0[2];
};

PX4_MESSAGES_END

#define PX4_FIELDS_sensor_accel_fifo "sensor_accel_fifo:uint64_t timestamp;uint64_t timestamp_sample;uint32_t device_id;float dt;float scale;int16_t[32] x;int16_t[32] y;int16_t[32] z;bool is_external;uint8_t samples;uint8_t[2] _padding0;"

PX4_TOPIC(sensor_accel_fifo, sensor_accel_fifo_s, 224, 4140038232u, PX4_FIELDS_sensor_accel_fifo)
