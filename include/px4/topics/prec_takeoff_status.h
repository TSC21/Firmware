// Generated from msg/PrecTakeoffStatus.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct prec_takeoff_status_s {
	uint64_t timestamp; ///< [us] Time since system start
	uint8_t state; ///< [@enum PREC_TAKEOFF_STATE] Current precision-takeoff state
	bool setpoint_adjusted; ///< True after a valid target adjusted the horizontal setpoint
	uint8_t _padding0[6];
#ifdef __cplusplus

	static constexpr uint8_t PREC_TAKEOFF_STATE_STOPPED = 0; ///< Not active
	static constexpr uint8_t PREC_TAKEOFF_STATE_ONGOING = 1; ///< Takeoff active; the estimator may still be acquiring the target
	static constexpr uint8_t PREC_TAKEOFF_STATE_DONE = 2; ///< Takeoff altitude reached
#endif
};

PX4_MESSAGES_END

#ifndef __cplusplus
#define PREC_TAKEOFF_STATUS_PREC_TAKEOFF_STATE_STOPPED 0
#define PREC_TAKEOFF_STATUS_PREC_TAKEOFF_STATE_ONGOING 1
#define PREC_TAKEOFF_STATUS_PREC_TAKEOFF_STATE_DONE 2
#endif

#define PX4_FIELDS_prec_takeoff_status "prec_takeoff_status:uint64_t timestamp;uint8_t state;bool setpoint_adjusted;uint8_t[6] _padding0;"

PX4_TOPIC(prec_takeoff_status, prec_takeoff_status_s, 16, 943260799u, PX4_FIELDS_prec_takeoff_status)
