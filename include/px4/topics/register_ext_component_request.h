// Generated from msg/versioned/RegisterExtComponentRequest.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct register_ext_component_request_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	uint64_t request_id; ///< ID, set this to a random value
	uint16_t px4_ros2_api_version; ///< Set to LATEST_PX4_ROS2_API_VERSION
	char name[25]; ///< either the requested mode name, or component name
	bool register_arming_check;
	bool register_mode; ///< registering a mode also requires arming_check to be set
	bool register_mode_executor; ///< registering an executor also requires a mode to be registered (which is the owned mode by the executor)
	bool enable_replace_internal_mode; ///< set to true if an internal mode should be replaced
	uint8_t replace_internal_mode; ///< vehicle_status::NAVIGATION_STATE_*
	bool activate_mode_immediately; ///< switch to the registered mode (can only be set in combination with an executor)
	bool not_user_selectable; ///< mode cannot be selected by the user
	bool request_offboard_setpoints; ///< set to true if the registered mode wants to receive offboard trajectory setpoints via MAVLink
	bool enable_fallback_mode; ///< set to true to switch to fallback_mode if the mode, while active, becomes unresponsive, stops sending setpoints within its setpoint timeout, or unregisters while armed (instead of the failsafe action). Cannot be combined with enable_replace_internal_mode, which falls back to the replaced mode
	uint8_t fallback_mode; ///< vehicle_status::NAVIGATION_STATE_*
	uint8_t _padding0[3];
#ifdef __cplusplus

	static constexpr uint32_t MESSAGE_VERSION = 3;
	static constexpr uint16_t LATEST_PX4_ROS2_API_VERSION = 2; ///< API version compatibility. Increase this on a breaking semantic change. Changes to any message field are detected separately and do not require an API version change.
	static constexpr uint8_t ORB_QUEUE_LENGTH = 2;
#endif
};

PX4_MESSAGES_END

#ifndef __cplusplus
#define REGISTER_EXT_COMPONENT_REQUEST_MESSAGE_VERSION 3
#define REGISTER_EXT_COMPONENT_REQUEST_LATEST_PX4_ROS2_API_VERSION 2
#define REGISTER_EXT_COMPONENT_REQUEST_ORB_QUEUE_LENGTH 2
#endif

#define PX4_FIELDS_register_ext_component_request "register_ext_component_request:uint64_t timestamp;uint64_t request_id;uint16_t px4_ros2_api_version;char[25] name;bool register_arming_check;bool register_mode;bool register_mode_executor;bool enable_replace_internal_mode;uint8_t replace_internal_mode;bool activate_mode_immediately;bool not_user_selectable;bool request_offboard_setpoints;bool enable_fallback_mode;uint8_t fallback_mode;uint8_t[3] _padding0;"

PX4_TOPIC(register_ext_component_request, register_ext_component_request_s, 56, 1857151374u, PX4_FIELDS_register_ext_component_request)
