// Generated from msg/Px4ioStatus.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct px4io_status_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	float voltage_v; ///< Servo rail voltage in volts
	float rssi_v; ///< RSSI pin voltage in volts
	uint16_t free_memory_bytes;
	uint16_t pwm[8];
	uint16_t pwm_disarmed[8];
	uint16_t pwm_failsafe[8];
	uint16_t pwm_rate_hz[8];
	uint16_t raw_inputs[18];
	bool status_arm_sync;
	bool status_failsafe;
	bool status_fmu_initialized;
	bool status_fmu_ok;
	bool status_init_ok;
	bool status_outputs_armed;
	bool status_raw_pwm;
	bool status_rc_ok;
	bool status_rc_dsm;
	bool status_rc_ppm;
	bool status_rc_sbus;
	bool status_rc_st24;
	bool status_rc_sumd;
	bool status_safety_button_event; ///< px4io safety button was pressed for longer than 1 second
	bool alarm_pwm_error;
	bool alarm_rc_lost;
	bool arming_failsafe_custom;
	bool arming_fmu_armed;
	bool arming_fmu_prearmed;
	bool arming_termination;
	bool arming_io_arm_ok;
	bool arming_lockdown;
	bool arming_termination_failsafe;
	uint8_t _padding0[3];
};

PX4_MESSAGES_END

#define PX4_FIELDS_px4io_status "px4io_status:uint64_t timestamp;float voltage_v;float rssi_v;uint16_t free_memory_bytes;uint16_t[8] pwm;uint16_t[8] pwm_disarmed;uint16_t[8] pwm_failsafe;uint16_t[8] pwm_rate_hz;uint16_t[18] raw_inputs;bool status_arm_sync;bool status_failsafe;bool status_fmu_initialized;bool status_fmu_ok;bool status_init_ok;bool status_outputs_armed;bool status_raw_pwm;bool status_rc_ok;bool status_rc_dsm;bool status_rc_ppm;bool status_rc_sbus;bool status_rc_st24;bool status_rc_sumd;bool status_safety_button_event;bool alarm_pwm_error;bool alarm_rc_lost;bool arming_failsafe_custom;bool arming_fmu_armed;bool arming_fmu_prearmed;bool arming_termination;bool arming_io_arm_ok;bool arming_lockdown;bool arming_termination_failsafe;uint8_t[3] _padding0;"

PX4_TOPIC(px4io_status, px4io_status_s, 144, 4130582961u, PX4_FIELDS_px4io_status)
