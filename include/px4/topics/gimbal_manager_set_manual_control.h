// Generated from msg/GimbalManagerSetManualControl.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct gimbal_manager_set_manual_control_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	uint32_t flags;
	float pitch; ///< unitless -1..1, can be NAN
	float yaw; ///< unitless -1..1, can be NAN
	float pitch_rate; ///< unitless -1..1, can be NAN
	float yaw_rate; ///< unitless -1..1, can be NAN
	uint8_t origin_sysid;
	uint8_t origin_compid;
	uint8_t target_system;
	uint8_t target_component;
	uint8_t gimbal_device_id;
	uint8_t _padding0[7];
#ifdef __cplusplus

	static constexpr uint32_t GIMBAL_MANAGER_FLAGS_RETRACT = 1;
	static constexpr uint32_t GIMBAL_MANAGER_FLAGS_NEUTRAL = 2;
	static constexpr uint32_t GIMBAL_MANAGER_FLAGS_ROLL_LOCK = 4;
	static constexpr uint32_t GIMBAL_MANAGER_FLAGS_PITCH_LOCK = 8;
	static constexpr uint32_t GIMBAL_MANAGER_FLAGS_YAW_LOCK = 16;
#endif
};

PX4_MESSAGES_END

#ifndef __cplusplus
#define GIMBAL_MANAGER_SET_MANUAL_CONTROL_GIMBAL_MANAGER_FLAGS_RETRACT 1
#define GIMBAL_MANAGER_SET_MANUAL_CONTROL_GIMBAL_MANAGER_FLAGS_NEUTRAL 2
#define GIMBAL_MANAGER_SET_MANUAL_CONTROL_GIMBAL_MANAGER_FLAGS_ROLL_LOCK 4
#define GIMBAL_MANAGER_SET_MANUAL_CONTROL_GIMBAL_MANAGER_FLAGS_PITCH_LOCK 8
#define GIMBAL_MANAGER_SET_MANUAL_CONTROL_GIMBAL_MANAGER_FLAGS_YAW_LOCK 16
#endif

#define PX4_FIELDS_gimbal_manager_set_manual_control "gimbal_manager_set_manual_control:uint64_t timestamp;uint32_t flags;float pitch;float yaw;float pitch_rate;float yaw_rate;uint8_t origin_sysid;uint8_t origin_compid;uint8_t target_system;uint8_t target_component;uint8_t gimbal_device_id;uint8_t[7] _padding0;"

PX4_TOPIC(gimbal_manager_set_manual_control, gimbal_manager_set_manual_control_s, 40, 92255042u, PX4_FIELDS_gimbal_manager_set_manual_control)
