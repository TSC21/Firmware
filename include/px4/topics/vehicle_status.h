// Generated from msg/versioned/VehicleStatus.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct vehicle_status_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	uint64_t armed_time; ///< Arming timestamp (microseconds)
	uint64_t takeoff_time; ///< Takeoff timestamp (microseconds)
	uint64_t nav_state_timestamp; ///< time when current nav_state activated
	uint32_t valid_nav_states_mask; ///< Bitmask for all valid nav_state values
	uint32_t can_set_nav_states_mask; ///< Bitmask for all modes that a user can select
	uint32_t system_id; ///< system id, contains MAVLink's system ID field
	uint8_t arming_state;
	uint8_t latest_arming_reason;
	uint8_t latest_disarming_reason;
	uint8_t nav_state_user_intention; ///< Mode that the user selected (might be different from nav_state in a failsafe situation)
	uint8_t nav_state; ///< Currently active mode
	uint8_t executor_in_charge; ///< Current mode executor in charge (0=Autopilot)
	uint8_t nav_state_display; ///< User-visible nav state sent via MAVLink (executor state if active, otherwise nav_state)
	bool accepts_offboard_setpoints; ///< True if the current mode accepts offboard trajectory setpoints via MAVLink
	uint8_t hil_state;
	uint8_t vehicle_type;
	bool failsafe; ///< true if system is in failsafe state (e.g. Return, Hover, Terminate, ...)
	bool failsafe_and_user_took_over; ///< true if system is in failsafe state but the user took over control
	uint8_t failsafe_defer_state; ///< one of FAILSAFE_DEFER_STATE_*
	bool gcs_connection_lost; ///< datalink to GCS lost
	uint8_t gcs_connection_lost_counter; ///< counts unique GCS connection lost events
	bool high_latency_data_link_lost; ///< Set to true if the high latency data link (eg. RockBlock Iridium 9603 telemetry module) is lost
	bool is_vtol; ///< True if the system is VTOL capable
	bool is_vtol_tailsitter; ///< True if the system performs a 90° pitch down rotation during transition from MC to FW
	bool in_transition_mode; ///< True if VTOL is doing a transition
	bool in_transition_to_fw; ///< True if VTOL is doing a transition from MC to FW
	uint8_t system_type; ///< system type, contains mavlink MAV_TYPE
	uint8_t component_id; ///< subsystem / component id, contains MAVLink's component ID field
	bool safety_button_available; ///< Set to true if a safety button is connected
	bool safety_off; ///< Set to true if safety is off
	bool power_input_valid; ///< set if input power is valid
	bool usb_connected; ///< set to true (never cleared) once telemetry received from usb link
	bool open_drone_id_system_present;
	bool open_drone_id_system_healthy;
	bool parachute_system_present;
	bool parachute_system_healthy;
	bool traffic_avoidance_system_present;
	bool rc_calibration_in_progress;
	bool calibration_enabled;
	bool pre_flight_checks_pass; ///< true if all checks necessary to arm pass
	uint8_t _padding0[2];
