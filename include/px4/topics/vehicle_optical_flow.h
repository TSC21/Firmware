// Generated from msg/VehicleOpticalFlow.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct vehicle_optical_flow_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	uint64_t timestamp_sample;
	uint32_t device_id; ///< unique device ID for the sensor that does not change between power cycles
	float pixel_flow[2]; ///< (radians) accumulated optical flow in radians where a positive value is produced by a RH rotation about the body axis
	float delta_angle[3]; ///< (radians) accumulated gyro radians where a positive value is produced by a RH rotation of the sensor about the body axis. (NAN if unavailable)
	float distance_m; ///< (meters) Distance to the center of the flow field (NAN if unavailable)
	uint32_t integration_timespan_us; ///< (microseconds) accumulation timespan in microseconds
	float max_flow_rate; ///< (radians/s) Magnitude of maximum angular which the optical flow sensor can measure reliably
	float min_ground_distance; ///< (meters) Minimum distance from ground at which the optical flow sensor operates reliably
	float max_ground_distance; ///< (meters) Maximum distance from ground at which the optical flow sensor operates reliably
	float position_offset[3]; ///< (meters) Position of the sensor focal point in body FRD frame, relative to the vehicle centre of gravity
	uint8_t quality; ///< Average of quality of accumulated frames, 0: bad quality, 255: maximum quality
	uint8_t _padding0[7];
};

PX4_MESSAGES_END

#define PX4_FIELDS_vehicle_optical_flow "vehicle_optical_flow:uint64_t timestamp;uint64_t timestamp_sample;uint32_t device_id;float[2] pixel_flow;float[3] delta_angle;float distance_m;uint32_t integration_timespan_us;float max_flow_rate;float min_ground_distance;float max_ground_distance;float[3] position_offset;uint8_t quality;uint8_t[7] _padding0;"

PX4_TOPIC(vehicle_optical_flow, vehicle_optical_flow_s, 80, 2364140524u, PX4_FIELDS_vehicle_optical_flow)
