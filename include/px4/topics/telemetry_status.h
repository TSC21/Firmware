// Generated from msg/TelemetryStatus.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct telemetry_status_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	float data_rate; ///< configured maximum data rate (Bytes/s)
	float rate_multiplier;
	float tx_rate_avg; ///< transmit rate average (Bytes/s)
	float tx_error_rate_avg; ///< transmit error rate average (Bytes/s)
	uint32_t tx_message_count; ///< total message sent count
	uint32_t tx_buffer_overruns; ///< number of TX buffer overruns
	float rx_rate_avg; ///< transmit rate average (Bytes/s)
	uint32_t rx_message_count; ///< count of total messages received
	uint32_t rx_message_lost_count;
	uint32_t rx_buffer_overruns; ///< number of RX buffer overruns
	uint32_t rx_parse_errors; ///< number of parse errors
	uint32_t rx_packet_drop_count; ///< number of packet drops
	uint32_t rx_unknown_message_count; ///< number of messages not in the dialect, not processed
	uint32_t rx_bad_signature_count; ///< number of messages with missing or invalid signature, not processed
	uint32_t rx_bad_crc_count; ///< number of known messages dropped for a bad CRC
	float rx_message_lost_rate; ///< fraction of messages lost (0 to 1)
	uint8_t type; ///< type of the radio hardware (LINK_TYPE_*)
	uint8_t mode;
	bool flow_control;
	bool forwarding;
	bool mavlink_v2;
	bool ftp;
	uint8_t streams;
	bool heartbeat_type_antenna_tracker; ///< MAV_TYPE_ANTENNA_TRACKER
	bool heartbeat_type_gcs; ///< MAV_TYPE_GCS
	bool heartbeat_type_onboard_controller; ///< MAV_TYPE_ONBOARD_CONTROLLER
	bool heartbeat_type_gimbal; ///< MAV_TYPE_GIMBAL
	bool heartbeat_type_adsb; ///< MAV_TYPE_ADSB
	bool heartbeat_type_flarm; ///< MAV_TYPE_FLARM
	bool heartbeat_type_camera; ///< MAV_TYPE_CAMERA
	bool heartbeat_type_parachute; ///< MAV_TYPE_PARACHUTE
	bool heartbeat_type_open_drone_id; ///< MAV_TYPE_ODID
	bool heartbeat_component_telemetry_radio; ///< MAV_COMP_ID_TELEMETRY_RADIO
	bool heartbeat_component_log; ///< MAV_COMP_ID_LOG
	bool heartbeat_component_osd; ///< MAV_COMP_ID_OSD
	bool heartbeat_component_vio; ///< MAV_COMP_ID_VISUAL_INERTIAL_ODOMETRY
	bool heartbeat_component_pairing_manager; ///< MAV_COMP_ID_PAIRING_MANAGER
	bool heartbeat_component_udp_bridge; ///< MAV_COMP_ID_UDP_BRIDGE
	bool heartbeat_component_uart_bridge; ///< MAV_COMP_ID_UART_BRIDGE
	bool open_drone_id_system_healthy;
	bool parachute_system_healthy;
	uint8_t _padding0[7];
#ifdef __cplusplus

	static constexpr uint8_t LINK_TYPE_GENERIC = 0;
	static constexpr uint8_t LINK_TYPE_UBIQUITY_BULLET = 1;
	static constexpr uint8_t LINK_TYPE_WIRE = 2;
	static constexpr uint8_t LINK_TYPE_USB = 3;
	static constexpr uint8_t LINK_TYPE_IRIDIUM = 4;
	static constexpr uint64_t HEARTBEAT_TIMEOUT_US = 2500000; ///< Heartbeat timeout (tolerate missing 1 + jitter)
#endif
};

PX4_MESSAGES_END

#ifndef __cplusplus
#define TELEMETRY_STATUS_LINK_TYPE_GENERIC 0
#define TELEMETRY_STATUS_LINK_TYPE_UBIQUITY_BULLET 1
#define TELEMETRY_STATUS_LINK_TYPE_WIRE 2
#define TELEMETRY_STATUS_LINK_TYPE_USB 3
#define TELEMETRY_STATUS_LINK_TYPE_IRIDIUM 4
#define TELEMETRY_STATUS_HEARTBEAT_TIMEOUT_US 2500000
#endif

#define PX4_FIELDS_telemetry_status "telemetry_status:uint64_t timestamp;float data_rate;float rate_multiplier;float tx_rate_avg;float tx_error_rate_avg;uint32_t tx_message_count;uint32_t tx_buffer_overruns;float rx_rate_avg;uint32_t rx_message_count;uint32_t rx_message_lost_count;uint32_t rx_buffer_overruns;uint32_t rx_parse_errors;uint32_t rx_packet_drop_count;uint32_t rx_unknown_message_count;uint32_t rx_bad_signature_count;uint32_t rx_bad_crc_count;float rx_message_lost_rate;uint8_t type;uint8_t mode;bool flow_control;bool forwarding;bool mavlink_v2;bool ftp;uint8_t streams;bool heartbeat_type_antenna_tracker;bool heartbeat_type_gcs;bool heartbeat_type_onboard_controller;bool heartbeat_type_gimbal;bool heartbeat_type_adsb;bool heartbeat_type_flarm;bool heartbeat_type_camera;bool heartbeat_type_parachute;bool heartbeat_type_open_drone_id;bool heartbeat_component_telemetry_radio;bool heartbeat_component_log;bool heartbeat_component_osd;bool heartbeat_component_vio;bool heartbeat_component_pairing_manager;bool heartbeat_component_udp_bridge;bool heartbeat_component_uart_bridge;bool open_drone_id_system_healthy;bool parachute_system_healthy;uint8_t[7] _padding0;"

PX4_TOPIC(telemetry_status, telemetry_status_s, 104, 2444907451u, PX4_FIELDS_telemetry_status)
