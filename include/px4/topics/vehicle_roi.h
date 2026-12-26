// Generated from msg/VehicleRoi.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct vehicle_roi_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	double lat; ///< Latitude to point to
	double lon; ///< Longitude to point to
	float alt; ///< Altitude to point to
	float roll_offset; ///< angle offset in rad
	float pitch_offset; ///< angle offset in rad
	float yaw_offset; ///< angle offset in rad
	uint8_t mode; ///< ROI mode (see above)
	uint8_t _padding0[7];
#ifdef __cplusplus

	static constexpr uint8_t ROI_NONE = 0; ///< No region of interest
	static constexpr uint8_t ROI_WPNEXT = 1; ///< Point toward next MISSION with optional offset
	static constexpr uint8_t ROI_WPINDEX = 2; ///< Point toward given MISSION
	static constexpr uint8_t ROI_LOCATION = 3; ///< Point toward fixed location
	static constexpr uint8_t ROI_TARGET = 4; ///< Point toward target
	static constexpr uint8_t ROI_ENUM_END = 5;
#endif
};

PX4_MESSAGES_END

#ifndef __cplusplus
#define VEHICLE_ROI_ROI_NONE 0
#define VEHICLE_ROI_ROI_WPNEXT 1
#define VEHICLE_ROI_ROI_WPINDEX 2
#define VEHICLE_ROI_ROI_LOCATION 3
#define VEHICLE_ROI_ROI_TARGET 4
#define VEHICLE_ROI_ROI_ENUM_END 5
#endif

#define PX4_FIELDS_vehicle_roi "vehicle_roi:uint64_t timestamp;double lat;double lon;float alt;float roll_offset;float pitch_offset;float yaw_offset;uint8_t mode;uint8_t[7] _padding0;"

PX4_TOPIC(vehicle_roi, vehicle_roi_s, 48, 487947637u, PX4_FIELDS_vehicle_roi)
