// Generated from msg/GimbalDeviceAttitudeStatus.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct gimbal_device_attitude_status_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	float q[4];
	float angular_velocity_x;
	float angular_velocity_y;
	float angular_velocity_z;
	uint32_t failure_flags;
	float delta_yaw;
	float delta_yaw_velocity;
	uint16_t device_flags;
	uint8_t target_system;
	uint8_t target_component;
	uint8_t gimbal_device_id;
	bool received_from_mavlink;
	uint8_t _padding0[2];
#ifdef __cplusplus

	static constexpr uint16_t DEVICE_FLAGS_RETRACT = 1;
	static constexpr uint16_t DEVICE_FLAGS_NEUTRAL = 2;
	static constexpr uint16_t DEVICE_FLAGS_ROLL_LOCK = 4;
	static constexpr uint16_t DEVICE_FLAGS_PITCH_LOCK = 8;
	static constexpr uint16_t DEVICE_FLAGS_YAW_LOCK = 16;
	static constexpr uint16_t DEVICE_FLAGS_YAW_IN_VEHICLE_FRAME = 32;
	static constexpr uint16_t DEVICE_FLAGS_YAW_IN_EARTH_FRAME = 64;
#endif
};

PX4_MESSAGES_END

#ifndef __cplusplus
#define GIMBAL_DEVICE_ATTITUDE_STATUS_DEVICE_FLAGS_RETRACT 1
#define GIMBAL_DEVICE_ATTITUDE_STATUS_DEVICE_FLAGS_NEUTRAL 2
#define GIMBAL_DEVICE_ATTITUDE_STATUS_DEVICE_FLAGS_ROLL_LOCK 4
#define GIMBAL_DEVICE_ATTITUDE_STATUS_DEVICE_FLAGS_PITCH_LOCK 8
#define GIMBAL_DEVICE_ATTITUDE_STATUS_DEVICE_FLAGS_YAW_LOCK 16
#define GIMBAL_DEVICE_ATTITUDE_STATUS_DEVICE_FLAGS_YAW_IN_VEHICLE_FRAME 32
#define GIMBAL_DEVICE_ATTITUDE_STATUS_DEVICE_FLAGS_YAW_IN_EARTH_FRAME 64
#endif

#define PX4_FIELDS_gimbal_device_attitude_status "gimbal_device_attitude_status:uint64_t timestamp;float[4] q;float angular_velocity_x;float angular_velocity_y;float angular_velocity_z;uint32_t failure_flags;float delta_yaw;float delta_yaw_velocity;uint16_t device_flags;uint8_t target_system;uint8_t target_component;uint8_t gimbal_device_id;bool received_from_mavlink;uint8_t[2] _padding0;"

PX4_TOPIC(gimbal_device_attitude_status, gimbal_device_attitude_status_s, 56, 3760265940u, PX4_FIELDS_gimbal_device_attitude_status)
