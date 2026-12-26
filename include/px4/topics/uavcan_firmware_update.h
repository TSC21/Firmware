// Generated from msg/UavcanFirmwareUpdate.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct uavcan_firmware_update_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	bool pending_updates; ///< true when one or more nodes requiring a firmware update have been detected and the update is not yet complete
	uint8_t _padding0[7];
};

PX4_MESSAGES_END

#define PX4_FIELDS_uavcan_firmware_update "uavcan_firmware_update:uint64_t timestamp;bool pending_updates;uint8_t[7] _padding0;"

PX4_TOPIC(uavcan_firmware_update, uavcan_firmware_update_s, 16, 3780875589u, PX4_FIELDS_uavcan_firmware_update)
