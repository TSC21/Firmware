// Generated from msg/SensorGyroFft.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct sensor_gyro_fft_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	uint64_t timestamp_sample;
	uint32_t device_id; ///< unique device ID for the sensor that does not change between power cycles
	float sensor_sample_rate_hz;
	float resolution_hz;
	float peak_frequencies_x[3]; ///< x axis peak frequencies
	float peak_frequencies_y[3]; ///< y axis peak frequencies
	float peak_frequencies_z[3]; ///< z axis peak frequencies
	float peak_snr_x[3]; ///< x axis peak SNR
	float peak_snr_y[3]; ///< y axis peak SNR
	float peak_snr_z[3]; ///< z axis peak SNR
	uint8_t _padding0[4];
};

PX4_MESSAGES_END

#define PX4_FIELDS_sensor_gyro_fft "sensor_gyro_fft:uint64_t timestamp;uint64_t timestamp_sample;uint32_t device_id;float sensor_sample_rate_hz;float resolution_hz;float[3] peak_frequencies_x;float[3] peak_frequencies_y;float[3] peak_frequencies_z;float[3] peak_snr_x;float[3] peak_snr_y;float[3] peak_snr_z;uint8_t[4] _padding0;"

PX4_TOPIC(sensor_gyro_fft, sensor_gyro_fft_s, 104, 3695220982u, PX4_FIELDS_sensor_gyro_fft)