#ifdef __cplusplus

	static constexpr uint32_t MESSAGE_VERSION = 5;
	static constexpr uint8_t ARMING_STATE_DISARMED = 1;
	static constexpr uint8_t ARMING_STATE_ARMED = 2;
	static constexpr uint8_t ARM_DISARM_REASON_STICK_GESTURE = 1;
	static constexpr uint8_t ARM_DISARM_REASON_RC_SWITCH = 2;
	static constexpr uint8_t ARM_DISARM_REASON_COMMAND_INTERNAL = 3;
	static constexpr uint8_t ARM_DISARM_REASON_COMMAND_EXTERNAL = 4;
	static constexpr uint8_t ARM_DISARM_REASON_MISSION_START = 5;
	static constexpr uint8_t ARM_DISARM_REASON_LANDING = 6;
	static constexpr uint8_t ARM_DISARM_REASON_PREFLIGHT_INACTION = 7;
	static constexpr uint8_t ARM_DISARM_REASON_KILL_SWITCH = 8;
	static constexpr uint8_t ARM_DISARM_REASON_RC_BUTTON = 13;
	static constexpr uint8_t ARM_DISARM_REASON_FAILSAFE = 14;
	static constexpr uint8_t NAVIGATION_STATE_MANUAL = 0; ///< Manual mode
	static constexpr uint8_t NAVIGATION_STATE_ALTCTL = 1; ///< Altitude control mode
	static constexpr uint8_t NAVIGATION_STATE_POSCTL = 2; ///< Position control mode
	static constexpr uint8_t NAVIGATION_STATE_AUTO_MISSION = 3; ///< Auto mission mode
	static constexpr uint8_t NAVIGATION_STATE_AUTO_LOITER = 4; ///< Auto loiter mode
	static constexpr uint8_t NAVIGATION_STATE_AUTO_RTL = 5; ///< Return mode
	static constexpr uint8_t NAVIGATION_STATE_POSITION_SLOW = 6;
	static constexpr uint8_t NAVIGATION_STATE_GUIDED_COURSE = 7; ///< Guided Course mode (FW: maintain course/alt/speed)
	static constexpr uint8_t NAVIGATION_STATE_ALTITUDE_CRUISE = 8; ///< Altitude with Cruise mode
	static constexpr uint8_t NAVIGATION_STATE_MANUAL_PARKING = 9; ///< Manual Parking mode
	static constexpr uint8_t NAVIGATION_STATE_ACRO = 10; ///< Acro mode
	static constexpr uint8_t NAVIGATION_STATE_FREE2 = 11;
	static constexpr uint8_t NAVIGATION_STATE_DESCEND = 12; ///< Descend mode (no position control)
	static constexpr uint8_t NAVIGATION_STATE_TERMINATION = 13; ///< Termination mode
	static constexpr uint8_t NAVIGATION_STATE_OFFBOARD = 14;
	static constexpr uint8_t NAVIGATION_STATE_STAB = 15; ///< Stabilized mode
	static constexpr uint8_t NAVIGATION_STATE_FREE1 = 16;
	static constexpr uint8_t NAVIGATION_STATE_AUTO_TAKEOFF = 17; ///< Takeoff
	static constexpr uint8_t NAVIGATION_STATE_AUTO_LAND = 18; ///< Land
	static constexpr uint8_t NAVIGATION_STATE_AUTO_FOLLOW_TARGET = 19; ///< Auto Follow
	static constexpr uint8_t NAVIGATION_STATE_AUTO_PRECLAND = 20; ///< Precision land with landing target
	static constexpr uint8_t NAVIGATION_STATE_ORBIT = 21; ///< Orbit in a circle
	static constexpr uint8_t NAVIGATION_STATE_AUTO_VTOL_TAKEOFF = 22; ///< Takeoff, transition, establish loiter
	static constexpr uint8_t NAVIGATION_STATE_EXTERNAL1 = 23;
	static constexpr uint8_t NAVIGATION_STATE_EXTERNAL2 = 24;
	static constexpr uint8_t NAVIGATION_STATE_EXTERNAL3 = 25;
	static constexpr uint8_t NAVIGATION_STATE_EXTERNAL4 = 26;
	static constexpr uint8_t NAVIGATION_STATE_EXTERNAL5 = 27;
	static constexpr uint8_t NAVIGATION_STATE_EXTERNAL6 = 28;
	static constexpr uint8_t NAVIGATION_STATE_EXTERNAL7 = 29;
	static constexpr uint8_t NAVIGATION_STATE_EXTERNAL8 = 30;
	static constexpr uint8_t NAVIGATION_STATE_MAX = 31;
	static constexpr uint8_t HIL_STATE_OFF = 0;
	static constexpr uint8_t HIL_STATE_ON = 1;
	static constexpr uint8_t VEHICLE_TYPE_UNSPECIFIED = 0;
	static constexpr uint8_t VEHICLE_TYPE_ROTARY_WING = 1;
	static constexpr uint8_t VEHICLE_TYPE_FIXED_WING = 2;
	static constexpr uint8_t VEHICLE_TYPE_ROVER = 3;
	static constexpr uint8_t FAILSAFE_DEFER_STATE_DISABLED = 0;
	static constexpr uint8_t FAILSAFE_DEFER_STATE_ENABLED = 1;
	static constexpr uint8_t FAILSAFE_DEFER_STATE_WOULD_FAILSAFE = 2; ///< Failsafes deferred, but would trigger a failsafe
#endif
};

PX4_MESSAGES_END

