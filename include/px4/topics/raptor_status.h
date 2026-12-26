// Generated from msg/versioned/RaptorStatus.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct raptor_status_s {
	uint64_t timestamp; ///< [us] Time since system start
	uint64_t timestamp_sample; ///< [us] Sampling timestamp of the data this control response is based on
	uint32_t timestamp_last_vehicle_angular_velocity; ///< [us] Timestamp of the last received vehicle_angular_velocity message
	uint32_t timestamp_last_vehicle_local_position; ///< [us] Timestamp of the last received vehicle_local_position message
	uint32_t timestamp_last_vehicle_attitude; ///< [us] Timestamp of the last received vehicle_attitude message
	uint32_t timestamp_last_trajectory_setpoint; ///< [us] Timestamp of the last received trajectory_setpoint message
	float control_interval; ///< [s] Time interval between control updates
	float trajectory_setpoint_dt_mean; ///< [us] The average trajectory setpoint arrival time interval (since Raptor mode activation within NUM_TRAJECTORY_SETPOINT_DTS received trajectory_setpoint messages)
	float trajectory_setpoint_dt_max; ///< [us] The max trajectory setpoint arrival time interval (since Raptor mode activation and within NUM_TRAJECTORY_SETPOINT_DTS received trajectory_setpoint messages)
	float trajectory_setpoint_dt_max_since_activation; ///< [us] The max trajectory setpoint arrival time interval (since Raptor mode activation)
	float internal_reference_position[3]; ///< [m] [@frame FLU] Internal reference position
	float internal_reference_linear_velocity[3]; ///< [m/s] [@frame FLU] Internal reference linear velocity
	bool subscription_update_angular_velocity; ///< [bool] Flag signalling if the vehicle_angular_velocity was updated
	bool subscription_update_local_position; ///< [bool] Flag signalling if the vehicle_local_position was updated
	bool subscription_update_attitude; ///< [bool] Flag signalling if the vehicle_attitude was updated
	bool subscription_update_trajectory_setpoint; ///< [bool] Flag signalling if the trajectory_setpoint was updated
	bool subscription_update_vehicle_status; ///< [bool] Flag signalling if the vehicle_status was updated
	uint8_t exit_reason; ///< [enum] Exit reason identifier. Representing conditions that lead to the Raptor policy not being executed
	bool vehicle_angular_velocity_stale; ///< [bool] True if vehicle_angular_velocity data is considered stale (exceeded timeout)
	bool vehicle_local_position_stale; ///< [bool] True if vehicle_local_position data is considered stale (exceeded timeout)
	bool vehicle_attitude_stale; ///< [bool] True if vehicle_attitude data is considered stale (exceeded timeout)
	bool trajectory_setpoint_stale; ///< [bool] True if trajectory_setpoint data is considered stale (exceeded timeout)
	bool active; ///< [bool] True if the Raptor policy is currently active (publishing actuator_motors)
	uint8_t substep; ///< [-] The policy is trained at a fixed frequency (e.g. 100 Hz) but we might want to use it for control at higher frequencies (e.g. 400 Hz), which leads to a number of intermediate steps before the actual policy state is advanced (in this case 4 = 400 Hz / 100 Hz). This field provides the current substep (e.g. 0-3).
	uint8_t _padding0[4];
#ifdef __cplusplus

	static constexpr uint32_t MESSAGE_VERSION = 0;
	static constexpr uint8_t EXIT_REASON_NONE = 0; ///< No exit reason => Raptor control step was executed (actuator_motors should have been published)
	static constexpr uint8_t EXIT_REASON_NO_ANGULAR_VELOCITY_UPDATE = 1; ///< We synchronize the control onto the input observation with the highest update frequency, which is vehicle_angular_velocity. If there was no update, we do not need to execute the policy again
	static constexpr uint8_t EXIT_REASON_NOT_ALL_OBSERVATIONS_SET = 2; ///< We can not execute the policy if not all observations are available
	static constexpr uint8_t EXIT_REASON_ANGULAR_VELOCITY_STALE = 3; ///< If OBSERVATION_TIMEOUT_ANGULAR_VELOCITY is exceeded, we treat the vehicle_angular_velocity as stale and can not run the policy
	static constexpr uint8_t EXIT_REASON_LOCAL_POSITION_STALE = 4; ///< If OBSERVATION_TIMEOUT_LOCAL_POSITION is exceeded, we treat the vehicle_local_position as stale and can not run the policy
	static constexpr uint8_t EXIT_REASON_ATTITUDE_STALE = 5; ///< If OBSERVATION_TIMEOUT_ATTITUDE is exceeded, we treat the vehicle_attitude as stale and can not run the policy
	static constexpr uint8_t EXIT_REASON_EXECUTOR_STATUS_SOURCE_NOT_CONTROL = 6; ///< The executor that runs the policy can run in oversampling mode, where it decides if the policy should be ran based on the timestamp and not based on fixed synchronization onto the vehicle_angular_velocity. In this case the executor can decide to skip running the policy if the interval is too small, in which case this flag is set.
#endif
};

PX4_MESSAGES_END

#ifndef __cplusplus
#define RAPTOR_STATUS_MESSAGE_VERSION 0
#define RAPTOR_STATUS_EXIT_REASON_NONE 0
#define RAPTOR_STATUS_EXIT_REASON_NO_ANGULAR_VELOCITY_UPDATE 1
#define RAPTOR_STATUS_EXIT_REASON_NOT_ALL_OBSERVATIONS_SET 2
#define RAPTOR_STATUS_EXIT_REASON_ANGULAR_VELOCITY_STALE 3
#define RAPTOR_STATUS_EXIT_REASON_LOCAL_POSITION_STALE 4
#define RAPTOR_STATUS_EXIT_REASON_ATTITUDE_STALE 5
#define RAPTOR_STATUS_EXIT_REASON_EXECUTOR_STATUS_SOURCE_NOT_CONTROL 6
#endif

#define PX4_FIELDS_raptor_status "raptor_status:uint64_t timestamp;uint64_t timestamp_sample;uint32_t timestamp_last_vehicle_angular_velocity;uint32_t timestamp_last_vehicle_local_position;uint32_t timestamp_last_vehicle_attitude;uint32_t timestamp_last_trajectory_setpoint;float control_interval;float trajectory_setpoint_dt_mean;float trajectory_setpoint_dt_max;float trajectory_setpoint_dt_max_since_activation;float[3] internal_reference_position;float[3] internal_reference_linear_velocity;bool subscription_update_angular_velocity;bool subscription_update_local_position;bool subscription_update_attitude;bool subscription_update_trajectory_setpoint;bool subscription_update_vehicle_status;uint8_t exit_reason;bool vehicle_angular_velocity_stale;bool vehicle_local_position_stale;bool vehicle_attitude_stale;bool trajectory_setpoint_stale;bool active;uint8_t substep;uint8_t[4] _padding0;"

PX4_TOPIC(raptor_status, raptor_status_s, 88, 1734492021u, PX4_FIELDS_raptor_status)
