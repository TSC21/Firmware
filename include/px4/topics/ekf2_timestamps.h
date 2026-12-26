// Generated from msg/Ekf2Timestamps.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct ekf2_timestamps_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	int16_t airspeed_timestamp_rel;
	int16_t airspeed_validated_timestamp_rel;
	int16_t distance_sensor_timestamp_rel;
	int16_t optical_flow_timestamp_rel;
	int16_t vehicle_air_data_timestamp_rel;
	int16_t vehicle_magnetometer_timestamp_rel;
	int16_t visual_odometry_timestamp_rel;
	uint8_t _padding0[2];
#ifdef __cplusplus

	static constexpr int16_t RELATIVE_TIMESTAMP_INVALID = 32767; ///< (0x7fff) If one of the relative timestamps
#endif
};

PX4_MESSAGES_END

#ifndef __cplusplus
#define EKF2_TIMESTAMPS_RELATIVE_TIMESTAMP_INVALID 32767
#endif

#define PX4_FIELDS_ekf2_timestamps "ekf2_timestamps:uint64_t timestamp;int16_t airspeed_timestamp_rel;int16_t airspeed_validated_timestamp_rel;int16_t distance_sensor_timestamp_rel;int16_t optical_flow_timestamp_rel;int16_t vehicle_air_data_timestamp_rel;int16_t vehicle_magnetometer_timestamp_rel;int16_t visual_odometry_timestamp_rel;uint8_t[2] _padding0;"

PX4_TOPIC(ekf2_timestamps, ekf2_timestamps_s, 24, 3825526785u, PX4_FIELDS_ekf2_timestamps)
