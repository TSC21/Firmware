// Generated from msg/CameraStatus.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct camera_status_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	uint32_t active_sys_id; ///< mavlink system id of the currently active camera
	uint8_t active_comp_id; ///< mavlink component id of currently active camera
	uint8_t _padding0[3];
};

PX4_MESSAGES_END

#define PX4_FIELDS_camera_status "camera_status:uint64_t timestamp;uint32_t active_sys_id;uint8_t active_comp_id;uint8_t[3] _padding0;"

PX4_TOPIC(camera_status, camera_status_s, 16, 993897294u, PX4_FIELDS_camera_status)
