// Generated from msg/FailsafeFlags.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct failsafe_flags_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	uint32_t mode_req_angular_velocity;
	uint32_t mode_req_attitude;
	uint32_t mode_req_local_alt;
	uint32_t mode_req_local_position;
	uint32_t mode_req_local_position_relaxed;
	uint32_t mode_req_global_position;
	uint32_t mode_req_global_position_relaxed;
	uint32_t mode_req_mission;
	uint32_t mode_req_offboard_signal;
	uint32_t mode_req_home_position;
	uint32_t mode_req_wind_and_flight_time_compliance; ///< if set, mode cannot be entered if wind or flight time limit exceeded
	uint32_t mode_req_prevent_arming; ///< if set, cannot arm while in this mode
	uint32_t mode_req_manual_control;
	uint32_t mode_req_other; ///< other requirements, not covered above (external modes, RTL_TYPE 5 without a rally point)
	uint32_t mode_not_supported; ///< if set, mode is not supported by the current vehicle architecture
	bool angular_velocity_invalid; ///< Angular velocity invalid
	bool attitude_invalid; ///< Attitude invalid
	bool local_altitude_invalid; ///< Local altitude invalid
	bool local_position_invalid; ///< Local position estimate invalid
	bool local_position_invalid_relaxed; ///< Local position with reduced accuracy requirements invalid (e.g. flying with optical flow)
	bool local_velocity_invalid; ///< Local velocity estimate invalid
	bool global_position_invalid; ///< Global position estimate invalid
	bool global_position_invalid_relaxed; ///< Global position estimate invalid with relaxed accuracy requirements
	bool auto_mission_missing; ///< No mission available
	bool offboard_control_signal_lost; ///< Offboard signal lost
	bool home_position_invalid; ///< No home position available
	bool manual_control_signal_lost; ///< Manual control (RC) signal lost
	bool gcs_connection_lost; ///< GCS connection lost
	uint8_t battery_warning; ///< Battery warning level (see BatteryStatus.msg)
	bool battery_low_remaining_time; ///< Low battery based on remaining flight time
	bool battery_unhealthy; ///< Battery unhealthy
	bool fd_critical_failure; ///< Critical failure (attitude limit exceeded, rate tracking failure, or external ATS)
	bool fd_esc_arming_failure; ///< ESC failed to arm
	bool fd_imbalanced_prop; ///< Imbalanced propeller detected
	bool fd_motor_failure; ///< Motor failure
	bool fd_motor_stuck_failure; ///< Motor-stuck failure during spool-up
	bool fd_alt_loss; ///< Uncommanded altitude loss (rotary-wing, altitude-controlled flight)
	bool gf_emer_breach; ///< Emergency geofence breached (one or multiple)
	bool gf_cont_breach; ///< Contingency geofence breached (one or multiple)
	bool mission_failure; ///< Mission failure
	bool vtol_fixed_wing_system_failure; ///< vehicle in fixed-wing system failure failsafe mode (after quad-chute)
	bool wind_limit_exceeded; ///< Wind limit exceeded
	bool flight_time_limit_exceeded; ///< Maximum flight time exceeded
	bool position_accuracy_low; ///< Position estimate has dropped below threshold, but is currently still declared valid
	bool navigator_failure; ///< Navigator failed to execute a mode
	bool parachute_unhealthy; ///< Parachute system missing or unhealthy
	bool traffic_avoidance_unhealthy; ///< Traffic avoidance (ADS-B/FLARM) system missing or unhealthy
	bool remote_id_unhealthy; ///< Remote ID (Open Drone ID) system missing or unhealthy
	bool gnss_lost; ///< Fewer GNSS receivers are healthy than required, or two receivers report inconsistent positions
	uint8_t _padding0[2];
};

PX4_MESSAGES_END

#define PX4_FIELDS_failsafe_flags "failsafe_flags:uint64_t timestamp;uint32_t mode_req_angular_velocity;uint32_t mode_req_attitude;uint32_t mode_req_local_alt;uint32_t mode_req_local_position;uint32_t mode_req_local_position_relaxed;uint32_t mode_req_global_position;uint32_t mode_req_global_position_relaxed;uint32_t mode_req_mission;uint32_t mode_req_offboard_signal;uint32_t mode_req_home_position;uint32_t mode_req_wind_and_flight_time_compliance;uint32_t mode_req_prevent_arming;uint32_t mode_req_manual_control;uint32_t mode_req_other;uint32_t mode_not_supported;bool angular_velocity_invalid;bool attitude_invalid;bool local_altitude_invalid;bool local_position_invalid;bool local_position_invalid_relaxed;bool local_velocity_invalid;bool global_position_invalid;bool global_position_invalid_relaxed;bool auto_mission_missing;bool offboard_control_signal_lost;bool home_position_invalid;bool manual_control_signal_lost;bool gcs_connection_lost;uint8_t battery_warning;bool battery_low_remaining_time;bool battery_unhealthy;bool fd_critical_failure;bool fd_esc_arming_failure;bool fd_imbalanced_prop;bool fd_motor_failure;bool fd_motor_stuck_failure;bool fd_alt_loss;bool gf_emer_breach;bool gf_cont_breach;bool mission_failure;bool vtol_fixed_wing_system_failure;bool wind_limit_exceeded;bool flight_time_limit_exceeded;bool position_accuracy_low;bool navigator_failure;bool parachute_unhealthy;bool traffic_avoidance_unhealthy;bool remote_id_unhealthy;bool gnss_lost;uint8_t[2] _padding0;"

PX4_TOPIC(failsafe_flags, failsafe_flags_s, 104, 3872566312u, PX4_FIELDS_failsafe_flags)
