// Generated from msg/SensorPreflightMag.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct sensor_preflight_mag_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	float mag_inconsistency_angle; ///< maximum angle between magnetometer instance field vectors in radians.
	uint8_t _padding0[4];
};

PX4_MESSAGES_END

#define PX4_FIELDS_sensor_preflight_mag "sensor_preflight_mag:uint64_t timestamp;float mag_inconsistency_angle;uint8_t[4] _padding0;"

PX4_TOPIC(sensor_preflight_mag, sensor_preflight_mag_s, 16, 1006247083u, PX4_FIELDS_sensor_preflight_mag)
