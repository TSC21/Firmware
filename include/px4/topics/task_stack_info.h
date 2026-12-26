// Generated from msg/TaskStackInfo.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct task_stack_info_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	uint16_t stack_free;
	char task_name[24];
	uint8_t _padding0[6];
#ifdef __cplusplus

	static constexpr uint8_t ORB_QUEUE_LENGTH = 2;
#endif
};

PX4_MESSAGES_END

#ifndef __cplusplus
#define TASK_STACK_INFO_ORB_QUEUE_LENGTH 2
#endif

#define PX4_FIELDS_task_stack_info "task_stack_info:uint64_t timestamp;uint16_t stack_free;char[24] task_name;uint8_t[6] _padding0;"

PX4_TOPIC(task_stack_info, task_stack_info_s, 40, 2011359054u, PX4_FIELDS_task_stack_info)
