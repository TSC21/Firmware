// Generated from msg/MavlinkTunnel.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct mavlink_tunnel_s {
	uint64_t timestamp; ///< Time since system start (microseconds)
	uint32_t target_system; ///< System ID (can be 0 for broadcast, but this is discouraged)
	uint16_t payload_type; ///< A code that identifies the content of the payload (0 for unknown, which is the default). If this code is less than 32768, it is a 'registered' payload type and the corresponding code should be added to the MAV_TUNNEL_PAYLOAD_TYPE enum. Software creators can register blocks of types as needed. Codes greater than 32767 are considered local experiments and should not be checked in to any widely distributed codebase.
	uint8_t target_component; ///< Component ID (can be 0 for broadcast, but this is discouraged)
	uint8_t payload_length; ///< Length of the data transported in payload
	uint8_t payload[128]; ///< Data itself
#ifdef __cplusplus

	static constexpr uint8_t MAV_TUNNEL_PAYLOAD_TYPE_UNKNOWN = 0; ///< Encoding of payload unknown
	static constexpr uint8_t MAV_TUNNEL_PAYLOAD_TYPE_STORM32_RESERVED0 = 200; ///< Registered for STorM32 gimbal controller
	static constexpr uint8_t MAV_TUNNEL_PAYLOAD_TYPE_STORM32_RESERVED1 = 201; ///< Registered for STorM32 gimbal controller
	static constexpr uint8_t MAV_TUNNEL_PAYLOAD_TYPE_STORM32_RESERVED2 = 202; ///< Registered for STorM32 gimbal controller
	static constexpr uint8_t MAV_TUNNEL_PAYLOAD_TYPE_STORM32_RESERVED3 = 203; ///< Registered for STorM32 gimbal controller
	static constexpr uint8_t MAV_TUNNEL_PAYLOAD_TYPE_STORM32_RESERVED4 = 204; ///< Registered for STorM32 gimbal controller
	static constexpr uint8_t MAV_TUNNEL_PAYLOAD_TYPE_STORM32_RESERVED5 = 205; ///< Registered for STorM32 gimbal controller
	static constexpr uint8_t MAV_TUNNEL_PAYLOAD_TYPE_STORM32_RESERVED6 = 206; ///< Registered for STorM32 gimbal controller
	static constexpr uint8_t MAV_TUNNEL_PAYLOAD_TYPE_STORM32_RESERVED7 = 207; ///< Registered for STorM32 gimbal controller
	static constexpr uint8_t MAV_TUNNEL_PAYLOAD_TYPE_STORM32_RESERVED8 = 208; ///< Registered for STorM32 gimbal controller
	static constexpr uint8_t MAV_TUNNEL_PAYLOAD_TYPE_STORM32_RESERVED9 = 209; ///< Registered for STorM32 gimbal controller
#endif
};

PX4_MESSAGES_END

#ifndef __cplusplus
#define MAVLINK_TUNNEL_MAV_TUNNEL_PAYLOAD_TYPE_UNKNOWN 0
#define MAVLINK_TUNNEL_MAV_TUNNEL_PAYLOAD_TYPE_STORM32_RESERVED0 200
#define MAVLINK_TUNNEL_MAV_TUNNEL_PAYLOAD_TYPE_STORM32_RESERVED1 201
#define MAVLINK_TUNNEL_MAV_TUNNEL_PAYLOAD_TYPE_STORM32_RESERVED2 202
#define MAVLINK_TUNNEL_MAV_TUNNEL_PAYLOAD_TYPE_STORM32_RESERVED3 203
#define MAVLINK_TUNNEL_MAV_TUNNEL_PAYLOAD_TYPE_STORM32_RESERVED4 204
#define MAVLINK_TUNNEL_MAV_TUNNEL_PAYLOAD_TYPE_STORM32_RESERVED5 205
#define MAVLINK_TUNNEL_MAV_TUNNEL_PAYLOAD_TYPE_STORM32_RESERVED6 206
#define MAVLINK_TUNNEL_MAV_TUNNEL_PAYLOAD_TYPE_STORM32_RESERVED7 207
#define MAVLINK_TUNNEL_MAV_TUNNEL_PAYLOAD_TYPE_STORM32_RESERVED8 208
#define MAVLINK_TUNNEL_MAV_TUNNEL_PAYLOAD_TYPE_STORM32_RESERVED9 209
#endif

#define PX4_FIELDS_mavlink_tunnel "mavlink_tunnel:uint64_t timestamp;uint32_t target_system;uint16_t payload_type;uint8_t target_component;uint8_t payload_length;uint8_t[128] payload;"

PX4_TOPIC(mavlink_tunnel, mavlink_tunnel_s, 144, 971879224u, PX4_FIELDS_mavlink_tunnel)
PX4_TOPIC(esc_serial_passthru, mavlink_tunnel_s, 144, 971879224u, PX4_FIELDS_mavlink_tunnel)
PX4_TOPIC(io_serial_passthru, mavlink_tunnel_s, 144, 971879224u, PX4_FIELDS_mavlink_tunnel)
