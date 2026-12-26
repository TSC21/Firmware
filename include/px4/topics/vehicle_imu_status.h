// Generated from msg/VehicleImuStatus.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct vehicle_imu_status_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	uint32_t accel_device_id; ///< unique device ID for the sensor that does not change between power cycles
	uint32_t gyro_device_id; ///< unique device ID for the sensor that does not change between power cycles
	uint32_t accel_clipping[3]; ///< total clipping per axis
	uint32_t gyro_clipping[3]; ///< total clipping per axis
	uint32_t accel_error_count;
	uint32_t gyro_error_count;
	float accel_rate_hz;
	float gyro_rate_hz;
	float accel_raw_rate_hz; ///< full raw sensor sample rate (Hz)
	float gyro_raw_rate_hz; ///< full raw sensor sample rate (Hz)
	float accel_vibration_metric; ///< high frequency vibration level in the accelerometer data (m/s/s)
	float gyro_vibration_metric; ///< high frequency vibration level in the gyro data (rad/s)
	float delta_angle_coning_metric; ///< average IMU delta angle coning correction (rad^2)
	float mean_accel[3]; ///< average accelerometer readings since last publication
	float mean_gyro[3]; ///< average gyroscope readings since last publication
	float var_accel[3]; ///< accelerometer variance since last publication
	float var_gyro[3]; ///< gyroscope variance since last publication
	float temperature_accel;
	float temperature_gyro;
	uint8_t _padding0[4];
};

PX4_MESSAGES_END

#define PX4_FIELDS_vehicle_imu_status "vehicle_imu_status:uint64_t timestamp;uint32_t accel_device_id;uint32_t gyro_device_id;uint32_t[3] accel_clipping;uint32_t[3] gyro_clipping;uint32_t accel_error_count;uint32_t gyro_error_count;float accel_rate_hz;float gyro_rate_hz;float accel_raw_rate_hz;float gyro_raw_rate_hz;float accel_vibration_metric;float gyro_vibration_metric;float delta_angle_coning_metric;float[3] mean_accel;float[3] mean_gyro;float[3] var_accel;float[3] var_gyro;float temperature_accel;float temperature_gyro;uint8_t[4] _padding0;"

PX4_TOPIC(vehicle_imu_status, vehicle_imu_status_s, 136, 142016881u, PX4_FIELDS_vehicle_imu_status)