#ifndef __cplusplus
#define VEHICLE_STATUS_MESSAGE_VERSION 5
#define VEHICLE_STATUS_ARMING_STATE_DISARMED 1
#define VEHICLE_STATUS_ARMING_STATE_ARMED 2
#define VEHICLE_STATUS_ARM_DISARM_REASON_STICK_GESTURE 1
#define VEHICLE_STATUS_ARM_DISARM_REASON_RC_SWITCH 2
#define VEHICLE_STATUS_ARM_DISARM_REASON_COMMAND_INTERNAL 3
#define VEHICLE_STATUS_ARM_DISARM_REASON_COMMAND_EXTERNAL 4
#define VEHICLE_STATUS_ARM_DISARM_REASON_MISSION_START 5
#define VEHICLE_STATUS_ARM_DISARM_REASON_LANDING 6
#define VEHICLE_STATUS_ARM_DISARM_REASON_PREFLIGHT_INACTION 7
#define VEHICLE_STATUS_ARM_DISARM_REASON_KILL_SWITCH 8
#define VEHICLE_STATUS_ARM_DISARM_REASON_RC_BUTTON 13
#define VEHICLE_STATUS_ARM_DISARM_REASON_FAILSAFE 14
#define VEHICLE_STATUS_NAVIGATION_STATE_MANUAL 0
#define VEHICLE_STATUS_NAVIGATION_STATE_ALTCTL 1
#define VEHICLE_STATUS_NAVIGATION_STATE_POSCTL 2
#define VEHICLE_STATUS_NAVIGATION_STATE_AUTO_MISSION 3
#define VEHICLE_STATUS_NAVIGATION_STATE_AUTO_LOITER 4
#define VEHICLE_STATUS_NAVIGATION_STATE_AUTO_RTL 5
#define VEHICLE_STATUS_NAVIGATION_STATE_POSITION_SLOW 6
#define VEHICLE_STATUS_NAVIGATION_STATE_GUIDED_COURSE 7
#define VEHICLE_STATUS_NAVIGATION_STATE_ALTITUDE_CRUISE 8
#define VEHICLE_STATUS_NAVIGATION_STATE_MANUAL_PARKING 9
#define VEHICLE_STATUS_NAVIGATION_STATE_ACRO 10
#define VEHICLE_STATUS_NAVIGATION_STATE_FREE2 11
#define VEHICLE_STATUS_NAVIGATION_STATE_DESCEND 12
#define VEHICLE_STATUS_NAVIGATION_STATE_TERMINATION 13
#define VEHICLE_STATUS_NAVIGATION_STATE_OFFBOARD 14
#define VEHICLE_STATUS_NAVIGATION_STATE_STAB 15
#define VEHICLE_STATUS_NAVIGATION_STATE_FREE1 16
#define VEHICLE_STATUS_NAVIGATION_STATE_AUTO_TAKEOFF 17
#define VEHICLE_STATUS_NAVIGATION_STATE_AUTO_LAND 18
#define VEHICLE_STATUS_NAVIGATION_STATE_AUTO_FOLLOW_TARGET 19
#define VEHICLE_STATUS_NAVIGATION_STATE_AUTO_PRECLAND 20
#define VEHICLE_STATUS_NAVIGATION_STATE_ORBIT 21
#define VEHICLE_STATUS_NAVIGATION_STATE_AUTO_VTOL_TAKEOFF 22
#define VEHICLE_STATUS_NAVIGATION_STATE_EXTERNAL1 23
#define VEHICLE_STATUS_NAVIGATION_STATE_EXTERNAL2 24
#define VEHICLE_STATUS_NAVIGATION_STATE_EXTERNAL3 25
#define VEHICLE_STATUS_NAVIGATION_STATE_EXTERNAL4 26
#define VEHICLE_STATUS_NAVIGATION_STATE_EXTERNAL5 27
#define VEHICLE_STATUS_NAVIGATION_STATE_EXTERNAL6 28
#define VEHICLE_STATUS_NAVIGATION_STATE_EXTERNAL7 29
#define VEHICLE_STATUS_NAVIGATION_STATE_EXTERNAL8 30
#define VEHICLE_STATUS_NAVIGATION_STATE_MAX 31
#define VEHICLE_STATUS_HIL_STATE_OFF 0
#define VEHICLE_STATUS_HIL_STATE_ON 1
#define VEHICLE_STATUS_VEHICLE_TYPE_UNSPECIFIED 0
#define VEHICLE_STATUS_VEHICLE_TYPE_ROTARY_WING 1
#define VEHICLE_STATUS_VEHICLE_TYPE_FIXED_WING 2
#define VEHICLE_STATUS_VEHICLE_TYPE_ROVER 3
#define VEHICLE_STATUS_FAILSAFE_DEFER_STATE_DISABLED 0
#define VEHICLE_STATUS_FAILSAFE_DEFER_STATE_ENABLED 1
#define VEHICLE_STATUS_FAILSAFE_DEFER_STATE_WOULD_FAILSAFE 2
#endif

#define PX4_FIELDS_vehicle_status "vehicle_status:uint64_t timestamp;uint64_t armed_time;uint64_t takeoff_time;uint64_t nav_state_timestamp;uint32_t valid_nav_states_mask;uint32_t can_set_nav_states_mask;uint32_t system_id;uint8_t arming_state;uint8_t latest_arming_reason;uint8_t latest_disarming_reason;uint8_t nav_state_user_intention;uint8_t nav_state;uint8_t executor_in_charge;uint8_t nav_state_display;bool accepts_offboard_setpoints;uint8_t hil_state;uint8_t vehicle_type;bool failsafe;bool failsafe_and_user_took_over;uint8_t failsafe_defer_state;bool gcs_connection_lost;uint8_t gcs_connection_lost_counter;bool high_latency_data_link_lost;bool is_vtol;bool is_vtol_tailsitter;bool in_transition_mode;bool in_transition_to_fw;uint8_t system_type;uint8_t component_id;bool safety_button_available;bool safety_off;bool power_input_valid;bool usb_connected;bool open_drone_id_system_present;bool open_drone_id_system_healthy;bool parachute_system_present;bool parachute_system_healthy;bool traffic_avoidance_system_present;bool rc_calibration_in_progress;bool calibration_enabled;bool pre_flight_checks_pass;uint8_t[2] _padding0;"

PX4_TOPIC(vehicle_status, vehicle_status_s, 80, 1530357914u, PX4_FIELDS_vehicle_status)
