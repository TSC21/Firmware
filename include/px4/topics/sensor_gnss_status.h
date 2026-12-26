// Generated from msg/SensorGnssStatus.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct sensor_gnss_status_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	uint32_t device_id; ///< unique device ID for the sensor that does not change between power cycles
	bool quality_available; ///< Set to true if quality indicators are available
	uint8_t quality_corrections; ///< Corrections quality from 0 to 10, or 255 if not available
	uint8_t quality_receiver; ///< Overall receiver operating status from 0 to 10, or 255 if not available
	uint8_t quality_gnss_signals; ///< Quality of GNSS signals from 0 to 10, or 255 if not available
	uint8_t quality_post_processing; ///< Expected post processing quality from 0 to 10, or 255 if not available
	uint8_t _padding0[7];
};

PX4_MESSAGES_END

#define PX4_FIELDS_sensor_gnss_status "sensor_gnss_status:uint64_t timestamp;uint32_t device_id;bool quality_available;uint8_t quality_corrections;uint8_t quality_receiver;uint8_t quality_gnss_signals;uint8_t quality_post_processing;uint8_t[7] _padding0;"

PX4_TOPIC(sensor_gnss_status, sensor_gnss_status_s, 24, 2933020990u, PX4_FIELDS_sensor_gnss_status)
