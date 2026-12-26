// Generated from msg/CellularStatus.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct cellular_status_s {
	uint64_t timestamp; ///< [us] Time since system start
	uint32_t link_tx_rate; ///< [KiB/s] [@invalid 0] Download rate
	uint32_t link_rx_rate; ///< [KiB/s] [@invalid 0] Upload rate
	float band_frequency; ///< [MHz] [@invalid 0] LTE radio frequency
	uint32_t channel_number; ///< [@invalid 0] Channel Number (CN), Absolute radio-frequency (ARFCN) / E-UTRA (EARFCN) / UTRA (UARFCN) / New radio (NR_CH)
	float rx_level; ///< [dBm] [@invalid 0] Receiver signal level. On 3G is Received Signal Code Power (RSCP). On LTE Reference Signal Received Power (RSRP). On 5G is New Radio Reference Signal Received Power (NR_RSRP)
	float tx_level; ///< [dBm] [@invalid 0] Transmitter signal absolute level
	float rx_quality; ///< [dBm] [@invalid 0] Received signal quality. On 3G is Receiver Quality (RxQual). On LTE is Reference Signal Received Quality (RSRQ). On 5G is New Radio Reference Signal Received Quality (NR_RSRQ)
	float sinr; ///< [dB] [@invalid 0] Signal to Interference plus Noise Ratio
	uint16_t mcc; ///< [@invalid UINT16_MAX] Mobile country code
	uint16_t mnc; ///< [@invalid UINT16_MAX] Mobile network code
	uint16_t lac; ///< [@invalid 0] Location area code
	uint8_t status; ///< [@enum STATUS_FLAG] Status
	uint8_t failure_reason; ///< [@enum FAILURE_REASON] Failure reason
	uint8_t type; ///< [@enum CELLULAR_NETWORK_RADIO_TYPE] Cellular network radio type
	uint8_t quality; ///< [%] [@invalid UINT8_MAX] Cellular network signal quality in percent. May be used for RSSI
	uint8_t id; ///< [-] Cellular instance number. Indexed from 1. A value of 0 indicates the sender does not support reporting of multiple modems
	char cell_tower_id[9]; ///< [@invalid 0] ID of the currently connected cell tower. Must be NULL terminated if the length is less than 9 human-readable characters, and without NULL termination character if the length is exactly 9 characters
	uint8_t band_number; ///< [-] [@invalid 0] LTE frequency band number
	uint8_t _padding0[3];
#ifdef __cplusplus

	static constexpr uint8_t STATUS_FLAG_UNKNOWN = 0; ///< State unknown or not reportable
	static constexpr uint8_t STATUS_FLAG_FAILED = 1; ///< Modem is unusable
	static constexpr uint8_t STATUS_FLAG_INITIALIZING = 2; ///< Modem is being initialized
	static constexpr uint8_t STATUS_FLAG_LOCKED = 3; ///< Modem is locked
	static constexpr uint8_t STATUS_FLAG_DISABLED = 4; ///< Modem is not enabled and is powered down
	static constexpr uint8_t STATUS_FLAG_DISABLING = 5; ///< Modem is currently transitioning to the STATUS_FLAG_DISABLED state
	static constexpr uint8_t STATUS_FLAG_ENABLING = 6; ///< Modem is currently transitioning to the STATUS_FLAG_ENABLED state
	static constexpr uint8_t STATUS_FLAG_ENABLED = 7; ///< Modem is enabled and powered on but not registered with a network provider and not available for data connections
	static constexpr uint8_t STATUS_FLAG_SEARCHING = 8; ///< Modem is searching for a network provider to register
	static constexpr uint8_t STATUS_FLAG_REGISTERED = 9; ///< Modem is registered with a network provider, and data connections and messaging may be available for use
	static constexpr uint8_t STATUS_FLAG_DISCONNECTING = 10; ///< Modem is disconnecting and deactivating the last active packet data bearer. This state will not be entered if more than one packet data bearer is active and one of the active bearers is deactivated
	static constexpr uint8_t STATUS_FLAG_CONNECTING = 11; ///< Modem is activating and connecting the first packet data bearer. Subsequent bearer activations when another bearer is already active do not cause this state to be entered
	static constexpr uint8_t STATUS_FLAG_CONNECTED = 12; ///< One or more packet data bearers is active and connected
	static constexpr uint8_t FAILURE_REASON_NONE = 0; ///< No error
	static constexpr uint8_t FAILURE_REASON_UNKNOWN = 1; ///< Error state is unknown
	static constexpr uint8_t FAILURE_REASON_SIM_MISSING = 2; ///< SIM is required for the modem but missing
	static constexpr uint8_t FAILURE_REASON_SIM_ERROR = 3; ///< SIM is available, but not usable for connection
	static constexpr uint8_t CELLULAR_NETWORK_RADIO_TYPE_NONE = 0; ///< None
	static constexpr uint8_t CELLULAR_NETWORK_RADIO_TYPE_GSM = 1; ///< GSM
	static constexpr uint8_t CELLULAR_NETWORK_RADIO_TYPE_CDMA = 2; ///< CDMA
	static constexpr uint8_t CELLULAR_NETWORK_RADIO_TYPE_WCDMA = 3; ///< WCDMA
	static constexpr uint8_t CELLULAR_NETWORK_RADIO_TYPE_LTE = 4; ///< LTE
