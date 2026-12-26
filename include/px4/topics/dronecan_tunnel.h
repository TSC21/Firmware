// Generated from msg/DronecanTunnel.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct dronecan_tunnel_s {
	uint64_t timestamp; ///< [us] Time since system start
	uint16_t sequence; ///< [-] Message count for this sender, gaps are messages lost after reception; starts over at 0 when the sender is tracked anew
	uint8_t node_id; ///< [-] Node ID of the sender, 0 for data to send
	uint8_t protocol; ///< [@enum PROTOCOL] Protocol of the tunneled data
	uint8_t channel_id; ///< [-] Stream of the sender within the protocol (GNSS receiver instance for PROTOCOL_GPS_GENERIC)
	uint8_t transfers_lost; ///< [-] Transfers from this sender lost before this one, at least; not counted after a silence over 1 s
	uint8_t len; ///< [-] Number of valid bytes in data
	uint8_t data[60]; ///< [-] Tunneled bytes
	uint8_t _padding0[5];
#ifdef __cplusplus

	static constexpr uint8_t PROTOCOL_MAVLINK = 0; ///< MAVLink
	static constexpr uint8_t PROTOCOL_MAVLINK2 = 1; ///< MAVLink 2
	static constexpr uint8_t PROTOCOL_GPS_GENERIC = 2; ///< Byte stream of a GNSS receiver, in any of its protocols
	static constexpr uint8_t PROTOCOL_UNDEFINED = 255; ///< Undefined
	static constexpr uint8_t ORB_QUEUE_LENGTH = 128;
#endif
};

PX4_MESSAGES_END

#ifndef __cplusplus
#define DRONECAN_TUNNEL_PROTOCOL_MAVLINK 0
#define DRONECAN_TUNNEL_PROTOCOL_MAVLINK2 1
#define DRONECAN_TUNNEL_PROTOCOL_GPS_GENERIC 2
#define DRONECAN_TUNNEL_PROTOCOL_UNDEFINED 255
#define DRONECAN_TUNNEL_ORB_QUEUE_LENGTH 128
#endif

#define PX4_FIELDS_dronecan_tunnel "dronecan_tunnel:uint64_t timestamp;uint16_t sequence;uint8_t node_id;uint8_t protocol;uint8_t channel_id;uint8_t transfers_lost;uint8_t len;uint8_t[60] data;uint8_t[5] _padding0;"

PX4_TOPIC(dronecan_tunnel_tx, dronecan_tunnel_s, 80, 3746022020u, PX4_FIELDS_dronecan_tunnel)
PX4_TOPIC(dronecan_tunnel_rx, dronecan_tunnel_s, 80, 3746022020u, PX4_FIELDS_dronecan_tunnel)
