// Generated from msg/HealthReport.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct health_report_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	uint64_t can_arm_mode_flags; ///< bitfield for each flight mode (NAVIGATION_STATE_*) if arming is possible
	uint64_t can_run_mode_flags; ///< bitfield for each flight mode if it can run
	uint64_t health_is_present_flags; ///< flags for each health_component_t
	uint64_t health_warning_flags;
	uint64_t health_error_flags;
	uint64_t arming_check_warning_flags;
	uint64_t arming_check_error_flags;
};

PX4_MESSAGES_END

#define PX4_FIELDS_health_report "health_report:uint64_t timestamp;uint64_t can_arm_mode_flags;uint64_t can_run_mode_flags;uint64_t health_is_present_flags;uint64_t health_warning_flags;uint64_t health_error_flags;uint64_t arming_check_warning_flags;uint64_t arming_check_error_flags;"

PX4_TOPIC(health_report, health_report_s, 64, 685545329u, PX4_FIELDS_health_report)
