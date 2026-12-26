// Generated from msg/versioned/HomePosition.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct home_position_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	double lat; ///< Latitude in degrees
	double lon; ///< Longitude in degrees
	float alt; ///< Altitude in meters (AMSL)
	float x; ///< X coordinate in meters
	float y; ///< Y coordinate in meters
	float z; ///< Z coordinate in meters
	float roll; ///< Roll angle in radians
	float pitch; ///< Pitch angle in radians
	float yaw; ///< Yaw angle in radians
	uint32_t update_count; ///< update counter of the home position
	bool valid_alt; ///< true when the altitude has been set
	bool valid_hpos; ///< true when the latitude and longitude have been set
	bool valid_lpos; ///< true when the local position (xyz) has been set
	bool valid_attitude; ///< true when the orientation (roll, pitch, yaw) has been set
	bool manual_home; ///< true when home position was set manually
	uint8_t _padding0[3];
#ifdef __cplusplus

	static constexpr uint32_t MESSAGE_VERSION = 2;
#endif
};

PX4_MESSAGES_END

#ifndef __cplusplus
#define HOME_POSITION_MESSAGE_VERSION 2
#endif

#define PX4_FIELDS_home_position "home_position:uint64_t timestamp;double lat;double lon;float alt;float x;float y;float z;float roll;float pitch;float yaw;uint32_t update_count;bool valid_alt;bool valid_hpos;bool valid_lpos;bool valid_attitude;bool manual_home;uint8_t[3] _padding0;"

PX4_TOPIC(home_position, home_position_s, 64, 2081456013u, PX4_FIELDS_home_position)
