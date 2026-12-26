// Generated from msg/BatteryInfo.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct battery_info_s {
	uint64_t timestamp; ///< [us] Time since system start
	uint8_t id; ///< Must match the id in the battery_status message for the same battery
	char serial_number[32]; ///< [@invalid 0 All bytes] Serial number of the battery pack in ASCII characters, 0 terminated
	uint8_t _padding0[7];
};

PX4_MESSAGES_END

#define PX4_FIELDS_battery_info "battery_info:uint64_t timestamp;uint8_t id;char[32] serial_number;uint8_t[7] _padding0;"

PX4_TOPIC(battery_info, battery_info_s, 48, 2037448303u, PX4_FIELDS_battery_info)
