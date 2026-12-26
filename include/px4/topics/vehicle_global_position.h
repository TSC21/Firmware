// Generated from msg/versioned/VehicleGlobalPosition.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct vehicle_global_position_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	uint64_t timestamp_sample; ///< the timestamp of the raw data (microseconds)
	double lat; ///< Latitude, (degrees)
	double lon; ///< Longitude, (degrees)
	float alt; ///< Altitude AMSL, (meters)
	float alt_ellipsoid; ///< Altitude above ellipsoid, (meters)
	float delta_alt; ///< Reset delta for altitude
	float delta_terrain; ///< Reset delta for terrain
	float eph; ///< Standard deviation of horizontal position error, (metres)
	float epv; ///< Standard deviation of vertical position error, (metres)
	float terrain_alt; ///< Terrain altitude WGS84, (metres)
	bool lat_lon_valid;
	bool alt_valid;
	uint8_t lat_lon_reset_counter; ///< Counter for reset events on horizontal position coordinates
	uint8_t alt_reset_counter; ///< Counter for reset events on altitude
	uint8_t terrain_reset_counter; ///< Counter for reset events on terrain
	bool terrain_alt_valid; ///< Terrain altitude estimate is valid, also with range finder height reference (then constant)
	bool dead_reckoning; ///< True if this position is estimated through dead-reckoning
	uint8_t _padding0[5];
#ifdef __cplusplus

	static constexpr uint32_t MESSAGE_VERSION = 0;
#endif
};

PX4_MESSAGES_END

#ifndef __cplusplus
#define VEHICLE_GLOBAL_POSITION_MESSAGE_VERSION 0
#endif

#define PX4_FIELDS_vehicle_global_position "vehicle_global_position:uint64_t timestamp;uint64_t timestamp_sample;double lat;double lon;float alt;float alt_ellipsoid;float delta_alt;float delta_terrain;float eph;float epv;float terrain_alt;bool lat_lon_valid;bool alt_valid;uint8_t lat_lon_reset_counter;uint8_t alt_reset_counter;uint8_t terrain_reset_counter;bool terrain_alt_valid;bool dead_reckoning;uint8_t[5] _padding0;"

PX4_TOPIC(vehicle_global_position, vehicle_global_position_s, 72, 2453447525u, PX4_FIELDS_vehicle_global_position)
PX4_TOPIC(vehicle_global_position_groundtruth, vehicle_global_position_s, 72, 2453447525u, PX4_FIELDS_vehicle_global_position)
PX4_TOPIC(external_ins_global_position, vehicle_global_position_s, 72, 2453447525u, PX4_FIELDS_vehicle_global_position)
PX4_TOPIC(estimator_global_position, vehicle_global_position_s, 72, 2453447525u, PX4_FIELDS_vehicle_global_position)
