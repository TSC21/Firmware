// Generated from msg/versioned/AirspeedValidated.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct airspeed_validated_s {
	uint64_t timestamp; ///< [us] Time since system start
	float indicated_airspeed_m_s; ///< [m/s] [@invalid NaN] Indicated airspeed (IAS)
	float calibrated_airspeed_m_s; ///< [m/s] [@invalid NaN] Calibrated airspeed (CAS)
	float true_airspeed_m_s; ///< [m/s] [@invalid NaN] True airspeed (TAS)
	float calibrated_ground_minus_wind_m_s; ///< [m/s] [@invalid NaN] CAS calculated from groundspeed - windspeed, where windspeed is estimated based on a zero-sideslip assumption
	float calibrated_airspeed_synth_m_s; ///< [m/s] [@invalid NaN] Synthetic airspeed
	int8_t airspeed_source; ///< [@enum SOURCE] Source of currently published airspeed values
	uint8_t _padding0[3];
#ifdef __cplusplus

	static constexpr uint32_t MESSAGE_VERSION = 2;
	static constexpr int8_t SOURCE_DISABLED = -1; ///< Disabled
	static constexpr int8_t SOURCE_GROUND_MINUS_WIND = 0; ///< Ground speed minus wind
	static constexpr int8_t SOURCE_SENSOR_1 = 1; ///< Sensor 1
	static constexpr int8_t SOURCE_SENSOR_2 = 2; ///< Sensor 2
	static constexpr int8_t SOURCE_SENSOR_3 = 3; ///< Sensor 3
	static constexpr int8_t SOURCE_SYNTHETIC = 4; ///< Synthetic airspeed
#endif
};

PX4_MESSAGES_END

#ifndef __cplusplus
#define AIRSPEED_VALIDATED_MESSAGE_VERSION 2
#define AIRSPEED_VALIDATED_SOURCE_DISABLED -1
#define AIRSPEED_VALIDATED_SOURCE_GROUND_MINUS_WIND 0
#define AIRSPEED_VALIDATED_SOURCE_SENSOR_1 1
#define AIRSPEED_VALIDATED_SOURCE_SENSOR_2 2
#define AIRSPEED_VALIDATED_SOURCE_SENSOR_3 3
#define AIRSPEED_VALIDATED_SOURCE_SYNTHETIC 4
#endif

#define PX4_FIELDS_airspeed_validated "airspeed_validated:uint64_t timestamp;float indicated_airspeed_m_s;float calibrated_airspeed_m_s;float true_airspeed_m_s;float calibrated_ground_minus_wind_m_s;float calibrated_airspeed_synth_m_s;int8_t airspeed_source;uint8_t[3] _padding0;"

PX4_TOPIC(airspeed_validated, airspeed_validated_s, 32, 3787345299u, PX4_FIELDS_airspeed_validated)
