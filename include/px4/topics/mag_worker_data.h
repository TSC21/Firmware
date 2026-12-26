// Generated from msg/MagWorkerData.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct mag_worker_data_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	uint64_t timestamp_sample;
	uint64_t calibration_interval_perside_us;
	uint32_t done_count;
	uint32_t calibration_points_perside;
	uint32_t calibration_counter_total[4];
	float x[4];
	float y[4];
	float z[4];
	bool side_data_collected[4];
	uint8_t _padding0[4];
#ifdef __cplusplus

	static constexpr uint8_t MAX_MAGS = 4;
#endif
};

PX4_MESSAGES_END

#ifndef __cplusplus
#define MAG_WORKER_DATA_MAX_MAGS 4
#endif

#define PX4_FIELDS_mag_worker_data "mag_worker_data:uint64_t timestamp;uint64_t timestamp_sample;uint64_t calibration_interval_perside_us;uint32_t done_count;uint32_t calibration_points_perside;uint32_t[4] calibration_counter_total;float[4] x;float[4] y;float[4] z;bool[4] side_data_collected;uint8_t[4] _padding0;"

PX4_TOPIC(mag_worker_data, mag_worker_data_s, 104, 4138380928u, PX4_FIELDS_mag_worker_data)
