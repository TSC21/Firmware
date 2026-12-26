// Generated from msg/VehicleImu.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct vehicle_imu_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	uint64_t timestamp_sample;
	uint32_t accel_device_id; ///< Accelerometer unique device ID for the sensor that does not change between power cycles
	uint32_t gyro_device_id; ///< Gyroscope unique device ID for the sensor that does not change between power cycles
	float delta_angle[3]; ///< delta angle about the FRD body frame XYZ-axis in rad over the integration time frame (delta_angle_dt)
	float delta_velocity[3]; ///< delta velocity in the FRD body frame XYZ-axis in m/s over the integration time frame (delta_velocity_dt)
	uint32_t delta_angle_dt; ///< integration period in microseconds
	uint32_t delta_velocity_dt; ///< integration period in microseconds
	uint8_t delta_angle_clipping; ///< bitfield indicating if there was any gyro clipping (per axis) during the integration time frame
	uint8_t delta_velocity_clipping; ///< bitfield indicating if there was any accelerometer clipping (per axis) during the integration time frame
	uint8_t accel_calibration_count; ///< Calibration changed counter. Monotonically increases whenever accelermeter calibration changes.
	uint8_t gyro_calibration_count; ///< Calibration changed counter. Monotonically increases whenever rate gyro calibration changes.
	uint8_t _padding0[4];
#ifdef __cplusplus

	static constexpr uint8_t CLIPPING_X = 1;
	static constexpr uint8_t CLIPPING_Y = 2;
	static constexpr uint8_t CLIPPING_Z = 4;
#endif
};

PX4_MESSAGES_END

#ifndef __cplusplus
#define VEHICLE_IMU_CLIPPING_X 1
#define VEHICLE_IMU_CLIPPING_Y 2
#define VEHICLE_IMU_CLIPPING_Z 4
#endif

#define PX4_FIELDS_vehicle_imu "vehicle_imu:uint64_t timestamp;uint64_t timestamp_sample;uint32_t accel_device_id;uint32_t gyro_device_id;float[3] delta_angle;float[3] delta_velocity;uint32_t delta_angle_dt;uint32_t delta_velocity_dt;uint8_t delta_angle_clipping;uint8_t delta_velocity_clipping;uint8_t accel_calibration_count;uint8_t gyro_calibration_count;uint8_t[4] _padding0;"

PX4_TOPIC(vehicle_imu, vehicle_imu_s, 64, 2538776174u, PX4_FIELDS_vehicle_imu)
