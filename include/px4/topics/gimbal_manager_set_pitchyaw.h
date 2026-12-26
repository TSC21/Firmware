// Generated from msg/GimbalManagerSetPitchyaw.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct gimbal_manager_set_pitchyaw_s {
	uint64_t timestamp; ///< [us] Time since system start
	uint32_t flags; ///< [@enum GIMBAL_MANAGER_FLAGS] GIMBAL_MANAGER_FLAGS bitmask
	float pitch; ///< [rad] [@invalid NaN to ignore] pitch angle
	float yaw; ///< [rad] [@invalid NaN to ignore] yaw angle
	float pitch_rate; ///< [rad/s] [@invalid NaN to ignore] Pitch angular rate
	float yaw_rate; ///< [rad/s] [@invalid NaN to ignore] Yaw angular rate
	uint8_t target_system; ///< [-] System id of the external gimbal manager
	uint8_t target_component; ///< [-] Component id of the external gimbal manager
	uint8_t gimbal_device_id; ///< [-] Gimbal device to address (0 for all)
	uint8_t _padding0[1];
#ifdef __cplusplus

	static constexpr uint32_t GIMBAL_MANAGER_FLAGS_PITCH_LOCK = 8;
	static constexpr uint32_t GIMBAL_MANAGER_FLAGS_YAW_LOCK = 16;
	static constexpr uint32_t GIMBAL_MANAGER_FLAGS_YAW_IN_EARTH_FRAME = 64;
#endif
};

PX4_MESSAGES_END

#ifndef __cplusplus
#define GIMBAL_MANAGER_SET_PITCHYAW_GIMBAL_MANAGER_FLAGS_PITCH_LOCK 8
#define GIMBAL_MANAGER_SET_PITCHYAW_GIMBAL_MANAGER_FLAGS_YAW_LOCK 16
#define GIMBAL_MANAGER_SET_PITCHYAW_GIMBAL_MANAGER_FLAGS_YAW_IN_EARTH_FRAME 64
#endif

#define PX4_FIELDS_gimbal_manager_set_pitchyaw "gimbal_manager_set_pitchyaw:uint64_t timestamp;uint32_t flags;float pitch;float yaw;float pitch_rate;float yaw_rate;uint8_t target_system;uint8_t target_component;uint8_t gimbal_device_id;uint8_t[1] _padding0;"

PX4_TOPIC(gimbal_manager_set_pitchyaw, gimbal_manager_set_pitchyaw_s, 32, 2010913038u, PX4_FIELDS_gimbal_manager_set_pitchyaw)
