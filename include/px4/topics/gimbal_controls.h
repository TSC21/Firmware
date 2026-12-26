// Generated from msg/GimbalControls.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct gimbal_controls_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	uint64_t timestamp_sample; ///< the timestamp the data this control response is based on was sampled
	float control[3]; ///< Normalized output. 1 means maximum positive position. -1 maximum negative position. 0 means no deflection. NaN maps to disarmed.
	uint8_t _padding0[4];
#ifdef __cplusplus

	static constexpr uint8_t INDEX_ROLL = 0;
	static constexpr uint8_t INDEX_PITCH = 1;
	static constexpr uint8_t INDEX_YAW = 2;
#endif
};

PX4_MESSAGES_END

#ifndef __cplusplus
#define GIMBAL_CONTROLS_INDEX_ROLL 0
#define GIMBAL_CONTROLS_INDEX_PITCH 1
#define GIMBAL_CONTROLS_INDEX_YAW 2
#endif

#define PX4_FIELDS_gimbal_controls "gimbal_controls:uint64_t timestamp;uint64_t timestamp_sample;float[3] control;uint8_t[4] _padding0;"

PX4_TOPIC(gimbal_controls, gimbal_controls_s, 32, 2870290199u, PX4_FIELDS_gimbal_controls)
