// Generated from msg/ExternalGimbalManagerStatus.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct external_gimbal_manager_status_s {
	uint64_t timestamp; ///< [us] Time since system start
	uint32_t flags; ///< [-]
	uint8_t manager_sysid; ///< [-] System id of the external gimbal manager
	uint8_t manager_compid; ///< [-] Component id of the external gimbal manager
	uint8_t gimbal_device_id;
	uint8_t primary_control_sysid;
	uint8_t primary_control_compid;
	uint8_t secondary_control_sysid;
	uint8_t secondary_control_compid;
	uint8_t _padding0[5];
};

PX4_MESSAGES_END

#define PX4_FIELDS_external_gimbal_manager_status "external_gimbal_manager_status:uint64_t timestamp;uint32_t flags;uint8_t manager_sysid;uint8_t manager_compid;uint8_t gimbal_device_id;uint8_t primary_control_sysid;uint8_t primary_control_compid;uint8_t secondary_control_sysid;uint8_t secondary_control_compid;uint8_t[5] _padding0;"

PX4_TOPIC(external_gimbal_manager_status, external_gimbal_manager_status_s, 24, 2601261268u, PX4_FIELDS_external_gimbal_manager_status)
