// Generated from msg/SensorAirflow.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct sensor_airflow_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	uint32_t device_id; ///< unique device ID for the sensor that does not change between power cycles
	float speed; ///< the speed being reported by the wind / airflow sensor
	float direction; ///< the direction being reported by the wind / airflow sensor
	uint8_t status; ///< Status code from the sensor
	uint8_t _padding0[3];
};

PX4_MESSAGES_END

#define PX4_FIELDS_sensor_airflow "sensor_airflow:uint64_t timestamp;uint32_t device_id;float speed;float direction;uint8_t status;uint8_t[3] _padding0;"

PX4_TOPIC(sensor_airflow, sensor_airflow_s, 24, 3249708820u, PX4_FIELDS_sensor_airflow)
