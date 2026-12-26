// Generated from msg/versioned/Wind.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct wind_s {
	uint64_t timestamp; ///< [us] Time since system start
	uint64_t timestamp_sample; ///< [us] Timestamp of the raw data
	float windspeed_north; ///< [m/s] Wind component in north / X direction
	float windspeed_east; ///< [m/s] Wind component in east / Y direction
	float variance_north; ///< [(m/s)^2] [@invalid 0 if not estimated] Wind estimate error variance in north / X direction
	float variance_east; ///< [(m/s)^2] [@invalid 0 if not estimated] Wind estimate error variance in east / Y direction
	float tas_innov; ///< [m/s] True airspeed innovation
	float tas_innov_var; ///< [(m/s)^2] True airspeed innovation variance
	float beta_innov; ///< [rad] Sideslip measurement innovation
	float beta_innov_var; ///< [rad^2] Sideslip measurement innovation variance
#ifdef __cplusplus

	static constexpr uint32_t MESSAGE_VERSION = 0;
#endif
};

PX4_MESSAGES_END

#ifndef __cplusplus
#define WIND_MESSAGE_VERSION 0
#endif

#define PX4_FIELDS_wind "wind:uint64_t timestamp;uint64_t timestamp_sample;float windspeed_north;float windspeed_east;float variance_north;float variance_east;float tas_innov;float tas_innov_var;float beta_innov;float beta_innov_var;"

PX4_TOPIC(wind, wind_s, 48, 391583050u, PX4_FIELDS_wind)
PX4_TOPIC(estimator_wind, wind_s, 48, 391583050u, PX4_FIELDS_wind)
