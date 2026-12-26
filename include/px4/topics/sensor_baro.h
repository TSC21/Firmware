// Generated from msg/SensorBaro.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct sensor_baro_s {
	uint64_t timestamp; ///< [us] Time of publication (since system start)
	uint64_t timestamp_sample; ///< [us] Time of raw data capture
	uint32_t device_id; ///< [-] Unique device ID for the sensor that does not change between power cycles
	float pressure; ///< [Pa] Static pressure measurement
	float temperature; ///< [°C] Temperature.
	uint32_t error_count; ///< [-] Number of errors detected by driver.
	bool is_external; ///< [-] True if the sensor is not mounted on the flight controller board itself
	uint8_t _padding0[7];
#ifdef __cplusplus

	static constexpr uint8_t ORB_QUEUE_LENGTH = 4;
#endif
};

PX4_MESSAGES_END

#ifndef __cplusplus
#define SENSOR_BARO_ORB_QUEUE_LENGTH 4
#endif

#define PX4_FIELDS_sensor_baro "sensor_baro:uint64_t timestamp;uint64_t timestamp_sample;uint32_t device_id;float pressure;float temperature;uint32_t error_count;bool is_external;uint8_t[7] _padding0;"

PX4_TOPIC(sensor_baro, sensor_baro_s, 40, 2059670363u, PX4_FIELDS_sensor_baro)
