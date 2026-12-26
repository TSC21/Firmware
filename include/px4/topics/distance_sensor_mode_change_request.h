// Generated from msg/DistanceSensorModeChangeRequest.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct distance_sensor_mode_change_request_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	uint8_t request_on_off; ///< request to disable/enable the distance sensor
	uint8_t _padding0[7];
#ifdef __cplusplus

	static constexpr uint8_t REQUEST_OFF = 0;
	static constexpr uint8_t REQUEST_ON = 1;
#endif
};

PX4_MESSAGES_END

#ifndef __cplusplus
#define DISTANCE_SENSOR_MODE_CHANGE_REQUEST_REQUEST_OFF 0
#define DISTANCE_SENSOR_MODE_CHANGE_REQUEST_REQUEST_ON 1
#endif

#define PX4_FIELDS_distance_sensor_mode_change_request "distance_sensor_mode_change_request:uint64_t timestamp;uint8_t request_on_off;uint8_t[7] _padding0;"

PX4_TOPIC(distance_sensor_mode_change_request, distance_sensor_mode_change_request_s, 16, 932707816u, PX4_FIELDS_distance_sensor_mode_change_request)
