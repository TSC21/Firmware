// Generated from msg/SensorSelection.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct sensor_selection_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	uint32_t accel_device_id; ///< unique device ID for the selected accelerometers
	uint32_t gyro_device_id; ///< unique device ID for the selected rate gyros
};

PX4_MESSAGES_END

#define PX4_FIELDS_sensor_selection "sensor_selection:uint64_t timestamp;uint32_t accel_device_id;uint32_t gyro_device_id;"

PX4_TOPIC(sensor_selection, sensor_selection_s, 16, 874358294u, PX4_FIELDS_sensor_selection)
