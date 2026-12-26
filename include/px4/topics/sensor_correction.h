// Generated from msg/SensorCorrection.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct sensor_correction_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	uint32_t accel_device_ids[4];
	float accel_temperature[4];
	float accel_offset_0[3]; ///< accelerometer 0 offsets in the FRD board frame XYZ-axis in m/s^s
	float accel_offset_1[3]; ///< accelerometer 1 offsets in the FRD board frame XYZ-axis in m/s^s
	float accel_offset_2[3]; ///< accelerometer 2 offsets in the FRD board frame XYZ-axis in m/s^s
	float accel_offset_3[3]; ///< accelerometer 3 offsets in the FRD board frame XYZ-axis in m/s^s
	uint32_t gyro_device_ids[4];
	float gyro_temperature[4];
	float gyro_offset_0[3]; ///< gyro 0 XYZ offsets in the sensor frame in rad/s
	float gyro_offset_1[3]; ///< gyro 1 XYZ offsets in the sensor frame in rad/s
	float gyro_offset_2[3]; ///< gyro 2 XYZ offsets in the sensor frame in rad/s
	float gyro_offset_3[3]; ///< gyro 3 XYZ offsets in the sensor frame in rad/s
	uint32_t mag_device_ids[4];
	float mag_temperature[4];
	float mag_offset_0[3]; ///< magnetometer 0 offsets in the FRD board frame XYZ-axis in m/s^s
	float mag_offset_1[3]; ///< magnetometer 1 offsets in the FRD board frame XYZ-axis in m/s^s
	float mag_offset_2[3]; ///< magnetometer 2 offsets in the FRD board frame XYZ-axis in m/s^s
	float mag_offset_3[3]; ///< magnetometer 3 offsets in the FRD board frame XYZ-axis in m/s^s
	uint32_t baro_device_ids[4];
	float baro_temperature[4];
	float baro_offset_0; ///< barometric pressure 0 offsets in the sensor frame in Pascals
	float baro_offset_1; ///< barometric pressure 1 offsets in the sensor frame in Pascals
	float baro_offset_2; ///< barometric pressure 2 offsets in the sensor frame in Pascals
	float baro_offset_3; ///< barometric pressure 3 offsets in the sensor frame in Pascals
};

PX4_MESSAGES_END

#define PX4_FIELDS_sensor_correction "sensor_correction:uint64_t timestamp;uint32_t[4] accel_device_ids;float[4] accel_temperature;float[3] accel_offset_0;float[3] accel_offset_1;float[3] accel_offset_2;float[3] accel_offset_3;uint32_t[4] gyro_device_ids;float[4] gyro_temperature;float[3] gyro_offset_0;float[3] gyro_offset_1;float[3] gyro_offset_2;float[3] gyro_offset_3;uint32_t[4] mag_device_ids;float[4] mag_temperature;float[3] mag_offset_0;float[3] mag_offset_1;float[3] mag_offset_2;float[3] mag_offset_3;uint32_t[4] baro_device_ids;float[4] baro_temperature;float baro_offset_0;float baro_offset_1;float baro_offset_2;float baro_offset_3;"

PX4_TOPIC(sensor_correction, sensor_correction_s, 296, 279118161u, PX4_FIELDS_sensor_correction)
