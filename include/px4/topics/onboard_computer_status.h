// Generated from msg/OnboardComputerStatus.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct onboard_computer_status_s {
	uint64_t timestamp; ///< [us] time since system start (microseconds)
	uint32_t uptime; ///< [ms] time since system boot of the companion (milliseconds)
	uint32_t ram_usage; ///< [MB] Amount of used RAM on the component system
	uint32_t ram_total; ///< [MB] Total amount of RAM on the component system
	uint32_t storage_type[4]; ///< Storage type: 0: HDD, 1: SSD, 2: EMMC, 3: SD card (non-removable), 4: SD card (removable)
	uint32_t storage_usage[4]; ///< [MB] Amount of used storage space on the component system
	uint32_t storage_total[4]; ///< [MB] Total amount of storage space on the component system
	uint32_t link_type[6]; ///< [Kb/s] Link type: 0-9: UART, 10-19: Wired network, 20-29: Wifi, 30-39: Point-to-point proprietary, 40-49: Mesh proprietary
	uint32_t link_tx_rate[6]; ///< [Kb/s] Network traffic from the component system
	uint32_t link_rx_rate[6]; ///< [Kb/s] Network traffic to the component system
	uint32_t link_tx_max[6]; ///< [Kb/s] Network capacity from the component system
	uint32_t link_rx_max[6]; ///< [Kb/s] Network capacity to the component system
	int16_t fan_speed[4]; ///< [rpm] Fan speeds
	uint8_t type; ///< type of onboard computer 0: Mission computer primary, 1: Mission computer backup 1, 2: Mission computer backup 2, 3: Compute node, 4-5: Compute spares, 6-9: Payload computers.
	uint8_t cpu_cores[8]; ///< CPU usage on the component in percent
	uint8_t cpu_combined[10]; ///< Combined CPU usage as the last 10 slices of 100 MS
	uint8_t gpu_cores[4]; ///< GPU usage on the component in percent
	uint8_t gpu_combined[10]; ///< Combined GPU usage as the last 10 slices of 100 MS
	int8_t temperature_board; ///< [degC] Temperature of the board
	int8_t temperature_core[8]; ///< [degC] Temperature of the CPU core
	uint8_t _padding0[2];
};

PX4_MESSAGES_END

#define PX4_FIELDS_onboard_computer_status "onboard_computer_status:uint64_t timestamp;uint32_t uptime;uint32_t ram_usage;uint32_t ram_total;uint32_t[4] storage_type;uint32_t[4] storage_usage;uint32_t[4] storage_total;uint32_t[6] link_type;uint32_t[6] link_tx_rate;uint32_t[6] link_rx_rate;uint32_t[6] link_tx_max;uint32_t[6] link_rx_max;int16_t[4] fan_speed;uint8_t type;uint8_t[8] cpu_cores;uint8_t[10] cpu_combined;uint8_t[4] gpu_cores;uint8_t[10] gpu_combined;int8_t temperature_board;int8_t[8] temperature_core;uint8_t[2] _padding0;"

PX4_TOPIC(onboard_computer_status, onboard_computer_status_s, 240, 49524795u, PX4_FIELDS_onboard_computer_status)
