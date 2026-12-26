// Generated from msg/versioned/AuxGlobalPosition.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct aux_global_position_s {
	uint64_t timestamp; ///< [us] Time since system start
	uint64_t timestamp_sample; ///< [us] Timestamp of the raw data
	double lat; ///< [deg] Latitude in WGS84
	double lon; ///< [deg] Longitude in WGS84
	float alt; ///< [m] [@invalid NaN] Altitude above mean sea level (AMSL)
	float eph; ///< [m] [@invalid NaN] Std dev of horizontal position, lower bounded by NOISE param
	float epv; ///< [m] [@invalid NaN] Std dev of vertical position, lower bounded by NOISE param
	uint8_t id; ///< [-] Unique identifier for the AGP source
	uint8_t source; ///< [@enum SOURCE] Source type of the position data (based on mavlink::GLOBAL_POSITION_SRC)
	uint8_t lat_lon_reset_counter; ///< [-] Counter for reset events on horizontal position coordinates
	uint8_t _padding0[1];
#ifdef __cplusplus

	static constexpr uint32_t MESSAGE_VERSION = 1;
	static constexpr uint8_t SOURCE_UNKNOWN = 0; ///< Unknown source
	static constexpr uint8_t SOURCE_GNSS = 1; ///< GNSS
	static constexpr uint8_t SOURCE_VISION = 2; ///< Vision
	static constexpr uint8_t SOURCE_PSEUDOLITES = 3; ///< Pseudolites
	static constexpr uint8_t SOURCE_TERRAIN = 4; ///< Terrain
	static constexpr uint8_t SOURCE_MAGNETIC = 5; ///< Magnetic
	static constexpr uint8_t SOURCE_ESTIMATOR = 6; ///< Estimator
	static constexpr uint8_t SOURCE_LEO = 7; ///< Low Earth Orbit satellite-based positioning
#endif
};

PX4_MESSAGES_END

#ifndef __cplusplus
#define AUX_GLOBAL_POSITION_MESSAGE_VERSION 1
#define AUX_GLOBAL_POSITION_SOURCE_UNKNOWN 0
#define AUX_GLOBAL_POSITION_SOURCE_GNSS 1
#define AUX_GLOBAL_POSITION_SOURCE_VISION 2
#define AUX_GLOBAL_POSITION_SOURCE_PSEUDOLITES 3
#define AUX_GLOBAL_POSITION_SOURCE_TERRAIN 4
#define AUX_GLOBAL_POSITION_SOURCE_MAGNETIC 5
#define AUX_GLOBAL_POSITION_SOURCE_ESTIMATOR 6
#define AUX_GLOBAL_POSITION_SOURCE_LEO 7
#endif

#define PX4_FIELDS_aux_global_position "aux_global_position:uint64_t timestamp;uint64_t timestamp_sample;double lat;double lon;float alt;float eph;float epv;uint8_t id;uint8_t source;uint8_t lat_lon_reset_counter;uint8_t[1] _padding0;"

PX4_TOPIC(aux_global_position, aux_global_position_s, 48, 614444482u, PX4_FIELDS_aux_global_position)
