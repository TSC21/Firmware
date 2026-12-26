// Generated from msg/SystemPower.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct system_power_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	float voltage5v_v; ///< peripheral 5V rail voltage
	float voltage_payload_v; ///< payload rail voltage
	float sensors3v3[4]; ///< Sensors 3V3 rail voltage
	uint8_t sensors3v3_valid; ///< Sensors 3V3 rail voltage was read (bitfield).
	uint8_t usb_connected; ///< USB is connected when 1
	uint8_t brick_valid; ///< brick bits power is good when bit 1
	uint8_t usb_valid; ///< USB is valid when 1
	uint8_t servo_valid; ///< servo power is good when 1
	uint8_t periph_5v_oc; ///< peripheral overcurrent when 1
	uint8_t hipower_5v_oc; ///< high power peripheral overcurrent when 1
	uint8_t comp_5v_valid; ///< 5V to companion valid
	uint8_t can1_gps1_5v_valid; ///< 5V for CAN1/GPS1 valid
	uint8_t payload_v_valid; ///< payload rail voltage is valid
	uint8_t _padding0[6];
#ifdef __cplusplus

	static constexpr uint8_t BRICK1_VALID_SHIFTS = 0;
	static constexpr uint8_t BRICK1_VALID_MASK = 1;
	static constexpr uint8_t BRICK2_VALID_SHIFTS = 1;
	static constexpr uint8_t BRICK2_VALID_MASK = 2;
	static constexpr uint8_t BRICK3_VALID_SHIFTS = 2;
	static constexpr uint8_t BRICK3_VALID_MASK = 4;
	static constexpr uint8_t BRICK4_VALID_SHIFTS = 3;
	static constexpr uint8_t BRICK4_VALID_MASK = 8;
#endif
};

PX4_MESSAGES_END

#ifndef __cplusplus
#define SYSTEM_POWER_BRICK1_VALID_SHIFTS 0
#define SYSTEM_POWER_BRICK1_VALID_MASK 1
#define SYSTEM_POWER_BRICK2_VALID_SHIFTS 1
#define SYSTEM_POWER_BRICK2_VALID_MASK 2
#define SYSTEM_POWER_BRICK3_VALID_SHIFTS 2
#define SYSTEM_POWER_BRICK3_VALID_MASK 4
#define SYSTEM_POWER_BRICK4_VALID_SHIFTS 3
#define SYSTEM_POWER_BRICK4_VALID_MASK 8
#endif

#define PX4_FIELDS_system_power "system_power:uint64_t timestamp;float voltage5v_v;float voltage_payload_v;float[4] sensors3v3;uint8_t sensors3v3_valid;uint8_t usb_connected;uint8_t brick_valid;uint8_t usb_valid;uint8_t servo_valid;uint8_t periph_5v_oc;uint8_t hipower_5v_oc;uint8_t comp_5v_valid;uint8_t can1_gps1_5v_valid;uint8_t payload_v_valid;uint8_t[6] _padding0;"

PX4_TOPIC(system_power, system_power_s, 48, 428769784u, PX4_FIELDS_system_power)
