// Generated from msg/CanInterfaceStatus.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct can_interface_status_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	uint64_t io_errors;
	uint64_t frames_tx;
	uint64_t frames_rx;
	float bus_load; ///< estimated fraction of the bitrate in use, filtered over 3 s
	uint8_t interface;
	uint8_t _padding0[3];
};

PX4_MESSAGES_END

#define PX4_FIELDS_can_interface_status "can_interface_status:uint64_t timestamp;uint64_t io_errors;uint64_t frames_tx;uint64_t frames_rx;float bus_load;uint8_t interface;uint8_t[3] _padding0;"

PX4_TOPIC(can_interface_status, can_interface_status_s, 40, 724884094u, PX4_FIELDS_can_interface_status)
