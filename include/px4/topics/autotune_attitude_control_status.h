// Generated from msg/AutotuneAttitudeControlStatus.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct autotune_attitude_control_status_s {
	uint64_t timestamp; ///< [us] Time since system start
	float coeff[5]; ///< [-] Coefficients of the identified discrete-time model
	float coeff_var[5]; ///< [-] Coefficients' variance of the identified discrete-time model
	float fitness; ///< [-] Fitness of the parameter estimate
	float innov; ///< [rad/s] Innovation (residual error between model and measured output)
	float dt_model; ///< [s] Model sample time used for identification
	float kc; ///< [-] Proportional rate-loop gain (ideal form)
	float ki; ///< [-] Integral rate-loop gain (ideal form)
	float kd; ///< [-] Derivative rate-loop gain (ideal form)
	float kff; ///< [-] Feedforward rate-loop gain
	float att_p; ///< [-] Proportional attitude gain
	float rate_sp[3]; ///< [rad/s] Rate setpoint commanded to the attitude controller.
	float u_filt; ///< [-] Filtered input signal (normalized torque setpoint) used in system identification.
	float y_filt; ///< [rad/s] Filtered output signal (angular velocity) used in system identification.
	uint8_t state; ///< [@enum STATE] Current state of the autotune procedure.
	uint8_t _padding0[3];
#ifdef __cplusplus

	static constexpr uint8_t STATE_IDLE = 0; ///< Idle (not running)
	static constexpr uint8_t STATE_INIT = 1; ///< Initialize filters and setup
	static constexpr uint8_t STATE_ROLL_AMPLITUDE_DETECTION = 2; ///< FW only: determine required excitation amplitude (roll)
	static constexpr uint8_t STATE_ROLL = 3; ///< Roll-axis excitation and model identification
	static constexpr uint8_t STATE_ROLL_PAUSE = 4; ///< Pause to return to level flight
	static constexpr uint8_t STATE_PITCH_AMPLITUDE_DETECTION = 5; ///< FW only: determine required excitation amplitude (pitch)
	static constexpr uint8_t STATE_PITCH = 6; ///< Pitch-axis excitation and model identification
	static constexpr uint8_t STATE_PITCH_PAUSE = 7; ///< Pause to return to level flight
	static constexpr uint8_t STATE_YAW_AMPLITUDE_DETECTION = 8; ///< FW only: determine required excitation amplitude (yaw)
	static constexpr uint8_t STATE_YAW = 9; ///< Yaw-axis excitation and model identification
	static constexpr uint8_t STATE_YAW_PAUSE = 10; ///< Pause to return to level flight
	static constexpr uint8_t STATE_VERIFICATION = 11; ///< Verify model and candidate gains
	static constexpr uint8_t STATE_APPLY = 12; ///< Apply gains
	static constexpr uint8_t STATE_TEST = 13; ///< Test gains in closed-loop
	static constexpr uint8_t STATE_COMPLETE = 14; ///< Tuning completed successfully
	static constexpr uint8_t STATE_FAIL = 15; ///< Tuning failed (model invalid or controller unstable)
	static constexpr uint8_t STATE_WAIT_FOR_DISARM = 16; ///< Waiting for disarm before finalizing
#endif
};

PX4_MESSAGES_END

#ifndef __cplusplus
#define AUTOTUNE_ATTITUDE_CONTROL_STATUS_STATE_IDLE 0
#define AUTOTUNE_ATTITUDE_CONTROL_STATUS_STATE_INIT 1
#define AUTOTUNE_ATTITUDE_CONTROL_STATUS_STATE_ROLL_AMPLITUDE_DETECTION 2
#define AUTOTUNE_ATTITUDE_CONTROL_STATUS_STATE_ROLL 3
#define AUTOTUNE_ATTITUDE_CONTROL_STATUS_STATE_ROLL_PAUSE 4
#define AUTOTUNE_ATTITUDE_CONTROL_STATUS_STATE_PITCH_AMPLITUDE_DETECTION 5
#define AUTOTUNE_ATTITUDE_CONTROL_STATUS_STATE_PITCH 6
#define AUTOTUNE_ATTITUDE_CONTROL_STATUS_STATE_PITCH_PAUSE 7
#define AUTOTUNE_ATTITUDE_CONTROL_STATUS_STATE_YAW_AMPLITUDE_DETECTION 8
#define AUTOTUNE_ATTITUDE_CONTROL_STATUS_STATE_YAW 9
#define AUTOTUNE_ATTITUDE_CONTROL_STATUS_STATE_YAW_PAUSE 10
#define AUTOTUNE_ATTITUDE_CONTROL_STATUS_STATE_VERIFICATION 11
#define AUTOTUNE_ATTITUDE_CONTROL_STATUS_STATE_APPLY 12
#define AUTOTUNE_ATTITUDE_CONTROL_STATUS_STATE_TEST 13
#define AUTOTUNE_ATTITUDE_CONTROL_STATUS_STATE_COMPLETE 14
#define AUTOTUNE_ATTITUDE_CONTROL_STATUS_STATE_FAIL 15
#define AUTOTUNE_ATTITUDE_CONTROL_STATUS_STATE_WAIT_FOR_DISARM 16
#endif

#define PX4_FIELDS_autotune_attitude_control_status "autotune_attitude_control_status:uint64_t timestamp;float[5] coeff;float[5] coeff_var;float fitness;float innov;float dt_model;float kc;float ki;float kd;float kff;float att_p;float[3] rate_sp;float u_filt;float y_filt;uint8_t state;uint8_t[3] _padding0;"

PX4_TOPIC(autotune_attitude_control_status, autotune_attitude_control_status_s, 104, 547843550u, PX4_FIELDS_autotune_attitude_control_status)
