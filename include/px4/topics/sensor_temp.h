// Generated from msg/SensorTemp.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct sensor_temp_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	uint32_t device_id; ///< unique device ID for the sensor that does not change between power cycles
	float temperature; ///< Temperature provided by sensor (Celsius)
};

PX4_MESSAGES_END

#define PX4_FIELDS_sensor_temp "sensor_temp:uint64_t timestamp;uint32_t device_id;float temperature;"

PX4_TOPIC(sensor_temp, sensor_temp_s, 16, 4187800107u, PX4_FIELDS_sensor_temp)
