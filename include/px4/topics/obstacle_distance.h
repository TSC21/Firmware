// Generated from msg/ObstacleDistance.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct obstacle_distance_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	float increment; ///< Angular width in degrees of each array element.
	float angle_offset; ///< Relative angle offset of the 0-index element in the distances array. Value of 0 corresponds to forward. Positive is clockwise direction, negative is counter-clockwise.
	uint16_t distances[72]; ///< Distance of obstacles around the UAV with index 0 corresponding to local North. A value of 0 means that the obstacle is right in front of the sensor. A value of max_distance +1 means no obstacle is present. A value of UINT16_MAX for unknown/not used. In a array element, one unit corresponds to 1cm.
	uint16_t min_distance; ///< Minimum distance the sensor can measure in centimeters.
	uint16_t max_distance; ///< Maximum distance the sensor can measure in centimeters.
	uint8_t frame; ///< Coordinate frame of reference for the yaw rotation and offset of the sensor data. Defaults to MAV_FRAME_GLOBAL, which is North aligned. For body-mounted sensors use MAV_FRAME_BODY_FRD, which is vehicle front aligned.
	uint8_t sensor_type; ///< Type from MAV_DISTANCE_SENSOR enum.
	uint8_t _padding0[2];
#ifdef __cplusplus

	static constexpr uint8_t MAV_FRAME_GLOBAL = 0;
	static constexpr uint8_t MAV_FRAME_LOCAL_NED = 1;
	static constexpr uint8_t MAV_FRAME_BODY_FRD = 12;
	static constexpr uint8_t MAV_DISTANCE_SENSOR_LASER = 0;
	static constexpr uint8_t MAV_DISTANCE_SENSOR_ULTRASOUND = 1;
	static constexpr uint8_t MAV_DISTANCE_SENSOR_INFRARED = 2;
	static constexpr uint8_t MAV_DISTANCE_SENSOR_RADAR = 3;
#endif
};

PX4_MESSAGES_END

#ifndef __cplusplus
#define OBSTACLE_DISTANCE_MAV_FRAME_GLOBAL 0
#define OBSTACLE_DISTANCE_MAV_FRAME_LOCAL_NED 1
#define OBSTACLE_DISTANCE_MAV_FRAME_BODY_FRD 12
#define OBSTACLE_DISTANCE_MAV_DISTANCE_SENSOR_LASER 0
#define OBSTACLE_DISTANCE_MAV_DISTANCE_SENSOR_ULTRASOUND 1
#define OBSTACLE_DISTANCE_MAV_DISTANCE_SENSOR_INFRARED 2
#define OBSTACLE_DISTANCE_MAV_DISTANCE_SENSOR_RADAR 3
#endif

#define PX4_FIELDS_obstacle_distance "obstacle_distance:uint64_t timestamp;float increment;float angle_offset;uint16_t[72] distances;uint16_t min_distance;uint16_t max_distance;uint8_t frame;uint8_t sensor_type;uint8_t[2] _padding0;"

PX4_TOPIC(obstacle_distance, obstacle_distance_s, 168, 3597598789u, PX4_FIELDS_obstacle_distance)
PX4_TOPIC(obstacle_distance_fused, obstacle_distance_s, 168, 3597598789u, PX4_FIELDS_obstacle_distance)
