// Generated from msg/SensorCombined.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct sensor_combined_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	float gyro_rad[3]; ///< average angular rate measured in the FRD body frame XYZ-axis in rad/s over the last gyro sampling period
	uint32_t gyro_integral_dt; ///< gyro measurement sampling period in microseconds
	int32_t accelerometer_timestamp_relative; ///< timestamp + accelerometer_timestamp_relative = Accelerometer timestamp
	float accelerometer_m_s2[3]; ///< average value acceleration measured in the FRD body frame XYZ-axis in m/s^2 over the last accelerometer sampling period
	uint32_t accelerometer_integral_dt; ///< accelerometer measurement sampling period in microseconds
	uint8_t accelerometer_clipping; ///< bitfield indicating if there was any accelerometer clipping (per axis) during the integration time frame
	uint8_t gyro_clipping; ///< bitfield indicating if there was any gyro clipping (per axis) during the integration time frame
	uint8_t accel_calibration_count; ///< Calibration changed counter. Monotonically increases whenever accelermeter calibration changes.
	uint8_t gyro_calibration_count; ///< Calibration changed counter. Monotonically increases whenever rate gyro calibration changes.
#ifdef __cplusplus

	static constexpr int32_t RELATIVE_TIMESTAMP_INVALID = 2147483647; ///< (0x7fffffff) If one of the relative timestamps is set to this value, it means the associated sensor values are invalid
	static constexpr uint8_t CLIPPING_X = 1;
	static constexpr uint8_t CLIPPING_Y = 2;
	static constexpr uint8_t CLIPPING_Z = 4;
#endif
};

PX4_MESSAGES_END

#ifndef __cplusplus
#define SENSOR_COMBINED_RELATIVE_TIMESTAMP_INVALID 2147483647
#define SENSOR_COMBINED_CLIPPING_X 1
#define SENSOR_COMBINED_CLIPPING_Y 2
#define SENSOR_COMBINED_CLIPPING_Z 4
#endif

#define PX4_FIELDS_sensor_combined "sensor_combined:uint64_t timestamp;float[3] gyro_rad;uint32_t gyro_integral_dt;int32_t accelerometer_timestamp_relative;float[3] accelerometer_m_s2;uint32_t accelerometer_integral_dt;uint8_t accelerometer_clipping;uint8_t gyro_clipping;uint8_t accel_calibration_count;uint8_t gyro_calibration_count;"

PX4_TOPIC(sensor_combined, sensor_combined_s, 48, 3227736561u, PX4_FIELDS_sensor_combined)
