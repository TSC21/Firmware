// Generated from msg/HoverThrustEstimate.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct hover_thrust_estimate_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	uint64_t timestamp_sample; ///< time of corresponding sensor data last used for this estimate
	float hover_thrust; ///< estimated hover thrust [0.1, 0.9]
	float hover_thrust_var; ///< estimated hover thrust variance
	float accel_innov; ///< innovation of the last acceleration fusion
	float accel_innov_var; ///< innovation variance of the last acceleration fusion
	float accel_innov_test_ratio; ///< normalized innovation squared test ratio
	float accel_noise_var; ///< vertical acceleration noise variance estimated form innovation residual
	bool valid;
	uint8_t _padding0[7];
};

PX4_MESSAGES_END

#define PX4_FIELDS_hover_thrust_estimate "hover_thrust_estimate:uint64_t timestamp;uint64_t timestamp_sample;float hover_thrust;float hover_thrust_var;float accel_innov;float accel_innov_var;float accel_innov_test_ratio;float accel_noise_var;bool valid;uint8_t[7] _padding0;"

PX4_TOPIC(hover_thrust_estimate, hover_thrust_estimate_s, 48, 1927353777u, PX4_FIELDS_hover_thrust_estimate)
