// Generated from msg/DronecanNodeStatus.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct dronecan_node_status_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	uint32_t uptime_sec; ///< Node uptime
	uint16_t node_id; ///< The node ID which this data comes from
	uint16_t vendor_specific_status_code;
	uint8_t health;
	uint8_t mode;
	uint8_t sub_mode;
	uint8_t _padding0[5];
#ifdef __cplusplus

	static constexpr uint8_t HEALTH_OK = 0; ///< The node is functioning properly.
	static constexpr uint8_t HEALTH_WARNING = 1; ///< A critical parameter went out of range or the node encountered a minor failure.
	static constexpr uint8_t HEALTH_ERROR = 2; ///< The node encountered a major failure.
	static constexpr uint8_t HEALTH_CRITICAL = 3; ///< The node suffered a fatal malfunction.
	static constexpr uint8_t MODE_OPERATIONAL = 0; ///< Normal operating mode.
	static constexpr uint8_t MODE_INITIALIZATION = 1; ///< Initialization is in progress; this mode is entered immediately after startup.
	static constexpr uint8_t MODE_MAINTENANCE = 2; ///< E.g. calibration, the bootloader is running, etc.
	static constexpr uint8_t MODE_SOFTWARE_UPDATE = 3; ///< New software/firmware is being loaded.
	static constexpr uint8_t MODE_OFFLINE = 7; ///< The node is no longer available.
#endif
};

PX4_MESSAGES_END

#ifndef __cplusplus
#define DRONECAN_NODE_STATUS_HEALTH_OK 0
#define DRONECAN_NODE_STATUS_HEALTH_WARNING 1
#define DRONECAN_NODE_STATUS_HEALTH_ERROR 2
#define DRONECAN_NODE_STATUS_HEALTH_CRITICAL 3
#define DRONECAN_NODE_STATUS_MODE_OPERATIONAL 0
#define DRONECAN_NODE_STATUS_MODE_INITIALIZATION 1
#define DRONECAN_NODE_STATUS_MODE_MAINTENANCE 2
#define DRONECAN_NODE_STATUS_MODE_SOFTWARE_UPDATE 3
#define DRONECAN_NODE_STATUS_MODE_OFFLINE 7
#endif

#define PX4_FIELDS_dronecan_node_status "dronecan_node_status:uint64_t timestamp;uint32_t uptime_sec;uint16_t node_id;uint16_t vendor_specific_status_code;uint8_t health;uint8_t mode;uint8_t sub_mode;uint8_t[5] _padding0;"

PX4_TOPIC(dronecan_node_status, dronecan_node_status_s, 24, 278416179u, PX4_FIELDS_dronecan_node_status)
