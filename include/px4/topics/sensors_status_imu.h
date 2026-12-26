// Generated from msg/SensorsStatusImu.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct sensors_status_imu_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	uint32_t accel_device_id_primary; ///< current primary accel device id for reference
	uint32_t accel_device_ids[4];
	float accel_inconsistency_m_s_s[4]; ///< magnitude of acceleration difference between IMU instance and mean in m/s^2.
	float accel_accumulated_error_m_s[4]; ///< inconsistency above SENS_IMU_INC_ACC integrated over time in m/s, NAN for an absent sensor or without the check
	uint32_t gyro_device_id_primary; ///< current primary gyro device id for reference
	uint32_t gyro_device_ids[4];
	float gyro_inconsistency_rad_s[4]; ///< magnitude of angular rate difference between IMU instance and mean in (rad/s).
	float gyro_accumulated_error_rad[4]; ///< inconsistency above SENS_IMU_INC_RAT integrated over time in rad, NAN for an absent sensor or without the check
	uint8_t accel_health[4]; ///< HEALTH_* of each accelerometer
	uint8_t accel_priority[4];
	uint8_t gyro_health[4]; ///< HEALTH_* of each gyro
	uint8_t gyro_priority[4];
#ifdef __cplusplus

	static constexpr uint8_t HEALTH_ABSENT = 0;
	static constexpr uint8_t HEALTH_OK = 1;
	static constexpr uint8_t HEALTH_FAULTY = 2; ///< no data, stale data, timeout or driver errors
	static constexpr uint8_t HEALTH_INCONSISTENT = 3; ///< differs from the other sensors by more than the SENS_IMU_INC_* limits
	static constexpr uint8_t HEALTH_DISAGREEMENT = 4; ///< the sensors differ by more than the SENS_IMU_INC_* limits and the faulty one cannot be identified
#endif
};

PX4_MESSAGES_END

#ifndef __cplusplus
#define SENSORS_STATUS_IMU_HEALTH_ABSENT 0
#define SENSORS_STATUS_IMU_HEALTH_OK 1
#define SENSORS_STATUS_IMU_HEALTH_FAULTY 2
#define SENSORS_STATUS_IMU_HEALTH_INCONSISTENT 3
#define SENSORS_STATUS_IMU_HEALTH_DISAGREEMENT 4
#endif

#define PX4_FIELDS_sensors_status_imu "sensors_status_imu:uint64_t timestamp;uint32_t accel_device_id_primary;uint32_t[4] accel_device_ids;float[4] accel_inconsistency_m_s_s;float[4] accel_accumulated_error_m_s;uint32_t gyro_device_id_primary;uint32_t[4] gyro_device_ids;float[4] gyro_inconsistency_rad_s;float[4] gyro_accumulated_error_rad;uint8_t[4] accel_health;uint8_t[4] accel_priority;uint8_t[4] gyro_health;uint8_t[4] gyro_priority;"

PX4_TOPIC(sensors_status_imu, sensors_status_imu_s, 128, 825541385u, PX4_FIELDS_sensors_status_imu)
