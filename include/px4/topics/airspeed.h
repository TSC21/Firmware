// Generated from msg/Airspeed.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct airspeed_s {
	uint64_t timestamp; ///< [us] Time since system start
	uint64_t timestamp_sample; ///< [us] Timestamp of the raw data
	uint32_t device_id; ///< [-] Unique device ID of the sensor this measurement came from, 0 if unknown
	float indicated_airspeed_m_s; ///< [m/s] Indicated airspeed
	float true_airspeed_m_s; ///< [m/s] True airspeed
	float confidence; ///< [@range 0,1] Confidence value for this sensor
};

PX4_MESSAGES_END

#define PX4_FIELDS_airspeed "airspeed:uint64_t timestamp;uint64_t timestamp_sample;uint32_t device_id;float indicated_airspeed_m_s;float true_airspeed_m_s;float confidence;"

PX4_TOPIC(airspeed, airspeed_s, 32, 2902811813u, PX4_FIELDS_airspeed)
