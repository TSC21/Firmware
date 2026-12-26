// Generated from msg/SensorGnssSpectrum.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct sensor_gnss_spectrum_s {
	uint64_t timestamp; ///< [us] Time since system start
	uint64_t timestamp_sample; ///< [us] Timestamp of the raw data
	uint32_t device_id; ///< Unique device ID for the sensor that does not change between power cycles
	uint32_t spectrum_span; ///< [Hz] Frequency span covered by the spectrum
	uint32_t resolution; ///< [Hz] Frequency resolution of the spectrum (bin width)
	uint32_t center_frequency; ///< [Hz] Center frequency of the spectrum span
	uint8_t block_id; ///< [-] Only used for multi-topic publishing. Use center_frequency to determine which RF band it is.
	uint8_t spectrum[256]; ///< [(2^-2)dB] Spectrum magnitude per bin (number of points = spectrum_span / resolution)
	uint8_t programmable_gain_amplifier; ///< [dB] Programmable gain amplifier setting
	uint8_t _padding0[6];
};

PX4_MESSAGES_END

#define PX4_FIELDS_sensor_gnss_spectrum "sensor_gnss_spectrum:uint64_t timestamp;uint64_t timestamp_sample;uint32_t device_id;uint32_t spectrum_span;uint32_t resolution;uint32_t center_frequency;uint8_t block_id;uint8_t[256] spectrum;uint8_t programmable_gain_amplifier;uint8_t[6] _padding0;"

PX4_TOPIC(sensor_gnss_spectrum_block0, sensor_gnss_spectrum_s, 296, 2950278926u, PX4_FIELDS_sensor_gnss_spectrum)
PX4_TOPIC(sensor_gnss_spectrum_block1, sensor_gnss_spectrum_s, 296, 2950278926u, PX4_FIELDS_sensor_gnss_spectrum)
PX4_TOPIC(sensor_gnss_spectrum_block2, sensor_gnss_spectrum_s, 296, 2950278926u, PX4_FIELDS_sensor_gnss_spectrum)
