// Generated from msg/Gripper.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct gripper_s {
	uint64_t timestamp;
	int8_t command; ///< Commanded state for the gripper
	uint8_t _padding0[7];
#ifdef __cplusplus

	static constexpr int8_t COMMAND_GRAB = 0;
	static constexpr int8_t COMMAND_RELEASE = 1;
#endif
};

PX4_MESSAGES_END

#ifndef __cplusplus
#define GRIPPER_COMMAND_GRAB 0
#define GRIPPER_COMMAND_RELEASE 1
#endif

#define PX4_FIELDS_gripper "gripper:uint64_t timestamp;int8_t command;uint8_t[7] _padding0;"

PX4_TOPIC(gripper, gripper_s, 16, 3780085177u, PX4_FIELDS_gripper)
