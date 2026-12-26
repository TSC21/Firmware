// Generated from msg/FailureDetectorStatus.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct failure_detector_status_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	float imbalanced_prop_metric; ///< Metric of the imbalanced propeller check (low-passed)
	uint16_t motor_failure_mask; ///< Bit-mask with motor indices, indicating critical motor failures
	uint16_t motor_stop_mask; ///< Bitmaks of motors stopped by failure injection
	bool fd_tilt;
	bool fd_alt;
	bool fd_rate;
	bool fd_ext;
	bool fd_arm_escs;
	bool fd_battery;
	bool fd_imbalanced_prop;
	bool fd_motor;
};

PX4_MESSAGES_END

#define PX4_FIELDS_failure_detector_status "failure_detector_status:uint64_t timestamp;float imbalanced_prop_metric;uint16_t motor_failure_mask;uint16_t motor_stop_mask;bool fd_tilt;bool fd_alt;bool fd_rate;bool fd_ext;bool fd_arm_escs;bool fd_battery;bool fd_imbalanced_prop;bool fd_motor;"

PX4_TOPIC(failure_detector_status, failure_detector_status_s, 24, 2308330991u, PX4_FIELDS_failure_detector_status)
