// Generated from msg/GimbalManagerStatus.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct gimbal_manager_status_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	uint32_t flags;
	uint8_t gimbal_device_id;
	uint8_t primary_control_sysid;
	uint8_t primary_control_compid;
	uint8_t secondary_control_sysid;
	uint8_t secondary_control_compid;
	uint8_t _padding0[7];
};

PX4_MESSAGES_END

#define PX4_FIELDS_gimbal_manager_status "gimbal_manager_status:uint64_t timestamp;uint32_t flags;uint8_t gimbal_device_id;uint8_t primary_control_sysid;uint8_t primary_control_compid;uint8_t secondary_control_sysid;uint8_t secondary_control_compid;uint8_t[7] _padding0;"

PX4_TOPIC(gimbal_manager_status, gimbal_manager_status_s, 24, 3414475012u, PX4_FIELDS_gimbal_manager_status)
