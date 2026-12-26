// Generated from msg/FiducialMarkerYawReport.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct fiducial_marker_yaw_report_s {
	uint64_t timestamp; ///< [us] Time since system start
	uint64_t timestamp_sample; ///< [us] Timestamp of the raw observation
	float yaw_ned; ///< [rad] [@frame NED] Orientation of the target relative to the NED frame [-Pi ; Pi]
	float yaw_var_ned; ///< [rad^2] Orientation uncertainty
};

PX4_MESSAGES_END

#define PX4_FIELDS_fiducial_marker_yaw_report "fiducial_marker_yaw_report:uint64_t timestamp;uint64_t timestamp_sample;float yaw_ned;float yaw_var_ned;"

PX4_TOPIC(fiducial_marker_yaw_report, fiducial_marker_yaw_report_s, 24, 1229985468u, PX4_FIELDS_fiducial_marker_yaw_report)
