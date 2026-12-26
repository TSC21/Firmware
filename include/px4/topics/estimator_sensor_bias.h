// Generated from msg/EstimatorSensorBias.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct estimator_sensor_bias_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	uint64_t timestamp_sample; ///< the timestamp of the raw data (microseconds)
	uint32_t gyro_device_id; ///< unique device ID for the sensor that does not change between power cycles
	float gyro_bias[3]; ///< gyroscope in-run bias in body frame (rad/s)
	float gyro_bias_limit; ///< magnitude of maximum gyroscope in-run bias in body frame (rad/s)
	float gyro_bias_variance[3];
	uint32_t accel_device_id; ///< unique device ID for the sensor that does not change between power cycles
	float accel_bias[3]; ///< accelerometer in-run bias in body frame (m/s^2)
	float accel_bias_limit; ///< magnitude of maximum accelerometer in-run bias in body frame (m/s^2)
	float accel_bias_variance[3];
	uint32_t mag_device_id; ///< unique device ID for the sensor that does not change between power cycles
	float mag_bias[3]; ///< magnetometer in-run bias in body frame (Gauss)
	float mag_bias_limit; ///< magnitude of maximum magnetometer in-run bias in body frame (Gauss)
	float mag_bias_variance[3];
	bool gyro_bias_valid;
	bool gyro_bias_stable; ///< true when the gyro bias estimate is stable enough to use for calibration
	bool accel_bias_valid;
	bool accel_bias_stable; ///< true when the accel bias estimate is stable enough to use for calibration
	bool mag_bias_valid;
	bool mag_bias_stable; ///< true when the mag bias estimate is stable enough to use for calibration
	uint8_t _padding0[2];
};

PX4_MESSAGES_END

#define PX4_FIELDS_estimator_sensor_bias "estimator_sensor_bias:uint64_t timestamp;uint64_t timestamp_sample;uint32_t gyro_device_id;float[3] gyro_bias;float gyro_bias_limit;float[3] gyro_bias_variance;uint32_t accel_device_id;float[3] accel_bias;float accel_bias_limit;float[3] accel_bias_variance;uint32_t mag_device_id;float[3] mag_bias;float mag_bias_limit;float[3] mag_bias_variance;bool gyro_bias_valid;bool gyro_bias_stable;bool accel_bias_valid;bool accel_bias_stable;bool mag_bias_valid;bool mag_bias_stable;uint8_t[2] _padding0;"

PX4_TOPIC(estimator_sensor_bias, estimator_sensor_bias_s, 120, 1767594550u, PX4_FIELDS_estimator_sensor_bias)
