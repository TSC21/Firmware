// Generated from msg/SensorOpticalFlow.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct sensor_optical_flow_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	uint64_t timestamp_sample;
	uint32_t device_id; ///< unique device ID for the sensor that does not change between power cycles
	float pixel_flow[2]; ///< (radians) optical flow in radians where a positive value is produced by a RH rotation of the sensor about the body axis
	float delta_angle[3]; ///< (radians) accumulated gyro radians where a positive value is produced by a RH rotation about the body axis. Set to NaN if flow sensor does not have 3-axis gyro data.
	float distance_m; ///< (meters) Distance to the center of the flow field
	uint32_t integration_timespan_us; ///< (microseconds) accumulation timespan in microseconds
	uint32_t error_count;
	float max_flow_rate; ///< (radians/s) Magnitude of maximum angular which the optical flow sensor can measure reliably
	float min_ground_distance; ///< (meters) Minimum distance from ground at which the optical flow sensor operates reliably
	float max_ground_distance; ///< (meters) Maximum distance from ground at which the optical flow sensor operates reliably
	bool delta_angle_available;
	bool distance_available;
	uint8_t quality; ///< quality, 0: bad quality, 255: maximum quality
	uint8_t mode;
	uint8_t _padding0[4];
#ifdef __cplusplus

	static constexpr uint8_t MODE_UNKNOWN = 0;
	static constexpr uint8_t MODE_BRIGHT = 1;
	static constexpr uint8_t MODE_LOWLIGHT = 2;
	static constexpr uint8_t MODE_SUPER_LOWLIGHT = 3;
#endif
};

PX4_MESSAGES_END

#ifndef __cplusplus
#define SENSOR_OPTICAL_FLOW_MODE_UNKNOWN 0
#define SENSOR_OPTICAL_FLOW_MODE_BRIGHT 1
#define SENSOR_OPTICAL_FLOW_MODE_LOWLIGHT 2
#define SENSOR_OPTICAL_FLOW_MODE_SUPER_LOWLIGHT 3
#endif

#define PX4_FIELDS_sensor_optical_flow "sensor_optical_flow:uint64_t timestamp;uint64_t timestamp_sample;uint32_t device_id;float[2] pixel_flow;float[3] delta_angle;float distance_m;uint32_t integration_timespan_us;uint32_t error_count;float max_flow_rate;float min_ground_distance;float max_ground_distance;bool delta_angle_available;bool distance_available;uint8_t quality;uint8_t mode;uint8_t[4] _padding0;"

PX4_TOPIC(sensor_optical_flow, sensor_optical_flow_s, 72, 4130491722u, PX4_FIELDS_sensor_optical_flow)
