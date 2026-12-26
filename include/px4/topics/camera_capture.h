// Generated from msg/CameraCapture.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct camera_capture_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	uint64_t timestamp_utc; ///< Capture time in UTC / GPS time
	double lat; ///< Latitude in degrees (WGS84)
	double lon; ///< Longitude in degrees (WGS84)
	uint32_t seq; ///< Image sequence number
	float alt; ///< Altitude (AMSL)
	float ground_distance; ///< Altitude above ground (meters)
	float q[4]; ///< Attitude of the camera relative to NED earth-fixed frame when using a gimbal, otherwise vehicle attitude
	int8_t result; ///< 1 for success, 0 for failure, -1 if camera does not provide feedback
	bool report; ///< Report this capture to the ground station (CAMERA_IMAGE_CAPTURED); it is always logged regardless
	uint8_t _padding0[2];
};

PX4_MESSAGES_END

#define PX4_FIELDS_camera_capture "camera_capture:uint64_t timestamp;uint64_t timestamp_utc;double lat;double lon;uint32_t seq;float alt;float ground_distance;float[4] q;int8_t result;bool report;uint8_t[2] _padding0;"

PX4_TOPIC(camera_capture, camera_capture_s, 64, 636087742u, PX4_FIELDS_camera_capture)
