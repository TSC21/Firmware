// Generated from msg/InputRc.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct input_rc_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	uint64_t timestamp_last_signal; ///< last valid reception time
	int32_t rssi; ///< receive signal strength indicator (RSSI): < 0: Undefined, 0: no signal, 100: full reception
	float rssi_dbm; ///< Actual rssi in units of dBm. NaN = invalid
	uint16_t rc_lost_frame_count; ///< Number of lost RC frames. Note: intended purpose: observe the radio link quality if RSSI is not available. This value must not be used to trigger any failsafe-alike functionality.
	uint16_t rc_total_frame_count; ///< Number of total RC frames. Note: intended purpose: observe the radio link quality if RSSI is not available. This value must not be used to trigger any failsafe-alike functionality.
	uint16_t rc_ppm_frame_length; ///< Length of a single PPM frame. Zero for non-PPM systems
	uint16_t rc_frame_rate; ///< RC frame rate in msg/second. 0 = invalid
	uint16_t values[18]; ///< measured pulse widths for each of the supported channels
	uint8_t channel_count; ///< number of channels actually being seen
	bool rc_failsafe; ///< explicit failsafe flag: true on TX failure or TX out of range , false otherwise. Only the true state is reliable, as there are some (PPM) receivers on the market going into failsafe without telling us explicitly.
	bool rc_lost; ///< RC receiver connection status: True,if no frame has arrived in the expected time, false otherwise. True usually means that the receiver has been disconnected, but can also indicate a radio link loss on "stupid" systems. Will remain false, if a RX with failsafe option continues to transmit frames after a link loss.
	uint8_t input_source; ///< Input source
	int8_t link_quality; ///< link quality. Percentage 0-100%. -1 = invalid
	int8_t link_snr; ///< link signal to noise ratio in units of dB. -1 = invalid
	uint8_t _padding0[6];
#ifdef __cplusplus

	static constexpr uint8_t RC_INPUT_SOURCE_UNKNOWN = 0;
	static constexpr uint8_t RC_INPUT_SOURCE_PX4FMU_PPM = 1;
	static constexpr uint8_t RC_INPUT_SOURCE_PX4IO_PPM = 2;
	static constexpr uint8_t RC_INPUT_SOURCE_PX4IO_SPEKTRUM = 3;
	static constexpr uint8_t RC_INPUT_SOURCE_PX4IO_SBUS = 4;
	static constexpr uint8_t RC_INPUT_SOURCE_PX4IO_ST24 = 5;
	static constexpr uint8_t RC_INPUT_SOURCE_MAVLINK = 6;
	static constexpr uint8_t RC_INPUT_SOURCE_QURT = 7;
	static constexpr uint8_t RC_INPUT_SOURCE_PX4FMU_SPEKTRUM = 8;
	static constexpr uint8_t RC_INPUT_SOURCE_PX4FMU_SBUS = 9;
	static constexpr uint8_t RC_INPUT_SOURCE_PX4FMU_ST24 = 10;
	static constexpr uint8_t RC_INPUT_SOURCE_PX4FMU_SUMD = 11;
	static constexpr uint8_t RC_INPUT_SOURCE_PX4FMU_DSM = 12;
	static constexpr uint8_t RC_INPUT_SOURCE_PX4IO_SUMD = 13;
	static constexpr uint8_t RC_INPUT_SOURCE_PX4FMU_CRSF = 14;
	static constexpr uint8_t RC_INPUT_SOURCE_PX4FMU_GHST = 15;
	static constexpr uint8_t RC_INPUT_MAX_CHANNELS = 18; ///< Maximum number of R/C input channels in the system. S.Bus has up to 18 channels.
	static constexpr int8_t RSSI_MAX = 100;
#endif
};

PX4_MESSAGES_END

#ifndef __cplusplus
#define INPUT_RC_RC_INPUT_SOURCE_UNKNOWN 0
#define INPUT_RC_RC_INPUT_SOURCE_PX4FMU_PPM 1
#define INPUT_RC_RC_INPUT_SOURCE_PX4IO_PPM 2
#define INPUT_RC_RC_INPUT_SOURCE_PX4IO_SPEKTRUM 3
#define INPUT_RC_RC_INPUT_SOURCE_PX4IO_SBUS 4
#define INPUT_RC_RC_INPUT_SOURCE_PX4IO_ST24 5
#define INPUT_RC_RC_INPUT_SOURCE_MAVLINK 6
#define INPUT_RC_RC_INPUT_SOURCE_QURT 7
#define INPUT_RC_RC_INPUT_SOURCE_PX4FMU_SPEKTRUM 8
#define INPUT_RC_RC_INPUT_SOURCE_PX4FMU_SBUS 9
#define INPUT_RC_RC_INPUT_SOURCE_PX4FMU_ST24 10
#define INPUT_RC_RC_INPUT_SOURCE_PX4FMU_SUMD 11
#define INPUT_RC_RC_INPUT_SOURCE_PX4FMU_DSM 12
#define INPUT_RC_RC_INPUT_SOURCE_PX4IO_SUMD 13
#define INPUT_RC_RC_INPUT_SOURCE_PX4FMU_CRSF 14
#define INPUT_RC_RC_INPUT_SOURCE_PX4FMU_GHST 15
#define INPUT_RC_RC_INPUT_MAX_CHANNELS 18
#define INPUT_RC_RSSI_MAX 100
#endif

#define PX4_FIELDS_input_rc "input_rc:uint64_t timestamp;uint64_t timestamp_last_signal;int32_t rssi;float rssi_dbm;uint16_t rc_lost_frame_count;uint16_t rc_total_frame_count;uint16_t rc_ppm_frame_length;uint16_t rc_frame_rate;uint16_t[18] values;uint8_t channel_count;bool rc_failsafe;bool rc_lost;uint8_t input_source;int8_t link_quality;int8_t link_snr;uint8_t[6] _padding0;"

PX4_TOPIC(input_rc, input_rc_s, 80, 3054728076u, PX4_FIELDS_input_rc)
