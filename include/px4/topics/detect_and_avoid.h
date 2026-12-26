// Generated from msg/DetectAndAvoid.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct detect_and_avoid_s {
	uint64_t timestamp; ///< [us] Time since system start
	uint64_t unique_id; ///< [-] Encoded traffic identifier selected in priority order: ICAO address, ADS-B callsign, then reduced UAS ID tail bytes
	float aircraft_dist; ///< [m] Current 3D point-to-point range between ownship and the traffic aircraft
	float aircraft_dist_hor; ///< [m] [@frame NED] Horizontal separation metric. In Crosstrack mode this is the signed crosstrack distance when available, otherwise direct horizontal range
	float aircraft_dist_vert; ///< [m] [@frame NED] Vertical separation between ownship (the current vehicle) and the traffic aircraft
	float expected_min_dist_time; ///< [s] Conservative collision-time estimate from current 3D separation and the sum of ownship and traffic speed magnitudes
	uint8_t unique_id_encoding; ///< [-] Namespace used to decode `unique_id`
	uint8_t conflict_level; ///< [-] Conflict level calculated for this traffic aircraft
	uint8_t _padding0[6];
#ifdef __cplusplus

	static constexpr uint8_t DAA_CONFLICT_LVL_NONE = 0;
	static constexpr uint8_t DAA_CONFLICT_LVL_LOW = 1;
	static constexpr uint8_t DAA_CONFLICT_LVL_MEDIUM = 2;
	static constexpr uint8_t DAA_CONFLICT_LVL_HIGH = 3;
	static constexpr uint8_t DAA_CONFLICT_LVL_CRITICAL = 4;
	static constexpr uint8_t UNIQUE_ID_ENCODING_ICAO = 0; ///< `unique_id` contains an ICAO address
	static constexpr uint8_t UNIQUE_ID_ENCODING_ADSB_CALLSIGN = 1; ///< `unique_id` contains an ADS-B callsign packed into a `uint64`
	static constexpr uint8_t UNIQUE_ID_ENCODING_UAS_ID = 2; ///< `unique_id` contains the reduced tail bytes of a UAS ID
	static constexpr uint8_t ORB_QUEUE_LENGTH = 16;
#endif
};

PX4_MESSAGES_END

#ifndef __cplusplus
#define DETECT_AND_AVOID_DAA_CONFLICT_LVL_NONE 0
#define DETECT_AND_AVOID_DAA_CONFLICT_LVL_LOW 1
#define DETECT_AND_AVOID_DAA_CONFLICT_LVL_MEDIUM 2
#define DETECT_AND_AVOID_DAA_CONFLICT_LVL_HIGH 3
#define DETECT_AND_AVOID_DAA_CONFLICT_LVL_CRITICAL 4
#define DETECT_AND_AVOID_UNIQUE_ID_ENCODING_ICAO 0
#define DETECT_AND_AVOID_UNIQUE_ID_ENCODING_ADSB_CALLSIGN 1
#define DETECT_AND_AVOID_UNIQUE_ID_ENCODING_UAS_ID 2
#define DETECT_AND_AVOID_ORB_QUEUE_LENGTH 16
#endif

#define PX4_FIELDS_detect_and_avoid "detect_and_avoid:uint64_t timestamp;uint64_t unique_id;float aircraft_dist;float aircraft_dist_hor;float aircraft_dist_vert;float expected_min_dist_time;uint8_t unique_id_encoding;uint8_t conflict_level;uint8_t[6] _padding0;"

PX4_TOPIC(detect_and_avoid, detect_and_avoid_s, 40, 1435328271u, PX4_FIELDS_detect_and_avoid)
