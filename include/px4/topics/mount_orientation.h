// Generated from msg/MountOrientation.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct mount_orientation_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	float attitude_euler_angle[3]; ///< Attitude/direction of the mount as euler angles in rad
	uint8_t _padding0[4];
};

PX4_MESSAGES_END

#define PX4_FIELDS_mount_orientation "mount_orientation:uint64_t timestamp;float[3] attitude_euler_angle;uint8_t[4] _padding0;"

PX4_TOPIC(mount_orientation, mount_orientation_s, 24, 3584440165u, PX4_FIELDS_mount_orientation)
