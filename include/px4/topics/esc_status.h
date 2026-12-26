// Generated from msg/EscStatus.msg
#pragma once

#include <px4/topic.h>
#include <px4/topics/esc_report.h>

PX4_MESSAGES_BEGIN

struct esc_status_s {
	uint64_t timestamp; ///< [us] Time since system start
	uint16_t counter; ///< [-] Incremented by the writing thread everytime new data is stored
	uint16_t esc_online_flags; ///< Bitmask indicating which ESC is online/offline (in motor order)
	uint16_t esc_armed_flags; ///< [-] Bitmask indicating which ESC is armed (in motor order)
	uint8_t esc_count; ///< [-] Number of connected ESCs
	uint8_t esc_connectiontype; ///< [@enum ESC_CONNECTION_TYPE] How ESCs connected to the system
	struct esc_report_s esc[12];
#ifdef __cplusplus

	static constexpr uint8_t CONNECTED_ESC_MAX = 12; ///< The number of ESCs supported (Motor1-Motor12)
	static constexpr uint8_t ESC_CONNECTION_TYPE_PPM = 0; ///< Traditional PPM ESC
	static constexpr uint8_t ESC_CONNECTION_TYPE_SERIAL = 1; ///< Serial Bus connected ESC
	static constexpr uint8_t ESC_CONNECTION_TYPE_ONESHOT = 2; ///< One Shot PPM
	static constexpr uint8_t ESC_CONNECTION_TYPE_I2C = 3; ///< I2C
	static constexpr uint8_t ESC_CONNECTION_TYPE_CAN = 4; ///< CAN-Bus
	static constexpr uint8_t ESC_CONNECTION_TYPE_DSHOT = 5; ///< DShot
#endif
};

PX4_MESSAGES_END

#ifndef __cplusplus
#define ESC_STATUS_CONNECTED_ESC_MAX 12
#define ESC_STATUS_ESC_CONNECTION_TYPE_PPM 0
#define ESC_STATUS_ESC_CONNECTION_TYPE_SERIAL 1
#define ESC_STATUS_ESC_CONNECTION_TYPE_ONESHOT 2
#define ESC_STATUS_ESC_CONNECTION_TYPE_I2C 3
#define ESC_STATUS_ESC_CONNECTION_TYPE_CAN 4
#define ESC_STATUS_ESC_CONNECTION_TYPE_DSHOT 5
#endif

#define PX4_FIELDS_esc_status "esc_status:uint64_t timestamp;uint16_t counter;uint16_t esc_online_flags;uint16_t esc_armed_flags;uint8_t esc_count;uint8_t esc_connectiontype;esc_report[12] esc;" "\n" PX4_FIELDS_esc_report

PX4_TOPIC(esc_status, esc_status_s, 496, 1301248994u, PX4_FIELDS_esc_status)
