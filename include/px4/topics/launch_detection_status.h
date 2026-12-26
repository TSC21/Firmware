// Generated from msg/LaunchDetectionStatus.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct launch_detection_status_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	uint8_t launch_detection_state;
	bool selected_control_surface_disarmed; ///< [-] flag indicating whether selected actuators should kept disarmed (have to be configured in control allocation)
	uint8_t _padding0[6];
#ifdef __cplusplus

	static constexpr uint8_t STATE_WAITING_FOR_LAUNCH = 0; ///< waiting for launch
	static constexpr uint8_t STATE_LAUNCH_DETECTED_DISABLED_MOTOR = 1; ///< launch detected, but keep motor(s) disabled (e.g. because it can't spin freely while on catapult)
	static constexpr uint8_t STATE_FLYING = 2; ///< launch detected, use normal takeoff/flying configuration
#endif
};

PX4_MESSAGES_END

#ifndef __cplusplus
#define LAUNCH_DETECTION_STATUS_STATE_WAITING_FOR_LAUNCH 0
#define LAUNCH_DETECTION_STATUS_STATE_LAUNCH_DETECTED_DISABLED_MOTOR 1
#define LAUNCH_DETECTION_STATUS_STATE_FLYING 2
#endif

#define PX4_FIELDS_launch_detection_status "launch_detection_status:uint64_t timestamp;uint8_t launch_detection_state;bool selected_control_surface_disarmed;uint8_t[6] _padding0;"

PX4_TOPIC(launch_detection_status, launch_detection_status_s, 16, 2464420587u, PX4_FIELDS_launch_detection_status)
