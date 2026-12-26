// Generated from msg/GimbalDeviceInformation.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct gimbal_device_information_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	uint64_t uid;
	uint32_t firmware_version;
	uint32_t hardware_version;
	float roll_min; ///< [rad]
	float roll_max; ///< [rad]
	float pitch_min; ///< [rad]
	float pitch_max; ///< [rad]
	float yaw_min; ///< [rad]
	float yaw_max; ///< [rad]
	uint16_t cap_flags;
	uint16_t custom_cap_flags;
	uint8_t vendor_name[32];
	uint8_t model_name[32];
	uint8_t custom_name[32];
	uint8_t gimbal_device_id;
	uint8_t _padding0[3];
#ifdef __cplusplus

	static constexpr uint32_t GIMBAL_DEVICE_CAP_FLAGS_HAS_RETRACT = 1;
	static constexpr uint32_t GIMBAL_DEVICE_CAP_FLAGS_HAS_NEUTRAL = 2;
	static constexpr uint32_t GIMBAL_DEVICE_CAP_FLAGS_HAS_ROLL_AXIS = 4;
	static constexpr uint32_t GIMBAL_DEVICE_CAP_FLAGS_HAS_ROLL_FOLLOW = 8;
	static constexpr uint32_t GIMBAL_DEVICE_CAP_FLAGS_HAS_ROLL_LOCK = 16;
	static constexpr uint32_t GIMBAL_DEVICE_CAP_FLAGS_HAS_PITCH_AXIS = 32;
	static constexpr uint32_t GIMBAL_DEVICE_CAP_FLAGS_HAS_PITCH_FOLLOW = 64;
	static constexpr uint32_t GIMBAL_DEVICE_CAP_FLAGS_HAS_PITCH_LOCK = 128;
	static constexpr uint32_t GIMBAL_DEVICE_CAP_FLAGS_HAS_YAW_AXIS = 256;
	static constexpr uint32_t GIMBAL_DEVICE_CAP_FLAGS_HAS_YAW_FOLLOW = 512;
	static constexpr uint32_t GIMBAL_DEVICE_CAP_FLAGS_HAS_YAW_LOCK = 1024;
	static constexpr uint32_t GIMBAL_DEVICE_CAP_FLAGS_SUPPORTS_INFINITE_YAW = 2048;
#endif
};

PX4_MESSAGES_END

#ifndef __cplusplus
#define GIMBAL_DEVICE_INFORMATION_GIMBAL_DEVICE_CAP_FLAGS_HAS_RETRACT 1
#define GIMBAL_DEVICE_INFORMATION_GIMBAL_DEVICE_CAP_FLAGS_HAS_NEUTRAL 2
#define GIMBAL_DEVICE_INFORMATION_GIMBAL_DEVICE_CAP_FLAGS_HAS_ROLL_AXIS 4
#define GIMBAL_DEVICE_INFORMATION_GIMBAL_DEVICE_CAP_FLAGS_HAS_ROLL_FOLLOW 8
#define GIMBAL_DEVICE_INFORMATION_GIMBAL_DEVICE_CAP_FLAGS_HAS_ROLL_LOCK 16
#define GIMBAL_DEVICE_INFORMATION_GIMBAL_DEVICE_CAP_FLAGS_HAS_PITCH_AXIS 32
#define GIMBAL_DEVICE_INFORMATION_GIMBAL_DEVICE_CAP_FLAGS_HAS_PITCH_FOLLOW 64
#define GIMBAL_DEVICE_INFORMATION_GIMBAL_DEVICE_CAP_FLAGS_HAS_PITCH_LOCK 128
#define GIMBAL_DEVICE_INFORMATION_GIMBAL_DEVICE_CAP_FLAGS_HAS_YAW_AXIS 256
#define GIMBAL_DEVICE_INFORMATION_GIMBAL_DEVICE_CAP_FLAGS_HAS_YAW_FOLLOW 512
#define GIMBAL_DEVICE_INFORMATION_GIMBAL_DEVICE_CAP_FLAGS_HAS_YAW_LOCK 1024
#define GIMBAL_DEVICE_INFORMATION_GIMBAL_DEVICE_CAP_FLAGS_SUPPORTS_INFINITE_YAW 2048
#endif

#define PX4_FIELDS_gimbal_device_information "gimbal_device_information:uint64_t timestamp;uint64_t uid;uint32_t firmware_version;uint32_t hardware_version;float roll_min;float roll_max;float pitch_min;float pitch_max;float yaw_min;float yaw_max;uint16_t cap_flags;uint16_t custom_cap_flags;uint8_t[32] vendor_name;uint8_t[32] model_name;uint8_t[32] custom_name;uint8_t gimbal_device_id;uint8_t[3] _padding0;"

PX4_TOPIC(gimbal_device_information, gimbal_device_information_s, 152, 3003318170u, PX4_FIELDS_gimbal_device_information)
