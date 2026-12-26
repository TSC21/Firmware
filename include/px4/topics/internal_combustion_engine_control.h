// Generated from msg/InternalCombustionEngineControl.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct internal_combustion_engine_control_s {
	uint64_t timestamp; ///< [us] Time since system start
	float throttle_control; ///< [norm] [@range 0, 1] [@invalid NaN Stops the engine: output goes to its disarmed value] Throttle actuator setpoint, rate limited by `ICE_THR_SLEW`. 0 is closed throttle
	float choke_control; ///< [norm] [@range 0, 1] Choke actuator setpoint, 1 is fully closed
	float starter_engine_control; ///< [norm] [@range 0, 1] (Electric) starter motor setpoint
	bool ignition_on; ///< Activate/deactivate the ignition (spark plug)
	bool user_request_motor_on; ///< User intent for the engine to be running, from the source selected by `ICE_ON_SOURCE`
	uint8_t _padding0[2];
};

PX4_MESSAGES_END

#define PX4_FIELDS_internal_combustion_engine_control "internal_combustion_engine_control:uint64_t timestamp;float throttle_control;float choke_control;float starter_engine_control;bool ignition_on;bool user_request_motor_on;uint8_t[2] _padding0;"

PX4_TOPIC(internal_combustion_engine_control, internal_combustion_engine_control_s, 24, 3357100560u, PX4_FIELDS_internal_combustion_engine_control)
