// Generated from msg/AirspeedValidatorStatus.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct airspeed_validator_status_s {
	uint64_t timestamp; ///< [us] Time since system start
	uint64_t timestamp_sample; ///< [us] Timestamp of the raw data
	float windspeed_north; ///< [m/s] Wind component in north / X direction
	float windspeed_east; ///< [m/s] Wind component in east / Y direction
	float variance_north; ///< [(m/s)^2] [@invalid 0 if not estimated] Wind estimate error variance in north / X direction
	float variance_east; ///< [(m/s)^2] [@invalid 0 if not estimated] Wind estimate error variance in east / Y direction
	float tas_innov; ///< [m/s] True airspeed innovation
	float tas_innov_var; ///< [m/s] True airspeed innovation variance
	float tas_scale_raw; ///< Estimated true airspeed scale factor (not validated)
	float tas_scale_raw_var; ///< True airspeed scale factor variance
	float tas_scale_validated; ///< Estimated true airspeed scale factor after validation
	float beta_innov; ///< [rad] Sideslip measurement innovation
	float beta_innov_var; ///< [rad^2] Sideslip measurement innovation variance
	uint8_t source; ///< source of wind estimate
	uint8_t failed_checks; ///< [@enum AIRSPEED_CHECK] Bitmask of failed airspeed checks, bits as in ASPD_DO_CHECKS. 0 if the airspeed is valid or source is SOURCE_AS_BETA_ONLY
	uint8_t _padding0[2];
#ifdef __cplusplus

	static constexpr uint8_t SOURCE_AS_BETA_ONLY = 0; ///< Wind estimate only based on synthetic sideslip fusion
	static constexpr uint8_t SOURCE_AS_SENSOR_1 = 1; ///< Combined synthetic sideslip and airspeed fusion (data from first airspeed sensor)
	static constexpr uint8_t SOURCE_AS_SENSOR_2 = 2; ///< Combined synthetic sideslip and airspeed fusion (data from second airspeed sensor)
	static constexpr uint8_t SOURCE_AS_SENSOR_3 = 3; ///< Combined synthetic sideslip and airspeed fusion (data from third airspeed sensor)
	static constexpr uint8_t AIRSPEED_CHECK_DATA_MISSING = 1; ///< Sensor data missing
	static constexpr uint8_t AIRSPEED_CHECK_DATA_STUCK = 2; ///< Data stuck
	static constexpr uint8_t AIRSPEED_CHECK_INNOVATION = 4; ///< Innovation check
	static constexpr uint8_t AIRSPEED_CHECK_LOAD_FACTOR = 8; ///< Load factor check
	static constexpr uint8_t AIRSPEED_CHECK_FIRST_PRINCIPLE = 16; ///< First principle check
#endif
};

PX4_MESSAGES_END

#ifndef __cplusplus
#define AIRSPEED_VALIDATOR_STATUS_SOURCE_AS_BETA_ONLY 0
#define AIRSPEED_VALIDATOR_STATUS_SOURCE_AS_SENSOR_1 1
#define AIRSPEED_VALIDATOR_STATUS_SOURCE_AS_SENSOR_2 2
#define AIRSPEED_VALIDATOR_STATUS_SOURCE_AS_SENSOR_3 3
#define AIRSPEED_VALIDATOR_STATUS_AIRSPEED_CHECK_DATA_MISSING 1
#define AIRSPEED_VALIDATOR_STATUS_AIRSPEED_CHECK_DATA_STUCK 2
#define AIRSPEED_VALIDATOR_STATUS_AIRSPEED_CHECK_INNOVATION 4
#define AIRSPEED_VALIDATOR_STATUS_AIRSPEED_CHECK_LOAD_FACTOR 8
#define AIRSPEED_VALIDATOR_STATUS_AIRSPEED_CHECK_FIRST_PRINCIPLE 16
#endif

#define PX4_FIELDS_airspeed_validator_status "airspeed_validator_status:uint64_t timestamp;uint64_t timestamp_sample;float windspeed_north;float windspeed_east;float variance_north;float variance_east;float tas_innov;float tas_innov_var;float tas_scale_raw;float tas_scale_raw_var;float tas_scale_validated;float beta_innov;float beta_innov_var;uint8_t source;uint8_t failed_checks;uint8_t[2] _padding0;"

PX4_TOPIC(airspeed_validator_status, airspeed_validator_status_s, 64, 114580991u, PX4_FIELDS_airspeed_validator_status)
