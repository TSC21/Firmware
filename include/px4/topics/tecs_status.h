// Generated from msg/TecsStatus.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct tecs_status_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	float altitude_sp; ///< Altitude setpoint AMSL [m]
	float altitude_reference; ///< Altitude setpoint reference AMSL [m]
	float altitude_time_constant; ///< Time constant of the altitude tracker [s]
	float height_rate_reference; ///< Height rate setpoint reference [m/s]
	float height_rate_direct; ///< Direct height rate setpoint from velocity reference generator [m/s]
	float height_rate_setpoint; ///< Height rate setpoint [m/s]
	float height_rate; ///< Height rate [m/s]
	float equivalent_airspeed_sp; ///< Equivalent airspeed setpoint [m/s]
	float true_airspeed_sp; ///< True airspeed setpoint [m/s]
	float true_airspeed_filtered; ///< True airspeed filtered [m/s]
	float true_airspeed_derivative_sp; ///< True airspeed derivative setpoint [m/s^2]
	float true_airspeed_derivative; ///< True airspeed derivative [m/s^2]
	float true_airspeed_derivative_raw; ///< True airspeed derivative raw [m/s^2]
	float total_energy_rate_sp; ///< Total energy rate setpoint [m^2/s^3]
	float total_energy_rate; ///< Total energy rate estimate [m^2/s^3]
	float total_energy_balance_rate_sp; ///< Energy balance rate setpoint [m^2/s^3]
	float total_energy_balance_rate; ///< Energy balance rate estimate [m^2/s^3]
	float throttle_integ; ///< Throttle integrator value [-]
	float pitch_integ; ///< Pitch integrator value [rad], a correction added to the pitch setpoint rather than a pitch angle
	float throttle_sp; ///< Current throttle setpoint [-]
	float pitch_sp_rad; ///< Current pitch setpoint [rad], absolute: angle of the fixed-wing body x-axis above the horizon, FW_PSP_OFF included
	float throttle_trim; ///< estimated throttle value [0,1] required to fly level at equivalent_airspeed_sp in the current atmospheric conditions
	float underspeed_ratio; ///< 0: no underspeed, 1: maximal underspeed. Controller takes measures to avoid stall proportional to ratio if >0.
	float fast_descend_ratio; ///< value indicating if fast descend mode is enabled with ramp up and ramp down [0-1]
	float weight_ratio; ///< [-] Ratio of estimated vehicle weight to WEIGHT_BASE. Accounts for burned fuel if fuel-based weight compensation is enabled.
	uint8_t _padding0[4];
};

PX4_MESSAGES_END

#define PX4_FIELDS_tecs_status "tecs_status:uint64_t timestamp;float altitude_sp;float altitude_reference;float altitude_time_constant;float height_rate_reference;float height_rate_direct;float height_rate_setpoint;float height_rate;float equivalent_airspeed_sp;float true_airspeed_sp;float true_airspeed_filtered;float true_airspeed_derivative_sp;float true_airspeed_derivative;float true_airspeed_derivative_raw;float total_energy_rate_sp;float total_energy_rate;float total_energy_balance_rate_sp;float total_energy_balance_rate;float throttle_integ;float pitch_integ;float throttle_sp;float pitch_sp_rad;float throttle_trim;float underspeed_ratio;float fast_descend_ratio;float weight_ratio;uint8_t[4] _padding0;"

PX4_TOPIC(tecs_status, tecs_status_s, 112, 1906489490u, PX4_FIELDS_tecs_status)
