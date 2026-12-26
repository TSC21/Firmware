// Generated from msg/SensorHygrometer.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct sensor_hygrometer_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	uint64_t timestamp_sample;
	uint32_t device_id; ///< unique device ID for the sensor that does not change between power cycles
	float temperature; ///< Temperature provided by sensor (Celsius)
	float humidity; ///< Humidity provided by sensor
	uint8_t _padding0[4];
};

PX4_MESSAGES_END

#define PX4_FIELDS_sensor_hygrometer "sensor_hygrometer:uint64_t timestamp;uint64_t timestamp_sample;uint32_t device_id;float temperature;float humidity;uint8_t[4] _padding0;"

PX4_TOPIC(sensor_hygrometer, sensor_hygrometer_s, 32, 2153349126u, PX4_FIELDS_sensor_hygrometer)
