// Generated from msg/Vtx.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct vtx_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	uint16_t frequency; ///< Frequency in MHz, zero indicates unknown
	uint8_t protocol;
	uint8_t device;
	uint8_t mode;
	int8_t band; ///< Band number (0-23), negative values indicate frequency mode
	int8_t channel; ///< Channel number (0-15), negative values indicate frequency mode
	uint8_t band_letter; ///< Band letter as ASCII
	uint8_t band_name[12]; ///< Band name in ASCII without null termination
	int8_t power_level; ///< Current power level (0-15), negative values indicate unknown
	uint8_t power_label[4]; ///< Current power label in ASCII without null termination
	uint8_t _padding0[7];
#ifdef __cplusplus

	static constexpr uint8_t BAND_NAME_LENGTH = 12;
	static constexpr uint8_t POWER_LABEL_LENGTH = 4;
	static constexpr uint8_t PROTOCOL_NONE = 0; ///< No protocol is detected, usually an error
	static constexpr uint8_t PROTOCOL_SMART_AUDIO_V1 = 10;
	static constexpr uint8_t PROTOCOL_SMART_AUDIO_V2 = 20;
	static constexpr uint8_t PROTOCOL_SMART_AUDIO_V2_1 = 21;
	static constexpr uint8_t PROTOCOL_TRAMP = 100;
	static constexpr uint8_t DEVICE_UNKNOWN = 0;
	static constexpr uint8_t DEVICE_PEAK_THOR = 20;
	static constexpr uint8_t MODE_NORMAL = 0;
	static constexpr uint8_t MODE_PIT = 1;
#endif
};

PX4_MESSAGES_END

#ifndef __cplusplus
#define VTX_BAND_NAME_LENGTH 12
#define VTX_POWER_LABEL_LENGTH 4
#define VTX_PROTOCOL_NONE 0
#define VTX_PROTOCOL_SMART_AUDIO_V1 10
#define VTX_PROTOCOL_SMART_AUDIO_V2 20
#define VTX_PROTOCOL_SMART_AUDIO_V2_1 21
#define VTX_PROTOCOL_TRAMP 100
#define VTX_DEVICE_UNKNOWN 0
#define VTX_DEVICE_PEAK_THOR 20
#define VTX_MODE_NORMAL 0
#define VTX_MODE_PIT 1
#endif

#define PX4_FIELDS_vtx "vtx:uint64_t timestamp;uint16_t frequency;uint8_t protocol;uint8_t device;uint8_t mode;int8_t band;int8_t channel;uint8_t band_letter;uint8_t[12] band_name;int8_t power_level;uint8_t[4] power_label;uint8_t[7] _padding0;"

PX4_TOPIC(vtx, vtx_s, 40, 3317047036u, PX4_FIELDS_vtx)
