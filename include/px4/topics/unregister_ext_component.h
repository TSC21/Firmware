// Generated from msg/versioned/UnregisterExtComponent.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct unregister_ext_component_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	char name[25]; ///< either the mode name, or component name
	int8_t arming_check_id; ///< arming check registration ID (-1 if not registered)
	int8_t mode_id; ///< assigned mode ID (-1 if not registered)
	int8_t mode_executor_id; ///< assigned mode executor ID (-1 if not registered)
	uint8_t _padding0[4];
#ifdef __cplusplus

	static constexpr uint32_t MESSAGE_VERSION = 0;
#endif
};

PX4_MESSAGES_END

#ifndef __cplusplus
#define UNREGISTER_EXT_COMPONENT_MESSAGE_VERSION 0
#endif

#define PX4_FIELDS_unregister_ext_component "unregister_ext_component:uint64_t timestamp;char[25] name;int8_t arming_check_id;int8_t mode_id;int8_t mode_executor_id;uint8_t[4] _padding0;"

PX4_TOPIC(unregister_ext_component, unregister_ext_component_s, 40, 1478728617u, PX4_FIELDS_unregister_ext_component)
