// Generated from msg/VehicleOpticalFlowVel.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct vehicle_optical_flow_vel_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	uint64_t timestamp_sample; ///< the timestamp of the raw data (microseconds)
	float vel_body[2]; ///< velocity obtained from gyro-compensated and distance-scaled optical flow raw measurements in body frame(m/s)
	float vel_ne[2]; ///< same as vel_body but in local frame (m/s)
	float vel_body_filtered[2]; ///< filtered velocity obtained from gyro-compensated and distance-scaled optical flow raw measurements in body frame(m/s)
	float vel_ne_filtered[2]; ///< filtered same as vel_body_filtered but in local frame (m/s)
	float flow_rate_uncompensated[2]; ///< integrated optical flow measurement (rad/s)
	float flow_rate_compensated[2]; ///< integrated optical flow measurement compensated for angular motion (rad/s)
	float gyro_rate[3]; ///< gyro measurement synchronized with flow measurements (rad/s)
	float gyro_bias[3];
	float ref_gyro[3];
	uint8_t _padding0[4];
};

PX4_MESSAGES_END

#define PX4_FIELDS_vehicle_optical_flow_vel "vehicle_optical_flow_vel:uint64_t timestamp;uint64_t timestamp_sample;float[2] vel_body;float[2] vel_ne;float[2] vel_body_filtered;float[2] vel_ne_filtered;float[2] flow_rate_uncompensated;float[2] flow_rate_compensated;float[3] gyro_rate;float[3] gyro_bias;float[3] ref_gyro;uint8_t[4] _padding0;"

PX4_TOPIC(estimator_optical_flow_vel, vehicle_optical_flow_vel_s, 104, 1794347135u, PX4_FIELDS_vehicle_optical_flow_vel)
PX4_TOPIC(vehicle_optical_flow_vel, vehicle_optical_flow_vel_s, 104, 1794347135u, PX4_FIELDS_vehicle_optical_flow_vel)
