// Generated from msg/RangingBeacon.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct ranging_beacon_s {
	uint64_t timestamp; ///< [us] time since system start
	uint64_t timestamp_sample; ///< [us] the timestamp of the raw data
	double lat; ///< [deg] Latitude
	double lon; ///< [deg] Longitude
	float range; ///< [m] Range measurement
	float alt; ///< [m] Beacon altitude (frame defined in alt_type)
	float hacc; ///< [m] Groundbeacon horizontal accuracy
	float vacc; ///< [m] Groundbeacon vertical accuracy
	float range_accuracy; ///< [m] Range accuracy estimate
	uint16_t carrier_freq; ///< [MHz] Carrier frequency
	uint8_t beacon_id;
	uint8_t alt_type; ///< [@enum ALT_TYPE] Altitude frame for alt field
	uint8_t sequence_nr;
	uint8_t status;
	uint8_t _padding0[6];
#ifdef __cplusplus

	static constexpr uint8_t ALT_TYPE_WGS84 = 0; ///< Altitude above WGS84 ellipsoid
	static constexpr uint8_t ALT_TYPE_MSL = 1; ///< Altitude above Mean Sea Level (AMSL)
#endif
};

PX4_MESSAGES_END

#ifndef __cplusplus
#define RANGING_BEACON_ALT_TYPE_WGS84 0
#define RANGING_BEACON_ALT_TYPE_MSL 1
#endif

#define PX4_FIELDS_ranging_beacon "ranging_beacon:uint64_t timestamp;uint64_t timestamp_sample;double lat;double lon;float range;float alt;float hacc;float vacc;float range_accuracy;uint16_t carrier_freq;uint8_t beacon_id;uint8_t alt_type;uint8_t sequence_nr;uint8_t status;uint8_t[6] _padding0;"

PX4_TOPIC(ranging_beacon, ranging_beacon_s, 64, 2810662906u, PX4_FIELDS_ranging_beacon)
