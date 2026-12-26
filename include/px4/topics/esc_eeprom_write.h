// Generated from msg/EscEepromWrite.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct esc_eeprom_write_s {
	uint64_t timestamp; ///< [us] Time since system start
	uint32_t write_mask[2]; ///< [-] Bitmask indicating which bytes in the data array should be written (max 48 values)
	uint16_t length; ///< [-] Length of valid data
	uint8_t firmware; ///< [-] ESC firmware type (see ESC_FIRMWARE enum in MAVLink)
	uint8_t index; ///< [-] Index of the ESC (0 = ESC1, 1 = ESC2, etc, 255 = All)
	uint8_t data[48]; ///< [-] Raw ESC EEPROM data
	uint8_t _padding0[4];
#ifdef __cplusplus

	static constexpr uint8_t ORB_QUEUE_LENGTH = 8; ///< To support 8 queued up requests
#endif
};

PX4_MESSAGES_END

#ifndef __cplusplus
#define ESC_EEPROM_WRITE_ORB_QUEUE_LENGTH 8
#endif

#define PX4_FIELDS_esc_eeprom_write "esc_eeprom_write:uint64_t timestamp;uint32_t[2] write_mask;uint16_t length;uint8_t firmware;uint8_t index;uint8_t[48] data;uint8_t[4] _padding0;"

PX4_TOPIC(esc_eeprom_write, esc_eeprom_write_s, 72, 43736068u, PX4_FIELDS_esc_eeprom_write)
