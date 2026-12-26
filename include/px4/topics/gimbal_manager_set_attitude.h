// Generated from msg/GimbalManagerSetAttitude.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct gimbal_manager_set_attitude_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	uint32_t flags;
	float q[4];
	float angular_velocity_x;
	float angular_velocity_y;
	float angular_velocity_z;
	uint8_t origin_sysid;
	uint8_t origin_compid;
	uint8_t target_system;
	uint8_t target_component;
	uint8_t gimbal_device_id;
	uint8_t _padding0[3];
#ifdef __cplusplus

	static constexpr uint32_t GIMBAL_MANAGER_FLAGS_RETRACT = 1;
	static constexpr uint32_t GIMBAL_MANAGER_FLAGS_NEUTRAL = 2;
	static constexpr uint32_t GIMBAL_MANAGER_FLAGS_ROLL_LOCK = 4;
	static constexpr uint32_t GIMBAL_MANAGER_FLAGS_PITCH_LOCK = 8;
	static constexpr uint32_t GIMBAL_MANAGER_FLAGS_YAW_LOCK = 16;
	static constexpr uint8_t ORB_QUEUE_LENGTH = 2;
#endif
};

PX4_MESSAGES_END

#ifndef __cplusplus
#define GIMBAL_MANAGER_SET_ATTITUDE_GIMBAL_MANAGER_FLAGS_RETRACT 1
#define GIMBAL_MANAGER_SET_ATTITUDE_GIMBAL_MANAGER_FLAGS_NEUTRAL 2
#define GIMBAL_MANAGER_SET_ATTITUDE_GIMBAL_MANAGER_FLAGS_ROLL_LOCK 4
#define GIMBAL_MANAGER_SET_ATTITUDE_GIMBAL_MANAGER_FLAGS_PITCH_LOCK 8
#define GIMBAL_MANAGER_SET_ATTITUDE_GIMBAL_MANAGER_FLAGS_YAW_LOCK 16
#define GIMBAL_MANAGER_SET_ATTITUDE_ORB_QUEUE_LENGTH 2
#endif

#define PX4_FIELDS_gimbal_manager_set_attitude "gimbal_manager_set_attitude:uint64_t timestamp;uint32_t flags;float[4] q;float angular_velocity_x;float angular_velocity_y;float angular_velocity_z;uint8_t origin_sysid;uint8_t origin_compid;uint8_t target_system;uint8_t target_component;uint8_t gimbal_device_id;uint8_t[3] _padding0;"

PX4_TOPIC(gimbal_manager_set_attitude, gimbal_manager_set_attitude_s, 48, 2783119319u, PX4_FIELDS_gimbal_manager_set_attitude)
