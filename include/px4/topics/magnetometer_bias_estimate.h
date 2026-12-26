// Generated from msg/MagnetometerBiasEstimate.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct magnetometer_bias_estimate_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	float bias_x[4]; ///< estimated X-bias of all the sensors
	float bias_y[4]; ///< estimated Y-bias of all the sensors
	float bias_z[4]; ///< estimated Z-bias of all the sensors
	bool valid[4]; ///< true if the estimate has converged on the observed axes, unobserved axes are 0
	bool stable[4]; ///< true after 4 consecutive passed windows with rotation
};

PX4_MESSAGES_END

#define PX4_FIELDS_magnetometer_bias_estimate "magnetometer_bias_estimate:uint64_t timestamp;float[4] bias_x;float[4] bias_y;float[4] bias_z;bool[4] valid;bool[4] stable;"

PX4_TOPIC(magnetometer_bias_estimate, magnetometer_bias_estimate_s, 64, 2906350682u, PX4_FIELDS_magnetometer_bias_estimate)
