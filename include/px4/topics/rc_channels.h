// Generated from msg/RcChannels.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct rc_channels_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	uint64_t timestamp_last_valid; ///< Timestamp of last valid RC signal
	float channels[18]; ///< Scaled to -1..1 (throttle: 0..1)
	uint32_t frame_drop_count; ///< Number of dropped frames
	uint8_t channel_count; ///< Number of valid channels
	uint8_t rssi; ///< Receive signal strength index
	bool signal_lost; ///< Control signal lost, should be checked together with topic timeout
	bool calibrated; ///< RC is calibrated (RC_CHAN_CNT and at least one stick mapping set)
};

PX4_MESSAGES_END

#define PX4_FIELDS_rc_channels "rc_channels:uint64_t timestamp;uint64_t timestamp_last_valid;float[18] channels;uint32_t frame_drop_count;uint8_t channel_count;uint8_t rssi;bool signal_lost;bool calibrated;"

PX4_TOPIC(rc_channels, rc_channels_s, 96, 420030859u, PX4_FIELDS_rc_channels)
