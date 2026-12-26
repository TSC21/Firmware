// Generated from msg/FiducialMarkerPosReport.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct fiducial_marker_pos_report_s {
	uint64_t timestamp; ///< [us] Time since system start
	uint64_t timestamp_sample; ///< [us] Timestamp of the raw observation
	float rel_pos[3]; ///< [m] Target position relative to vehicle, expressed in the frame defined by q
	float cov_rel_pos[3]; ///< [m^2] Target position variance, expressed in the frame defined by q
	float q[4]; ///< [-] Quaternion rotation from the rel_pos frame to the NED earth frame
};

PX4_MESSAGES_END

#define PX4_FIELDS_fiducial_marker_pos_report "fiducial_marker_pos_report:uint64_t timestamp;uint64_t timestamp_sample;float[3] rel_pos;float[3] cov_rel_pos;float[4] q;"

PX4_TOPIC(fiducial_marker_pos_report, fiducial_marker_pos_report_s, 56, 2588506187u, PX4_FIELDS_fiducial_marker_pos_report)
