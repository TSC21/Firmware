// Generated from msg/SensorGnssRf.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct sensor_gnss_rf_s {
	uint64_t timestamp; ///< [us] Time since system start
	uint64_t timestamp_sample; ///< [us] Timestamp of the raw data
	uint32_t device_id; ///< Unique device ID for the sensor that does not change between power cycles
	uint32_t post_status; ///< [-] Power-on self-test (POST) status word (vendor-specific bitmask)
	uint32_t center_frequency; ///< [Hz] Nominal center frequency of the RF block. 0 = unknown.
	uint16_t noise_per_ms; ///< [-] Noise level as measured by the GNSS receiver core
	uint16_t automatic_gain_control; ///< [-] [@range 0, 8191] Automatic Gain Control (AGC) monitor value (8191 = 100% of max gain)
	uint8_t block_id; ///< [-] Only used for multi-topic publishing
	uint8_t antenna_status; ///< [@enum ANTENNA_STATUS] Status of the antenna supervisor state machine
	uint8_t antenna_power; ///< [@enum ANTENNA_POWER] Antenna power state
	uint8_t jamming_indicator; ///< [-] [@range 0, 255] Continuous wave (CW) jamming indicator (0 = no CW jamming, 255 = strong CW jamming)
	uint8_t jamming_state; ///< [@enum JAMMING_STATE] Jamming state
	int8_t i_offset; ///< [-] [@range -128, 127] Imbalance of the I-part of the complex signal (0 = no imbalance)
	uint8_t i_magnitude; ///< [-] [@range 0, 255] Magnitude of the I-part of the complex signal (0 = no signal, 255 = max magnitude)
	int8_t q_offset; ///< [-] [@range -128, 127] Imbalance of the Q-part of the complex signal (0 = no imbalance)
	uint8_t q_magnitude; ///< [-] [@range 0, 255] Magnitude of the Q-part of the complex signal (0 = no signal, 255 = max magnitude)
	uint8_t _padding0[7];
#ifdef __cplusplus

	static constexpr uint8_t ANTENNA_STATUS_INIT = 0; ///< Initializing
	static constexpr uint8_t ANTENNA_STATUS_UNKNOWN = 1; ///< Status unknown
	static constexpr uint8_t ANTENNA_STATUS_OK = 2; ///< Antenna OK
	static constexpr uint8_t ANTENNA_STATUS_SHORT = 3; ///< Short circuit detected
	static constexpr uint8_t ANTENNA_STATUS_OPEN = 4; ///< Open circuit detected
	static constexpr uint8_t ANTENNA_POWER_OFF = 0; ///< Power off
	static constexpr uint8_t ANTENNA_POWER_ON = 1; ///< Power on
	static constexpr uint8_t ANTENNA_POWER_UNKNOWN = 2; ///< Power state unknown
	static constexpr uint8_t JAMMING_STATE_UNKNOWN = 0; ///< Unknown
	static constexpr uint8_t JAMMING_STATE_OK = 1; ///< No jamming detected
	static constexpr uint8_t JAMMING_STATE_WARNING = 2; ///< Interference visible but fix OK
	static constexpr uint8_t JAMMING_STATE_CRITICAL = 3; ///< Interference visible and no fix
#endif
};

PX4_MESSAGES_END

#ifndef __cplusplus
#define SENSOR_GNSS_RF_ANTENNA_STATUS_INIT 0
#define SENSOR_GNSS_RF_ANTENNA_STATUS_UNKNOWN 1
#define SENSOR_GNSS_RF_ANTENNA_STATUS_OK 2
#define SENSOR_GNSS_RF_ANTENNA_STATUS_SHORT 3
#define SENSOR_GNSS_RF_ANTENNA_STATUS_OPEN 4
#define SENSOR_GNSS_RF_ANTENNA_POWER_OFF 0
#define SENSOR_GNSS_RF_ANTENNA_POWER_ON 1
#define SENSOR_GNSS_RF_ANTENNA_POWER_UNKNOWN 2
#define SENSOR_GNSS_RF_JAMMING_STATE_UNKNOWN 0
#define SENSOR_GNSS_RF_JAMMING_STATE_OK 1
#define SENSOR_GNSS_RF_JAMMING_STATE_WARNING 2
#define SENSOR_GNSS_RF_JAMMING_STATE_CRITICAL 3
#endif

#define PX4_FIELDS_sensor_gnss_rf "sensor_gnss_rf:uint64_t timestamp;uint64_t timestamp_sample;uint32_t device_id;uint32_t post_status;uint32_t center_frequency;uint16_t noise_per_ms;uint16_t automatic_gain_control;uint8_t block_id;uint8_t antenna_status;uint8_t antenna_power;uint8_t jamming_indicator;uint8_t jamming_state;int8_t i_offset;uint8_t i_magnitude;int8_t q_offset;uint8_t q_magnitude;uint8_t[7] _padding0;"

PX4_TOPIC(sensor_gnss_rf_block0, sensor_gnss_rf_s, 48, 2155091932u, PX4_FIELDS_sensor_gnss_rf)
PX4_TOPIC(sensor_gnss_rf_block1, sensor_gnss_rf_s, 48, 2155091932u, PX4_FIELDS_sensor_gnss_rf)
PX4_TOPIC(sensor_gnss_rf_block2, sensor_gnss_rf_s, 48, 2155091932u, PX4_FIELDS_sensor_gnss_rf)
