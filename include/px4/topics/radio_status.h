// Generated from msg/RadioStatus.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct radio_status_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	uint16_t rxerrors; ///< receive errors
	uint16_t fix; ///< count of error corrected packets
	uint8_t rssi; ///< local signal strength
	uint8_t remote_rssi; ///< remote signal strength
	uint8_t txbuf; ///< how full the tx buffer is as a percentage
	uint8_t noise; ///< background noise level
	uint8_t remote_noise; ///< remote background noise level
	uint8_t _padding0[7];
};

PX4_MESSAGES_END

#define PX4_FIELDS_radio_status "radio_status:uint64_t timestamp;uint16_t rxerrors;uint16_t fix;uint8_t rssi;uint8_t remote_rssi;uint8_t txbuf;uint8_t noise;uint8_t remote_noise;uint8_t[7] _padding0;"

PX4_TOPIC(radio_status, radio_status_s, 24, 2714637400u, PX4_FIELDS_radio_status)
