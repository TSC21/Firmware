// Generated from msg/GainCompression.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct gain_compression_s {
	uint64_t timestamp; ///< Time since system start (microseconds)
	float compression_gains[3]; ///< [-] [@frame FRD] [@range 0, 1] Multiplicative gain to modify the output of the controller per axis
	float spectral_damper_hpf[3]; ///< [-] [@frame FRD] Squared output of spectral damper high-pass filter
	float spectral_damper_out[3]; ///< [-] [@frame FRD] Spectral damper output squared
	uint8_t _padding0[4];
};

PX4_MESSAGES_END

#define PX4_FIELDS_gain_compression "gain_compression:uint64_t timestamp;float[3] compression_gains;float[3] spectral_damper_hpf;float[3] spectral_damper_out;uint8_t[4] _padding0;"

PX4_TOPIC(gain_compression, gain_compression_s, 48, 1875406412u, PX4_FIELDS_gain_compression)
