// Generated from msg/PrecLandStatus.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct prec_land_status_s {
	uint64_t timestamp; ///< [us] Time since system start
	uint8_t state; ///< [@enum PREC_LAND_STATE] Current precision-landing state
	uint8_t _padding0[7];
#ifdef __cplusplus

	static constexpr uint8_t PREC_LAND_STATE_STOPPED = 0; ///< Task not active (inactivated or never started)
	static constexpr uint8_t PREC_LAND_STATE_START = 1; ///< Task just activated, initial setup
	static constexpr uint8_t PREC_LAND_STATE_HORIZONTAL = 2; ///< Positioning over landing target while maintaining altitude
	static constexpr uint8_t PREC_LAND_STATE_DESCEND = 3; ///< Descending while staying over the target
	static constexpr uint8_t PREC_LAND_STATE_FINAL = 4; ///< Final landing approach (continues even without target in sight)
	static constexpr uint8_t PREC_LAND_STATE_SEARCH = 5; ///< Searching for the landing target
	static constexpr uint8_t PREC_LAND_STATE_FALLBACK = 6; ///< Fallback landing method (no precision)
	static constexpr uint8_t PREC_LAND_STATE_DONE = 7; ///< Precision landing finished
#endif
};

PX4_MESSAGES_END

#ifndef __cplusplus
#define PREC_LAND_STATUS_PREC_LAND_STATE_STOPPED 0
#define PREC_LAND_STATUS_PREC_LAND_STATE_START 1
#define PREC_LAND_STATUS_PREC_LAND_STATE_HORIZONTAL 2
#define PREC_LAND_STATUS_PREC_LAND_STATE_DESCEND 3
#define PREC_LAND_STATUS_PREC_LAND_STATE_FINAL 4
#define PREC_LAND_STATUS_PREC_LAND_STATE_SEARCH 5
#define PREC_LAND_STATUS_PREC_LAND_STATE_FALLBACK 6
#define PREC_LAND_STATUS_PREC_LAND_STATE_DONE 7
#endif

#define PX4_FIELDS_prec_land_status "prec_land_status:uint64_t timestamp;uint8_t state;uint8_t[7] _padding0;"

PX4_TOPIC(prec_land_status, prec_land_status_s, 16, 3140710582u, PX4_FIELDS_prec_land_status)
