// Generated from msg/DetectAndAvoidMostUrgent.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct detect_and_avoid_most_urgent_s {
	uint64_t timestamp; ///< [us] Time since system start
	uint64_t unique_id; ///< [-] Encoded identifier of the current most urgent traffic aircraft, selected in priority order: ICAO address, ADS-B callsign, then reduced UAS ID tail bytes
	float aircraft_dist; ///< [m] Approximate 3D range to the most urgent traffic aircraft (9999 when empty)
	uint8_t unique_id_encoding; ///< [-] Namespace used to decode `unique_id`
	bool has_action; ///< [-] True if the configured DAA response for this most urgent conflict is stronger than Warn only
	uint8_t conflict_level; ///< [-] Conflict level of the current most urgent active conflict
	uint8_t _padding0[1];
#ifdef __cplusplus

	static constexpr uint8_t UNIQUE_ID_ENCODING_ICAO = 0; ///< `unique_id` contains an ICAO address
	static constexpr uint8_t UNIQUE_ID_ENCODING_ADSB_CALLSIGN = 1; ///< `unique_id` contains an ADS-B callsign packed into a `uint64`
	static constexpr uint8_t UNIQUE_ID_ENCODING_UAS_ID = 2; ///< `unique_id` contains the reduced tail bytes of a UAS ID
#endif
};

PX4_MESSAGES_END

#ifndef __cplusplus
#define DETECT_AND_AVOID_MOST_URGENT_UNIQUE_ID_ENCODING_ICAO 0
#define DETECT_AND_AVOID_MOST_URGENT_UNIQUE_ID_ENCODING_ADSB_CALLSIGN 1
#define DETECT_AND_AVOID_MOST_URGENT_UNIQUE_ID_ENCODING_UAS_ID 2
#endif

#define PX4_FIELDS_detect_and_avoid_most_urgent "detect_and_avoid_most_urgent:uint64_t timestamp;uint64_t unique_id;float aircraft_dist;uint8_t unique_id_encoding;bool has_action;uint8_t conflict_level;uint8_t[1] _padding0;"

PX4_TOPIC(detect_and_avoid_most_urgent, detect_and_avoid_most_urgent_s, 24, 3954506735u, PX4_FIELDS_detect_and_avoid_most_urgent)
