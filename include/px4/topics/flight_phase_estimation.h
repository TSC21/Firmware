// Generated from msg/FlightPhaseEstimation.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct flight_phase_estimation_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	uint8_t flight_phase; ///< Estimate of current flight phase
	uint8_t _padding0[7];
#ifdef __cplusplus

	static constexpr uint8_t FLIGHT_PHASE_UNKNOWN = 0; ///< vehicle flight phase is unknown
	static constexpr uint8_t FLIGHT_PHASE_LEVEL = 1; ///< Vehicle is in level flight
	static constexpr uint8_t FLIGHT_PHASE_DESCEND = 2; ///< vehicle is in descend
	static constexpr uint8_t FLIGHT_PHASE_CLIMB = 3; ///< vehicle is climbing
#endif
};

PX4_MESSAGES_END

#ifndef __cplusplus
#define FLIGHT_PHASE_ESTIMATION_FLIGHT_PHASE_UNKNOWN 0
#define FLIGHT_PHASE_ESTIMATION_FLIGHT_PHASE_LEVEL 1
#define FLIGHT_PHASE_ESTIMATION_FLIGHT_PHASE_DESCEND 2
#define FLIGHT_PHASE_ESTIMATION_FLIGHT_PHASE_CLIMB 3
#endif

#define PX4_FIELDS_flight_phase_estimation "flight_phase_estimation:uint64_t timestamp;uint8_t flight_phase;uint8_t[7] _padding0;"

PX4_TOPIC(flight_phase_estimation, flight_phase_estimation_s, 16, 3621667637u, PX4_FIELDS_flight_phase_estimation)
