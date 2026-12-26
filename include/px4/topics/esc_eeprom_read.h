// Generated from msg/EscEepromRead.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct esc_eeprom_read_s {
	uint64_t timestamp; ///< [us] Time since system start
	uint64_t timestamp_sample; ///< [us] Time the dump was read from the ESC. Unchanged when a cached dump is republished
	uint16_t length; ///< [-] Length of valid data
	uint8_t firmware; ///< [-] ESC firmware type (see ESC_FIRMWARE enum in MAVLink)
	uint8_t index; ///< [-] Index of the ESC (0 = ESC1, 1 = ESC2, etc.)
	uint8_t data[48]; ///< [-] Raw ESC EEPROM data
	uint8_t _padding0[4];
#ifdef __cplusplus

	static constexpr uint8_t ORB_QUEUE_LENGTH = 12; ///< One dump per ESC, up to esc_status CONNECTED_ESC_MAX
#endif
};

PX4_MESSAGES_END

#ifndef __cplusplus
#define ESC_EEPROM_READ_ORB_QUEUE_LENGTH 12
#endif

#define PX4_FIELDS_esc_eeprom_read "esc_eeprom_read:uint64_t timestamp;uint64_t timestamp_sample;uint16_t length;uint8_t firmware;uint8_t index;uint8_t[48] data;uint8_t[4] _padding0;"

PX4_TOPIC(esc_eeprom_read, esc_eeprom_read_s, 72, 3161426406u, PX4_FIELDS_esc_eeprom_read)
