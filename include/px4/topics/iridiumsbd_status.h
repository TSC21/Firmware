// Generated from msg/IridiumsbdStatus.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct iridiumsbd_status_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	uint64_t last_at_ok_timestamp; ///< timestamp of the last "OK" received after the "AT" command
	uint16_t tx_buf_write_index; ///< current size of the tx buffer
	uint16_t rx_buf_read_index; ///< the rx buffer is parsed up to that index
	uint16_t rx_buf_end_index; ///< current size of the rx buffer
	uint16_t failed_sbd_sessions; ///< number of failed sbd sessions
	uint16_t successful_sbd_sessions; ///< number of successful sbd sessions
	uint16_t num_tx_buf_reset; ///< number of times the tx buffer was reset
	uint8_t signal_quality; ///< current signal quality, 0 is no signal, 5 the best
	uint8_t state; ///< current state of the driver, see the satcom_state of IridiumSBD.h for the definition
	bool ring_pending; ///< indicates if a ring call is pending
	bool tx_buf_write_pending; ///< indicates if a tx buffer write is pending
	bool tx_session_pending; ///< indicates if a tx session is pending
	bool rx_read_pending; ///< indicates if a rx read is pending
	bool rx_session_pending; ///< indicates if a rx session is pending
	uint8_t _padding0[5];
};

PX4_MESSAGES_END

#define PX4_FIELDS_iridiumsbd_status "iridiumsbd_status:uint64_t timestamp;uint64_t last_at_ok_timestamp;uint16_t tx_buf_write_index;uint16_t rx_buf_read_index;uint16_t rx_buf_end_index;uint16_t failed_sbd_sessions;uint16_t successful_sbd_sessions;uint16_t num_tx_buf_reset;uint8_t signal_quality;uint8_t state;bool ring_pending;bool tx_buf_write_pending;bool tx_session_pending;bool rx_read_pending;bool rx_session_pending;uint8_t[5] _padding0;"

PX4_TOPIC(iridiumsbd_status, iridiumsbd_status_s, 40, 3656281519u, PX4_FIELDS_iridiumsbd_status)
