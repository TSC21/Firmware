// Generated from msg/DifferentialPressure.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct differential_pressure_s {
	uint64_t timestamp; ///< [us] Time of publication (since system start)
	uint64_t timestamp_sample; ///< [us] Time of raw data capture
	uint32_t device_id; ///< [-] Unique device ID for the sensor that does not change between power cycles
	float differential_pressure_pa; ///< [Pa] Differential pressure reading (may be negative)
	float temperature; ///< [degC] [@invalid NaN if unknown] Temperature
	float pitot_temperature; ///< [degC] [@invalid NaN if unknown] Pitot temperature (if available)
	uint32_t error_count; ///< [-] Number of errors detected by driver
	uint8_t _padding0[4];
};

PX4_MESSAGES_END

#define PX4_FIELDS_differential_pressure "differential_pressure:uint64_t timestamp;uint64_t timestamp_sample;uint32_t device_id;float differential_pressure_pa;float temperature;float pitot_temperature;uint32_t error_count;uint8_t[4] _padding0;"

PX4_TOPIC(differential_pressure, differential_pressure_s, 40, 1494628941u, PX4_FIELDS_differential_pressure)