#endif
};

PX4_MESSAGES_END

#ifndef __cplusplus
#define CELLULAR_STATUS_STATUS_FLAG_UNKNOWN 0
#define CELLULAR_STATUS_STATUS_FLAG_FAILED 1
#define CELLULAR_STATUS_STATUS_FLAG_INITIALIZING 2
#define CELLULAR_STATUS_STATUS_FLAG_LOCKED 3
#define CELLULAR_STATUS_STATUS_FLAG_DISABLED 4
#define CELLULAR_STATUS_STATUS_FLAG_DISABLING 5
#define CELLULAR_STATUS_STATUS_FLAG_ENABLING 6
#define CELLULAR_STATUS_STATUS_FLAG_ENABLED 7
#define CELLULAR_STATUS_STATUS_FLAG_SEARCHING 8
#define CELLULAR_STATUS_STATUS_FLAG_REGISTERED 9
#define CELLULAR_STATUS_STATUS_FLAG_DISCONNECTING 10
#define CELLULAR_STATUS_STATUS_FLAG_CONNECTING 11
#define CELLULAR_STATUS_STATUS_FLAG_CONNECTED 12
#define CELLULAR_STATUS_FAILURE_REASON_NONE 0
#define CELLULAR_STATUS_FAILURE_REASON_UNKNOWN 1
#define CELLULAR_STATUS_FAILURE_REASON_SIM_MISSING 2
#define CELLULAR_STATUS_FAILURE_REASON_SIM_ERROR 3
#define CELLULAR_STATUS_CELLULAR_NETWORK_RADIO_TYPE_NONE 0
#define CELLULAR_STATUS_CELLULAR_NETWORK_RADIO_TYPE_GSM 1
#define CELLULAR_STATUS_CELLULAR_NETWORK_RADIO_TYPE_CDMA 2
#define CELLULAR_STATUS_CELLULAR_NETWORK_RADIO_TYPE_WCDMA 3
#define CELLULAR_STATUS_CELLULAR_NETWORK_RADIO_TYPE_LTE 4
#endif

#define PX4_FIELDS_cellular_status "cellular_status:uint64_t timestamp;uint32_t link_tx_rate;uint32_t link_rx_rate;float band_frequency;uint32_t channel_number;float rx_level;float tx_level;float rx_quality;float sinr;uint16_t mcc;uint16_t mnc;uint16_t lac;uint8_t status;uint8_t failure_reason;uint8_t type;uint8_t quality;uint8_t id;char[9] cell_tower_id;uint8_t band_number;uint8_t[3] _padding0;"

PX4_TOPIC(cellular_status, cellular_status_s, 64, 4130587169u, PX4_FIELDS_cellular_status)
