// Generated from msg/OpenDroneIdArmStatus.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct open_drone_id_arm_status_s {
	uint64_t timestamp;
	uint8_t status;
	char error[50];
	uint8_t _padding0[5];
};

PX4_MESSAGES_END

#define PX4_FIELDS_open_drone_id_arm_status "open_drone_id_arm_status:uint64_t timestamp;uint8_t status;char[50] error;uint8_t[5] _padding0;"

PX4_TOPIC(open_drone_id_arm_status, open_drone_id_arm_status_s, 64, 1516033198u, PX4_FIELDS_open_drone_id_arm_status)
