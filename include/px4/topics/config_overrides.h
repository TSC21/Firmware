// Generated from msg/versioned/ConfigOverrides.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct config_overrides_s {
	uint64_t timestamp; ///< [us] Time since system start
	int16_t defer_failsafes_timeout_s; ///< [s] [@invalid -1 No timeout] Maximum time a failsafe can be deferred. 0 = system default.
	bool disable_auto_disarm; ///< Prevent the drone from automatically disarming after landing (if configured)
	bool defer_failsafes; ///< Defer all deferrable failsafes (until the flag is cleared)
	bool disable_auto_set_home; ///< Prevent the drone from automatically setting the home position on arm or takeoff
	int8_t source_type; ///< [@enum SOURCE_TYPE] Origin of this override
	uint8_t source_id; ///< [-] ID assigned at registration (RegisterExtComponentReply): mode_id for SOURCE_TYPE_MODE, mode_executor_id for SOURCE_TYPE_MODE_EXECUTOR
	uint8_t _padding0[1];
#ifdef __cplusplus

	static constexpr uint32_t MESSAGE_VERSION = 1;
	static constexpr int8_t SOURCE_TYPE_MODE = 0; ///< Override originates from a mode
	static constexpr int8_t SOURCE_TYPE_MODE_EXECUTOR = 1; ///< Override originates from a mode executor
	static constexpr uint8_t ORB_QUEUE_LENGTH = 4;
#endif
};

PX4_MESSAGES_END

#ifndef __cplusplus
#define CONFIG_OVERRIDES_MESSAGE_VERSION 1
#define CONFIG_OVERRIDES_SOURCE_TYPE_MODE 0
#define CONFIG_OVERRIDES_SOURCE_TYPE_MODE_EXECUTOR 1
#define CONFIG_OVERRIDES_ORB_QUEUE_LENGTH 4
#endif

#define PX4_FIELDS_config_overrides "config_overrides:uint64_t timestamp;int16_t defer_failsafes_timeout_s;bool disable_auto_disarm;bool defer_failsafes;bool disable_auto_set_home;int8_t source_type;uint8_t source_id;uint8_t[1] _padding0;"

PX4_TOPIC(config_overrides, config_overrides_s, 16, 702761569u, PX4_FIELDS_config_overrides)
PX4_TOPIC(config_overrides_request, config_overrides_s, 16, 702761569u, PX4_FIELDS_config_overrides)
PX4_TOPIC(config_overrides_confirm, config_overrides_s, 16, 702761569u, PX4_FIELDS_config_overrides)
