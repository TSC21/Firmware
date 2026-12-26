// Generated from msg/GimbalDeviceSetAttitude.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct gimbal_device_set_attitude_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	float q[4];
	float angular_velocity_x;
	float angular_velocity_y;
	float angular_velocity_z;
	uint16_t flags;
	uint8_t target_system;
	uint8_t target_component;
#ifdef __cplusplus

	static constexpr uint32_t GIMBAL_DEVICE_FLAGS_RETRACT = 1;
	static constexpr uint32_t GIMBAL_DEVICE_FLAGS_NEUTRAL = 2;
	static constexpr uint32_t GIMBAL_DEVICE_FLAGS_ROLL_LOCK = 4;
	static constexpr uint32_t GIMBAL_DEVICE_FLAGS_PITCH_LOCK = 8;
	static constexpr uint32_t GIMBAL_DEVICE_FLAGS_YAW_LOCK = 16;
	static constexpr uint32_t GIMBAL_DEVICE_FLAGS_YAW_IN_VEHICLE_FRAME = 32;
	static constexpr uint32_t GIMBAL_DEVICE_FLAGS_YAW_IN_EARTH_FRAME = 64;
#endif
};

PX4_MESSAGES_END

#ifndef __cplusplus
#define GIMBAL_DEVICE_SET_ATTITUDE_GIMBAL_DEVICE_FLAGS_RETRACT 1
#define GIMBAL_DEVICE_SET_ATTITUDE_GIMBAL_DEVICE_FLAGS_NEUTRAL 2
#define GIMBAL_DEVICE_SET_ATTITUDE_GIMBAL_DEVICE_FLAGS_ROLL_LOCK 4
#define GIMBAL_DEVICE_SET_ATTITUDE_GIMBAL_DEVICE_FLAGS_PITCH_LOCK 8
#define GIMBAL_DEVICE_SET_ATTITUDE_GIMBAL_DEVICE_FLAGS_YAW_LOCK 16
#define GIMBAL_DEVICE_SET_ATTITUDE_GIMBAL_DEVICE_FLAGS_YAW_IN_VEHICLE_FRAME 32
#define GIMBAL_DEVICE_SET_ATTITUDE_GIMBAL_DEVICE_FLAGS_YAW_IN_EARTH_FRAME 64
#endif

#define PX4_FIELDS_gimbal_device_set_attitude "gimbal_device_set_attitude:uint64_t timestamp;float[4] q;float angular_velocity_x;float angular_velocity_y;float angular_velocity_z;uint16_t flags;uint8_t target_system;uint8_t target_component;"

PX4_TOPIC(gimbal_device_set_attitude, gimbal_device_set_attitude_s, 40, 1345384934u, PX4_FIELDS_gimbal_device_set_attitude)
