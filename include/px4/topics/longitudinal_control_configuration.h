// Generated from msg/versioned/LongitudinalControlConfiguration.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct longitudinal_control_configuration_s {
	uint64_t timestamp; ///< [us] Time since system start
	float pitch_min; ///< [rad] [@range -pi/2, pi/2] Minimum absolute pitch angle setpoint. Defaults to FW_P_LIM_MIN if NAN.
	float pitch_max; ///< [rad] [@range -pi/2, pi/2] Maximum absolute pitch angle setpoint. Defaults to FW_P_LIM_MAX if NAN.
	float throttle_min; ///< [norm] [@range 0,1] Defaults to FW_THR_MIN if NAN.
	float throttle_max; ///< [norm] [@range 0,1] Defaults to FW_THR_MAX if NAN.
	float climb_rate_target; ///< [m/s] Target climbrate to change altitude. Defaults to FW_T_CLMB_R_SP if NAN. Not used if height_rate is directly set in FixedWingLongitudinalSetpoint.
	float sink_rate_target; ///< [m/s] Target sinkrate to change altitude. Defaults to FW_T_SINK_R_SP if NAN. Not used if height_rate is directly set in FixedWingLongitudinalSetpoint.
	float speed_weight; ///< [-] [@range 0,2] 0=pitch controls altitude only, 2=pitch controls airspeed only
	bool enforce_low_height_condition; ///< If true, the altitude controller is configured with an alternative timeconstant for tighter altitude tracking
	bool disable_underspeed_protection; ///< If true, underspeed handling is disabled in the altitude controller
	uint8_t _padding0[2];
#ifdef __cplusplus

	static constexpr uint32_t MESSAGE_VERSION = 0;
#endif
};

PX4_MESSAGES_END

#ifndef __cplusplus
#define LONGITUDINAL_CONTROL_CONFIGURATION_MESSAGE_VERSION 0
#endif

#define PX4_FIELDS_longitudinal_control_configuration "longitudinal_control_configuration:uint64_t timestamp;float pitch_min;float pitch_max;float throttle_min;float throttle_max;float climb_rate_target;float sink_rate_target;float speed_weight;bool enforce_low_height_condition;bool disable_underspeed_protection;uint8_t[2] _padding0;"

PX4_TOPIC(longitudinal_control_configuration, longitudinal_control_configuration_s, 40, 2053617963u, PX4_FIELDS_longitudinal_control_configuration)
