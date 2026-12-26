// Generated from PX4's event definitions
#pragma once

#include <px4/event.h>

namespace px4
{
namespace event
{

/// Calibration progress: {2}% (proto_ver, progress, calibration_type, required_sides)
inline constexpr Event<uint8_t, int8_t, uint16_t, uint8_t> cal_progress{1100u, "Calibration progress: {2}%"};
/// Orientation detected: {1} (orientation, action)
inline constexpr Event<uint8_t, uint8_t> cal_orientation_detected{1101u, "Orientation detected: {1}"};
/// Orientation Complete: {1}, next step: {2} (orientation, action)
inline constexpr Event<uint8_t, uint8_t> cal_orientation_done{1102u, "Orientation Complete: {1}, next step: {2}"};
/// Calibration Complete: {1} (result)
inline constexpr Event<uint8_t> cal_done{1103u, "Calibration Complete: {1}"};
/// Navigation error: No valid global position estimate (modes, health_component_index)
inline constexpr Event<uint32_t, uint8_t> check_modes_global_pos{26788467u, "Navigation error: No valid global position estimate"};
/// GPS PDOP too high (modes, health_component_index)
inline constexpr Event<uint32_t, uint8_t> check_estimator_gps_pdop_too_high{26976193u, "GPS PDOP too high"};
/// No valid attitude estimate (modes, health_component_index)
inline constexpr Event<uint32_t, uint8_t> check_modes_attitude{27227279u, "No valid attitude estimate"};
/// GPS Horizontal Position Error too high (modes, health_component_index)
inline constexpr Event<uint32_t, uint8_t> check_estimator_gps_hor_pos_err_too_high{17826492u, "GPS Horizontal Position Error too high"};
/// GPS Speed Accuracy too low (modes, health_component_index)
inline constexpr Event<uint32_t, uint8_t> check_estimator_gps_speed_acc_too_low{27455887u, "GPS Speed Accuracy too low"};
/// Position estimate has low accuracy (modes, health_component_index)
inline constexpr Event<uint32_t, uint8_t> check_estimator_low_position_accuracy{27737349u, "Position estimate has low accuracy"};
/// Missing FMU SD Card (modes, health_component_index)
inline constexpr Event<uint32_t, uint8_t> check_missing_fmu_sdcard{27773549u, "Missing FMU SD Card"};
/// Arming check summary event (chunk_idx, error, warning, can_arm, can_run)
inline constexpr Event<uint8_t, uint32_t, uint32_t, uint32_t, uint32_t> commander_arming_check_summary{27825120u, "Arming check summary event"};
/// Emergency battery level (modes, health_component_index)
inline constexpr Event<uint32_t, uint8_t> check_battery_emergency{28121863u, "Emergency battery level"};
/// Wind speed is above limit ({3:.1m/s}) (modes, health_component_index, arg0)
inline constexpr Event<uint32_t, uint8_t, float> check_wind_too_high{28190816u, "Wind speed is above limit ({3:.1m/s})"};
/// No offboard signal (modes, health_component_index)
inline constexpr Event<uint32_t, uint8_t> check_modes_offboard_signal_lost{28241790u, "No offboard signal"};
/// GPS Vertical Position Drift too high (modes, health_component_index)
inline constexpr Event<uint32_t, uint8_t> check_estimator_gps_vert_pos_drift_too_high{28274646u, "GPS Vertical Position Drift too high"};
/// Global position estimate required (modes, health_component_index)
inline constexpr Event<uint32_t, uint8_t> check_system_no_global_pos{29053220u, "Global position estimate required"};
/// GPS fix too low (modes, health_component_index)
inline constexpr Event<uint32_t, uint8_t> check_estimator_gps_fix_too_low{29146769u, "GPS fix too low"};
/// Geofence Return action requires valid home (modes, health_component_index)
inline constexpr Event<uint32_t, uint8_t> check_gf_no_home{16901501u, "Geofence Return action requires valid home"};
/// Navigation error: No valid altitude estimate (modes, health_component_index)
inline constexpr Event<uint32_t, uint8_t> check_modes_local_alt{29467116u, "Navigation error: No valid altitude estimate"};
/// Offboard requires local velocity (modes, health_component_index)
inline constexpr Event<uint32_t, uint8_t> check_modes_offboard_no_local_velocity{29489462u, "Offboard requires local velocity"};
/// Flight termination active (modes, health_component_index)
inline constexpr Event<uint32_t, uint8_t> check_system_flight_term_active{29532170u, "Flight termination active"};
/// GPS jamming detected (modes, health_component_index)
inline constexpr Event<uint32_t, uint8_t> check_estimator_gps_jamming_critical{29557505u, "GPS jamming detected"};
/// Mission cannot be completed (modes, health_component_index)
inline constexpr Event<uint32_t, uint8_t> check_mission_failure{29582859u, "Mission cannot be completed"};
/// Not enough GPS Satellites (modes, health_component_index)
inline constexpr Event<uint32_t, uint8_t> check_estimator_gps_num_sats_too_low{29871674u, "Not enough GPS Satellites"};
/// Rate tracking failure detected (modes, health_component_index)
inline constexpr Event<uint32_t, uint8_t> check_failure_detector_rate{30041052u, "Rate tracking failure detected"};
/// Gyro {3} uncalibrated (modes, health_component_index, arg0)
inline constexpr Event<uint32_t, uint8_t, uint8_t> check_gyro_not_calibrated{18103665u, "Gyro {3} uncalibrated"};
/// No heading reference (modes, health_component_index)
inline constexpr Event<uint32_t, uint8_t> check_estimator_heading_no_source{30203637u, "No heading reference"};
/// Mode not supported (modes, health_component_index)
inline constexpr Event<uint32_t, uint8_t> check_modes_not_supported{30273339u, "Mode not supported"};
/// Vehicle is in transition state (modes, health_component_index)
inline constexpr Event<uint32_t, uint8_t> check_system_vtol_in_transition{30305359u, "Vehicle is in transition state"};
/// Contingency geofence breach: approaching or outside the fence (modes, health_component_index)
inline constexpr Event<uint32_t, uint8_t> check_gf_cont_breach_custom_gf{30451044u, "Contingency geofence breach: approaching or outside the fence"};
/// Offboard requires local position (modes, health_component_index)
inline constexpr Event<uint32_t, uint8_t> check_modes_offboard_no_local_position{30456230u, "Offboard requires local position"};
/// Navigation error: No valid position estimate (modes, health_component_index)
inline constexpr Event<uint32_t, uint8_t> check_modes_local_pos{30612409u, "Navigation error: No valid position estimate"};
/// Emergency geofence breach: exceeding maximum altitude above Home (modes, health_component_index)
inline constexpr Event<uint32_t, uint8_t> check_gf_violation_max_alt{30700832u, "Emergency geofence breach: exceeding maximum altitude above Home"};
/// Vehicle is not in multicopter mode (modes, health_component_index)
inline constexpr Event<uint32_t, uint8_t> check_system_vtol_in_fw_mode{30977863u, "Vehicle is not in multicopter mode"};
/// Emergency geofence breach: outside the fence (modes, health_component_index)
inline constexpr Event<uint32_t, uint8_t> check_gf_violation_custom_gf{16920235u, "Emergency geofence breach: outside the fence"};
/// Maximum flight time reached (modes, health_component_index)
inline constexpr Event<uint32_t, uint8_t> check_flight_time_limit{31421834u, "Maximum flight time reached"};
/// Mode is not registered (modes, health_component_index)
inline constexpr Event<uint32_t, uint8_t> check_external_modes_unavailable{31525953u, "Mode is not registered"};
/// GPS signal jammed (modes, health_component_index)
inline constexpr Event<uint32_t, uint8_t> check_estimator_gps_jammed{31772664u, "GPS signal jammed"};
/// VTOL fixed-wing system failure detected. Verify reason for failure, and reboot the vehicle once confirmed safe (modes, health_component_index)
inline constexpr Event<uint32_t, uint8_t> check_vtol_fixed_wing_system_failure{31958015u, "VTOL fixed-wing system failure detected. Verify reason for failure, and reboot the vehicle once confirmed safe"};
/// Strong magnetic interference (modes, health_component_index, arg0, arg1, arg2, arg3)
inline constexpr Event<uint32_t, uint8_t, float, float, float, float> check_estimator_mag_interference{32490591u, "Strong magnetic interference"};
/// Battery {3}: charge unknown (modes, health_component_index, arg0)
inline constexpr Event<uint32_t, uint8_t, uint8_t> check_battery_charge_unknown{18389715u, "Battery {3}: charge unknown"};
/// Landing gear switch set in UP position (modes, health_component_index)
inline constexpr Event<uint32_t, uint8_t> check_man_control_landing_gear_up{32935756u, "Landing gear switch set in UP position"};
/// Offboard requires attitude estimate (modes, health_component_index)
inline constexpr Event<uint32_t, uint8_t> check_modes_offboard_no_attitude{33043131u, "Offboard requires attitude estimate"};
/// Attitude failure detected (modes, health_component_index)
inline constexpr Event<uint32_t, uint8_t> check_failure_detector_tilt{33124893u, "Attitude failure detected"};
/// Heading estimate invalid (modes, health_component_index)
inline constexpr Event<uint32_t, uint8_t> check_estimator_heading_not_stable{33420013u, "Heading estimate invalid"};
/// Compass {3} uncalibrated (modes, health_component_index, arg0)
inline constexpr Event<uint32_t, uint8_t, uint8_t> check_mag_not_calibrated{33493753u, "Compass {3} uncalibrated"};
/// Airspeed too high (modes, health_component_index, arg0, arg1)
inline constexpr Event<uint32_t, uint8_t, float, float> check_airspeed_too_high{18580211u, "Airspeed too high"};
/// Mode not suitable for vehicle arming (modes, health_component_index)
inline constexpr Event<uint32_t, uint8_t> check_modes_cannot_takeoff{18648929u, "Mode not suitable for vehicle arming"};
/// RTL_TYPE 7 unavailable (modes, health_component_index)
inline constexpr Event<uint32_t, uint8_t> check_rtl_type_7_unavailable{18669788u, "RTL_TYPE 7 unavailable"};
/// RC calibration for channel {3} invalid: TRIM greater than MAX ({4} greater than {5}) (modes, health_component_index, arg0, arg1, arg2)
inline constexpr Event<uint32_t, uint8_t, uint8_t, int16_t, int16_t> check_rc_trim_too_high{18694246u, "RC calibration for channel {3} invalid: TRIM greater than MAX ({4} greater than {5})"};
/// Poor GPS Quality (modes, health_component_index)
inline constexpr Event<uint32_t, uint8_t> check_estimator_gps_generic{18865335u, "Poor GPS Quality"};
/// GPS position inconsistent with velocity (modes, health_component_index)
inline constexpr Event<uint32_t, uint8_t> check_estimator_gps_hkin{18939488u, "GPS position inconsistent with velocity"};
/// Remaining flight time low (modes, health_component_index)
inline constexpr Event<uint32_t, uint8_t> check_battery_rem_flight_time_low{19005802u, "Remaining flight time low"};
/// Power redundancy not met (modes, health_component_index, arg0, arg1)
inline constexpr Event<uint32_t, uint8_t, uint8_t, uint8_t> check_avionics_power_redundancy{19007080u, "Power redundancy not met"};
/// Gyro {3} inconsistent (modes, health_component_index, arg0, arg1, arg2)
inline constexpr Event<uint32_t, uint8_t, uint8_t, float, float> check_imu_gyro_inconsistent{19259057u, "Gyro {3} inconsistent"};
/// Critical battery (modes, health_component_index)
inline constexpr Event<uint32_t, uint8_t> check_battery_critical{19404811u, "Critical battery"};
/// UAVCAN firmware update in progress (modes, health_component_index)
inline constexpr Event<uint32_t, uint8_t> check_system_uavcan_fw_update_pending{19511294u, "UAVCAN firmware update in progress"};
/// Press safety button first (modes, health_component_index)
inline constexpr Event<uint32_t, uint8_t> check_system_safety_button{17054001u, "Press safety button first"};
/// Accel {3} inconsistent (modes, health_component_index, arg0, arg1, arg2)
inline constexpr Event<uint32_t, uint8_t, uint8_t, float, float> check_imu_accel_inconsistent{19838260u, "Accel {3} inconsistent"};
/// Stopping compass use (modes, health_component_index)
inline constexpr Event<uint32_t, uint8_t> check_estimator_mag_fault{20380425u, "Stopping compass use"};
/// High Accelerometer Bias (modes, health_component_index, arg0, arg1, arg2, arg3)
inline constexpr Event<uint32_t, uint8_t, uint8_t, float, float, float> check_estimator_high_accel_bias{20390844u, "High Accelerometer Bias"};
/// No valid mission available (modes, health_component_index)
inline constexpr Event<uint32_t, uint8_t> check_modes_mission{17154777u, "No valid mission available"};
/// Emergency geofence breach: exceeding maximum distance to Home (modes, health_component_index)
inline constexpr Event<uint32_t, uint8_t> check_gf_violation_max_hor_dist{20842799u, "Emergency geofence breach: exceeding maximum distance to Home"};
/// Failure triggered by external system (modes, health_component_index)
inline constexpr Event<uint32_t, uint8_t> check_failure_detector_ext{21039037u, "Failure triggered by external system"};
/// Waiting for ESCs to initialize (modes, health_component_index)
inline constexpr Event<uint32_t, uint8_t> check_escs_initializing{21208734u, "Waiting for ESCs to initialize"};
/// No manual control input (modes, health_component_index)
inline constexpr Event<uint32_t, uint8_t> check_modes_manual_control{17231145u, "No manual control input"};
/// Altitude failure detected (modes, health_component_index)
inline constexpr Event<uint32_t, uint8_t> check_failure_detector_alt{21326245u, "Altitude failure detected"};
/// No rally point configured (modes, health_component_index)
inline constexpr Event<uint32_t, uint8_t> check_rally_point_missing{21331954u, "No rally point configured"};
/// Mode stopped sending setpoints (modes, health_component_index)
inline constexpr Event<uint32_t, uint8_t> check_external_modes_setpoint_timeout{21540591u, "Mode stopped sending setpoints"};
/// GPS Horizontal Speed Drift too high (modes, health_component_index)
inline constexpr Event<uint32_t, uint8_t> check_estimator_gps_hor_speed_drift_too_high{21752443u, "GPS Horizontal Speed Drift too high"};
/// Low battery (modes, health_component_index)
inline constexpr Event<uint32_t, uint8_t> check_battery_low{21826980u, "Low battery"};
/// GPS Vertical Position Error too high (modes, health_component_index)
inline constexpr Event<uint32_t, uint8_t> check_estimator_gps_vert_pos_err_too_high{17293278u, "GPS Vertical Position Error too high"};
/// Compass inconsistent by {3} degrees (modes, health_component_index, arg0)
inline constexpr Event<uint32_t, uint8_t, int16_t> check_mag_consistency{22050956u, "Compass inconsistent by {3} degrees"};
/// Accelerometer {3} uncalibrated (modes, health_component_index, arg0)
inline constexpr Event<uint32_t, uint8_t, uint8_t> check_accel_not_calibrated{22222072u, "Accelerometer {3} uncalibrated"};
/// Vehicle arm authorization denied (modes, health_component_index)
inline constexpr Event<uint32_t, uint8_t> check_system_arm_auth_failed{22481569u, "Vehicle arm authorization denied"};
/// GPS Horizontal Position Drift too high (modes, health_component_index)
inline constexpr Event<uint32_t, uint8_t> check_estimator_gps_hor_pos_drift_too_high{22494412u, "GPS Horizontal Position Drift too high"};
/// Waiting for compass (found {3}, required: {4}) (modes, health_component_index, arg0, arg1)
inline constexpr Event<uint32_t, uint8_t, uint8_t, uint8_t> check_mag_sys_has_mag_missing{22720449u, "Waiting for compass (found {3}, required: {4})"};
/// Waiting for estimator to initialize (modes, health_component_index)
inline constexpr Event<uint32_t, uint8_t> check_estimator_missing_data{22831554u, "Waiting for estimator to initialize"};
/// Estimator fault due to Compass {3} (modes, health_component_index, arg0)
inline constexpr Event<uint32_t, uint8_t, uint8_t> check_mag_fault{23035260u, "Estimator fault due to Compass {3}"};
/// Home position required (modes, health_component_index)
inline constexpr Event<uint32_t, uint8_t> check_system_no_home_pos{23268580u, "Home position required"};
/// GPS Vertical Speed Drift too high (modes, health_component_index)
inline constexpr Event<uint32_t, uint8_t> check_estimator_gps_vert_speed_drift_too_high{23335473u, "GPS Vertical Speed Drift too high"};
/// No connection to the ground control station (modes, health_component_index)
inline constexpr Event<uint32_t, uint8_t> check_rc_dl_no_dllink{23579003u, "No connection to the ground control station"};
/// Contingency geofence breach: approaching the maximum distance to Home (modes, health_component_index)
inline constexpr Event<uint32_t, uint8_t> check_gf_cont_breach_max_hor_dist{23625130u, "Contingency geofence breach: approaching the maximum distance to Home"};
/// RC calibration for channel {3} invalid: MIN less than {4} (modes, health_component_index, arg0, arg1)
inline constexpr Event<uint32_t, uint8_t, uint8_t, uint16_t> check_rc_min_too_small{23756917u, "RC calibration for channel {3} invalid: MIN less than {4}"};
/// Air conflict detected (modes, health_component_index)
inline constexpr Event<uint32_t, uint8_t> check_daa_conflict{24389245u, "Air conflict detected"};
/// USB connected (modes, health_component_index)
inline constexpr Event<uint32_t, uint8_t> check_system_usb_connected{24439368u, "USB connected"};
/// Battery {3}: charge unknown, set BAT{3}_N_CELLS (modes, health_component_index, arg0)
inline constexpr Event<uint32_t, uint8_t, uint8_t> check_battery_cell_count_unknown{24573639u, "Battery {3}: charge unknown, set BAT{3}_N_CELLS"};
/// RC calibration for channel {3} invalid: MAX greater than {4} (modes, health_component_index, arg0, arg1)
inline constexpr Event<uint32_t, uint8_t, uint8_t, uint16_t> check_rc_max_too_high{24624528u, "RC calibration for channel {3} invalid: MAX greater than {4}"};
/// Return switch engaged (modes, health_component_index)
inline constexpr Event<uint32_t, uint8_t> check_man_control_rtl_engaged{24661593u, "Return switch engaged"};
/// Home position not set (modes, health_component_index)
inline constexpr Event<uint32_t, uint8_t> check_modes_home_position{16856624u, "Home position not set"};
/// Vehicle is in safety configuration (modes, health_component_index)
inline constexpr Event<uint32_t, uint8_t> check_armable_configuration{24736883u, "Vehicle is in safety configuration"};
/// Turn safety off first (modes, health_component_index)
inline constexpr Event<uint32_t, uint8_t> check_system_safety{17574872u, "Turn safety off first"};
/// Waypoint above maximum height (modes, health_component_index)
inline constexpr Event<uint32_t, uint8_t> check_navigator_failure_hagl{17588137u, "Waypoint above maximum height"};
/// RC calibration for channel {3} invalid: TRIM less than MIN ({4} less than {5}) (modes, health_component_index, arg0, arg1, arg2)
inline constexpr Event<uint32_t, uint8_t, uint8_t, int16_t, int16_t> check_rc_trim_too_small{25272693u, "RC calibration for channel {3} invalid: TRIM less than MIN ({4} less than {5})"};
/// No mission route for Return (modes, health_component_index)
inline constexpr Event<uint32_t, uint8_t> check_rtl_route_unavailable{25435545u, "No mission route for Return"};
/// GPS signal spoofed (modes, health_component_index)
inline constexpr Event<uint32_t, uint8_t> check_estimator_gps_spoofed{25491158u, "GPS signal spoofed"};
/// Horizontal velocity unstable (modes, health_component_index)
inline constexpr Event<uint32_t, uint8_t> check_estimator_hor_vel_not_stable{25679424u, "Horizontal velocity unstable"};
/// Kill switch engaged (modes, health_component_index)
inline constexpr Event<uint32_t, uint8_t> check_man_control_kill_engaged{25855193u, "Kill switch engaged"};
/// Vertical velocity unstable (modes, health_component_index)
inline constexpr Event<uint32_t, uint8_t> check_estimator_vert_vel_not_stable{25948424u, "Vertical velocity unstable"};
/// RC input detected but not calibrated (modes, health_component_index)
inline constexpr Event<uint32_t, uint8_t> check_rc_not_calibrated{25976809u, "RC input detected but not calibrated"};
/// High Gyro Bias (modes, health_component_index, arg0, arg1, arg2, arg3)
inline constexpr Event<uint32_t, uint8_t, uint8_t, float, float, float> check_estimator_high_gyro_bias{26084437u, "High Gyro Bias"};
/// Estimator not using GPS (modes, health_component_index)
inline constexpr Event<uint32_t, uint8_t> check_estimator_gps_not_fusing{26385442u, "Estimator not using GPS"};
/// Height estimate not stable (modes, health_component_index)
inline constexpr Event<uint32_t, uint8_t> check_estimator_hgt_not_stable{26412014u, "Height estimate not stable"};
/// Angular velocity not valid (modes, health_component_index)
inline constexpr Event<uint32_t, uint8_t> check_modes_angular_velocity{26420585u, "Angular velocity not valid"};
/// Horizontal position unstable (modes, health_component_index)
inline constexpr Event<uint32_t, uint8_t> check_estimator_hor_pos_not_stable{26475035u, "Horizontal position unstable"};
/// Mode is unresponsive (modes, health_component_index)
inline constexpr Event<uint32_t, uint8_t> check_external_modes_unresponsive{26592384u, "Mode is unresponsive"};
/// GNSS heading not reliable (modes, health_component_index)
inline constexpr Event<uint32_t, uint8_t> check_estimator_gnss_fault{26743035u, "GNSS heading not reliable"};
/// Error loading settings
inline constexpr Event<> commander_load_param_failed{26821660u, "Error loading settings"};
/// Calibration: Disabling RC input
inline constexpr Event<> commander_calib_rc_off{26849815u, "Calibration: Disabling RC input"};
/// Sensor calibration denied: not supported in SIH mode
inline constexpr Event<> commander_calib_denied_sih{17790266u, "Sensor calibration denied: not supported in SIH mode"};
/// Unsupported base mode
inline constexpr Event<> commander_unsupported_base_mode{26932459u, "Unsupported base mode"};
/// Mission land item could not be read
inline constexpr Event<> rtl_failed_to_read_land_item{26939592u, "Mission land item could not be read"};
/// Return mission landing: climb to {1m_v} AMSL (arg0)
inline constexpr Event<int32_t> rtl_mission_land_climb{27006470u, "Return mission landing: climb to {1m_v} AMSL"};
/// CA_SV_CS{1}_TRIM ({2}) is reset to 0 as PWM CENTER is used (arg0, arg1)
inline constexpr Event<uint8_t, float> control_surfaces_reset_trim{27027236u, "CA_SV_CS{1}_TRIM ({2}) is reset to 0 as PWM CENTER is used"};
/// Invalid configuration for speed control: Neither feed forward (RO_MAX_THR_SPEED) nor feedback (RO_SPEED_P) is setup (arg0, arg1)
inline constexpr Event<float, float> mecanum_vel_control_conf_invalid_speed_control{27161680u, "Invalid configuration for speed control: Neither feed forward (RO_MAX_THR_SPEED) nor feedback (RO_SPEED_P) is setup"};
/// Takeoff airspeed reached, climbout
inline constexpr Event<> runway_takeoff_reached_airspeed{27229571u, "Takeoff airspeed reached, climbout"};
/// Enabling transmitting with IRIDIUM mavlink on instance {1} by command (arg0)
inline constexpr Event<int8_t> mavlink_iridium_enable_cmd{17824892u, "Enabling transmitting with IRIDIUM mavlink on instance {1} by command"};
/// Airspeed sensor failure detected
inline constexpr Event<> airspeed_selector_sensor_failure{27270812u, "Airspeed sensor failure detected"};
/// Switching to mode '{2}' is currently not possible (arg0, arg1)
inline constexpr Event<uint32_t, uint8_t> commander_modeswitch_not_avail{27280279u, "Switching to mode '{2}' is currently not possible"};
/// Vehicle arming denied: throttle not in safe position
inline constexpr Event<> commander_arm_denied_throttle_unsafe{27377418u, "Vehicle arming denied: throttle not in safe position"};
/// SET_POSITION_TARGET_GLOBAL_INT: FORCE is not supported
inline constexpr Event<> mavlink_rcv_sp_target_gl_unsup_force{27435331u, "SET_POSITION_TARGET_GLOBAL_INT: FORCE is not supported"};
/// Onboard controller regained
inline constexpr Event<> commander_onboard_ctrl_regained{27494155u, "Onboard controller regained"};
/// Connection to ground control station lost
inline constexpr Event<> commander_gcs_lost{27571288u, "Connection to ground control station lost"};
/// External mode stopped sending setpoints, falling back to internal
inline constexpr Event<> commander_mode_fallback_internal_setpoints{27594820u, "External mode stopped sending setpoints, falling back to internal"};
/// Enabling transmitting with IRIDIUM mavlink on instance {1} (arg0)
inline constexpr Event<int8_t> mavlink_iridium_enable{27611419u, "Enabling transmitting with IRIDIUM mavlink on instance {1}"};
/// GPS heading not used: set SENS_GNSSn_HDG
inline constexpr Event<> sensors_gnss_heading_unconfigured{27659851u, "GPS heading not used: set SENS_GNSSn_HDG"};
/// SET_POSITION_TARGET_GLOBAL_INT invalid coordinate frame {1} (arg0)
inline constexpr Event<uint8_t> mavlink_rcv_sp_target_gl_invalid_coord{27739955u, "SET_POSITION_TARGET_GLOBAL_INT invalid coordinate frame {1}"};
/// Geofence invalid, doesn't contain Home position
inline constexpr Event<> navigator_geofence_invalid_against_home{27750677u, "Geofence invalid, doesn't contain Home position"};
/// Mission: unable to write to storage
inline constexpr Event<> mavlink_mission_storage_failure{27862437u, "Mission: unable to write to storage"};
/// Connection to mission computer lost
inline constexpr Event<> commander_mission_comp_lost{27900317u, "Connection to mission computer lost"};
/// Invalid configuration: FW_AIRSPD_STALL higher FW_AIRSPD_MIN (arg0, arg1)
inline constexpr Event<float, float> fixedwing_position_control_conf_invalid_stall{17896880u, "Invalid configuration: FW_AIRSPD_STALL higher FW_AIRSPD_MIN"};
/// Local position lost, no GNSS data
inline constexpr Event<> check_estimator_position_lost_gnss_no_data{28008132u, "Local position lost, no GNSS data"};
/// Kill engaged
inline constexpr Event<> commander_kill_sw_engaged{28067779u, "Kill engaged"};
/// Manual control lost: switching to Hold
inline constexpr Event<> commander_rc_loss_hold_no_failsafe{28109205u, "Manual control lost: switching to Hold"};
/// Mission rejected: Mission contains VTOL items but vehicle is not a VTOL
inline constexpr Event<> navigator_mis_vtol_items{28298937u, "Mission rejected: Mission contains VTOL items but vehicle is not a VTOL"};
/// SET_POSITION_TARGET_LOCAL_NED: coordinate frame {1} unsupported (arg0)
inline constexpr Event<uint8_t> mavlink_rcv_sp_target_unsup_coord{28329281u, "SET_POSITION_TARGET_LOCAL_NED: coordinate frame {1} unsupported"};
/// Reduce the glide slope, lower the entrance altitude {1} meters, or increase the landing approach distance {2} meters (arg0, arg1)
inline constexpr Event<uint32_t, uint32_t> navigator_mis_correct_glide_slope{28349477u, "Reduce the glide slope, lower the entrance altitude {1} meters, or increase the landing approach distance {2} meters"};
/// Launch detected: enable motors (no motor delay)
inline constexpr Event<> launch_detection_no_motor_delay{28383290u, "Launch detected: enable motors (no motor delay)"};
/// Mission: Unable to read from storage (arg0)
inline constexpr Event<uint8_t> mavlink_mission_storage_read_failure{28441592u, "Mission: Unable to read from storage"};
/// Waypoint {1} could not be read from storage (arg0)
inline constexpr Event<uint16_t> mission_failed_to_read_wp{28501972u, "Waypoint {1} could not be read from storage"};
/// Calibration denied: not supported in SIH mode
inline constexpr Event<> commander_mag_yaw_calib_denied_sih{28703326u, "Calibration denied: not supported in SIH mode"};
/// Holding at {1:.0m_v} above landing waypoint (arg0)
inline constexpr Event<float> mission_holding_above_landing{28762435u, "Holding at {1:.0m_v} above landing waypoint"};
/// logging: opening log file {1}-{2}-{3}/{4}_{5}_{6}.ulg (arg0, arg1, arg2, arg3, arg4, arg5)
inline constexpr Event<uint16_t, uint8_t, uint8_t, uint8_t, uint8_t, uint8_t> logger_open_file_time{17980399u, "logging: opening log file {1}-{2}-{3}/{4}_{5}_{6}.ulg"};
/// EKF2_MAG_TYPE invalid, resetting to default (arg0)
inline constexpr Event<float> ekf2_mag_type_invalid{28917642u, "EKF2_MAG_TYPE invalid, resetting to default"};
/// Mission rejected: takeoff altitude too low! Minimum: {1:.1m_v} (arg0)
inline constexpr Event<float> navigator_mis_takeoff_too_low{28985965u, "Mission rejected: takeoff altitude too low! Minimum: {1:.1m_v}"};
/// Low battery level, return advised
inline constexpr Event<> commander_failsafe_enter_low_bat{28993875u, "Low battery level, return advised"};
/// Landing target: unsupported coordinate frame {1} (arg0)
inline constexpr Event<uint8_t> mavlink_rcv_lnd_target_unsup_coord{28998310u, "Landing target: unsupported coordinate frame {1}"};
/// Mission rejected: Takeoff or Landing item missing
inline constexpr Event<> navigator_mis_takeoff_or_land_missing{29001630u, "Mission rejected: Takeoff or Landing item missing"};
/// Landing aborted: terrain measurement not found
inline constexpr Event<> fixedwing_position_control_landing_abort_status_terrain_not_found{16899677u, "Landing aborted: terrain measurement not found"};
/// Target altitude higher than max HAGL
inline constexpr Event<> navigator_fail_max_hagl{29083723u, "Target altitude higher than max HAGL"};
/// Primary airspeed sensor not connected, taking last sensor
inline constexpr Event<> airspeed_selector_prim_too_high{29097563u, "Primary airspeed sensor not connected, taking last sensor"};
/// DAA: ignored (arg0, arg1, arg2, arg3)
inline constexpr Event<uint64_t, uint8_t, uint8_t, uint8_t> navigator_traffic_ignore{29176251u, "DAA: ignored"};
/// External mode unregistered, switching to its fallback mode
inline constexpr Event<> commander_mode_fallback_unregistered{29217406u, "External mode unregistered, switching to its fallback mode"};
/// Ready for throw launch
inline constexpr Event<> mc_throw_launch_ready{29241692u, "Ready for throw launch"};
/// Invalid configuration of necessary parameter RO_SPEED_LIM (arg0)
inline constexpr Event<float> ackermann_speed_control_conf_invalid_speed_lim{29249893u, "Invalid configuration of necessary parameter RO_SPEED_LIM"};
/// Mission: Unable to write to storage
inline constexpr Event<> mavlink_mission_storage_write_failure3{29276838u, "Mission: Unable to write to storage"};
/// Mission: Unable to write to storage
inline constexpr Event<> mavlink_mission_storage_write_failure2{29277241u, "Mission: Unable to write to storage"};
/// Remote ID system lost
inline constexpr Event<> commander_remote_id_lost{29398855u, "Remote ID system lost"};
/// Mission rejected: more than one land start commands
inline constexpr Event<> navigator_mis_multiple_land{29545429u, "Mission rejected: more than one land start commands"};
/// Failsafe activated: Autopilot disengaged, switching to {2} (arg0, arg1)
inline constexpr Event<uint32_t, uint8_t> commander_failsafe_enter_autopilot_disengaged{29547634u, "Failsafe activated: Autopilot disengaged, switching to {2}"};
/// SET_POSITION_TARGET_LOCAL_NED: FORCE is not supported
inline constexpr Event<> mavlink_rcv_sp_target_unsup_force{29593171u, "SET_POSITION_TARGET_LOCAL_NED: FORCE is not supported"};
/// Altitude change is outside the contingency geofence
inline constexpr Event<> navigator_course_change_altitude_outside_cont_geofence{29602510u, "Altitude change is outside the contingency geofence"};
/// Releasing parachute at minimum altitude
inline constexpr Event<> fw_mode_manager_parachute_release_floor{29603399u, "Releasing parachute at minimum altitude"};
/// {1} sensor #{2} failure: {3} (arg0, arg1, arg2)
inline constexpr Event<uint8_t, uint8_t, uint16_t> sensor_failover{29671274u, "{1} sensor #{2} failure: {3}"};
/// No terrain altitude, holding {1:.0m} AMSL until it is valid (arg0)
inline constexpr Event<float> fixedwing_position_control_terrain_alt_hold{29723096u, "No terrain altitude, holding {1:.0m} AMSL until it is valid"};
/// Start descending
inline constexpr Event<> fixedwing_position_control_descend{29735099u, "Start descending"};
/// Invalid configuration of necessary parameter RO_YAW_P (arg0)
inline constexpr Event<float> mecanum_att_control_conf_invalid_yaw_p{29764705u, "Invalid configuration of necessary parameter RO_YAW_P"};
/// Terrain altitude valid again, following the terrain
inline constexpr Event<> fixedwing_position_control_terrain_alt_regained{29853874u, "Terrain altitude valid again, following the terrain"};
/// Invalid configuration of necessary parameter RA_WHEEL_BASE (arg0)
inline constexpr Event<float> ackermann_rate_control_conf_invalid_wheel_base{29945469u, "Invalid configuration of necessary parameter RA_WHEEL_BASE"};
/// Altitude change is outside the contingency geofence
inline constexpr Event<> navigator_change_altitude_outside_cont_geofence{30033238u, "Altitude change is outside the contingency geofence"};
/// Failsafe warning: (arg0)
inline constexpr Event<uint32_t> commander_failsafe_enter_generic_warn{30054617u, "Failsafe warning:"};
/// Vehicle arming denied: Resolve system health failures first (arg0)
inline constexpr Event<uint32_t> commander_arm_denied_resolve_failures{16910493u, "Vehicle arming denied: Resolve system health failures first"};
/// Distance between waypoint and gate too close: {1:.3m} (minimum: {2:.3m}) (arg0, arg1)
inline constexpr Event<float, float> navigator_mis_wp_gate_too_close{30155728u, "Distance between waypoint and gate too close: {1:.3m} (minimum: {2:.3m})"};
/// Mode {1} completed, switching to handover mode {2} (arg0, arg1)
inline constexpr Event<uint8_t, uint8_t> commander_mode_handover{18119457u, "Mode {1} completed, switching to handover mode {2}"};
/// Invalid configuration of necessary parameter RO_MAX_THR_SPEED (arg0)
inline constexpr Event<float> ackermann_rate_control_conf_invalid_max_thr_speed{30217843u, "Invalid configuration of necessary parameter RO_MAX_THR_SPEED"};
/// Quad-chute triggered due to loss of altitude during transition
inline constexpr Event<> vtol_att_ctrl_quadchute_trans_alt_err{30248530u, "Quad-chute triggered due to loss of altitude during transition"};
/// Reposition is outside the emergency geofence
inline constexpr Event<> navigator_reposition_outside_geofence{30272452u, "Reposition is outside the emergency geofence"};
/// Traffic avoidance system regained
inline constexpr Event<> commander_traffic_avoidance_regained{18128952u, "Traffic avoidance system regained"};
/// New mission waypoint sequence out of bounds
inline constexpr Event<> mavlink_mission_seq_out_of_bounds{30345769u, "New mission waypoint sequence out of bounds"};
/// Traffic avoidance system lost
inline constexpr Event<> commander_traffic_avoidance_lost{30389309u, "Traffic avoidance system lost"};
/// Takeoff on runway
inline constexpr Event<> fixedwing_position_control_takeoff{18146901u, "Takeoff on runway"};
/// {4}: switching to {2} in {3} seconds (arg0, arg1, arg2, arg3)
inline constexpr Event<uint32_t, uint8_t, uint16_t, uint8_t> commander_failsafe_enter_hold{30481910u, "{4}: switching to {2} in {3} seconds"};
/// Transition to hover mode and descend
inline constexpr Event<> navigator_transition_descend{30721881u, "Transition to hover mode and descend"};
/// Mission rejected: invalid land start
inline constexpr Event<> navigator_mis_invalid_land{30733418u, "Mission rejected: invalid land start"};
/// Descent speed has been constrained by max speed (arg0)
inline constexpr Event<float> mc_pos_ctrl_down_vel_set{30857910u, "Descent speed has been constrained by max speed"};
/// Quad-chute triggered due to external command
inline constexpr Event<> vtol_att_ctrl_quadchute_ext_cmd{18187356u, "Quad-chute triggered due to external command"};
/// EKF2_DELAY_MAX increased to {2}ms, please reboot (arg0, arg1)
inline constexpr Event<float, float> nf_delay_max_too_small{30894701u, "EKF2_DELAY_MAX increased to {2}ms, please reboot"};
/// Manual speed has been constrained by maximum speed (arg0)
inline constexpr Event<float> mc_pos_ctrl_man_vel_set{30930440u, "Manual speed has been constrained by maximum speed"};
/// GCS connection regained
inline constexpr Event<> commander_dl_regained{31011876u, "GCS connection regained"};
/// Return destination invalid, not updating
inline constexpr Event<> rtl_destination_invalid{31015222u, "Return destination invalid, not updating"};
/// Mission sync timeout, aborting transfer
inline constexpr Event<> mavlink_mission_sync_timeout{31217896u, "Mission sync timeout, aborting transfer"};
/// Launch detected: enable motors
inline constexpr Event<> launch_detection_enable_motors{31220739u, "Launch detected: enable motors"};
/// Return: mission route found
inline constexpr Event<> rtl_route_found{31236788u, "Return: mission route found"};
/// Target relative: unsupported coordinate frame {1} (arg0)
inline constexpr Event<uint8_t> mavlink_rcv_target_rel_unsup_coord_frame{31307951u, "Target relative: unsupported coordinate frame {1}"};
/// Landing aborted: terrain estimate timed out
inline constexpr Event<> fixedwing_position_control_landing_abort_status_terrain_timeout{31313036u, "Landing aborted: terrain estimate timed out"};
/// Maximum tilt limit has been constrained to a safe value (arg0)
inline constexpr Event<float> mc_pos_ctrl_tilt_set{31358541u, "Maximum tilt limit has been constrained to a safe value"};
/// Failsafe activated: switching to {2} (arg0, arg1)
inline constexpr Event<uint32_t, uint8_t> commander_failsafe_enter_generic{31382480u, "Failsafe activated: switching to {2}"};
/// GNSS data fusion stopped
inline constexpr Event<> check_estimator_gnss_fusion_stopped{31476391u, "GNSS data fusion stopped"};
/// Reposition is outside the contingency geofence
inline constexpr Event<> navigator_reposition_outside_cont_geofence{31850445u, "Reposition is outside the contingency geofence"};
/// Disabling transmitting with IRIDIUM mavlink on instance {1} (arg0)
inline constexpr Event<int8_t> mavlink_iridium_disable{31875464u, "Disabling transmitting with IRIDIUM mavlink on instance {1}"};
/// Mission rejected: DO_JUMP {1} target reaches a DO_JUMP before a waypoint (arg0)
inline constexpr Event<uint16_t> navigator_mis_jump_no_waypoint{18296983u, "Mission rejected: DO_JUMP {1} target reaches a DO_JUMP before a waypoint"};
/// Landing aborted: unknown criterion
inline constexpr Event<> fixedwing_position_control_landing_abort_status_unknown_criterion{18302763u, "Landing aborted: unknown criterion"};
/// Mission download request ignored, already active
inline constexpr Event<> mavlink_mission_req_ignored{32060428u, "Mission download request ignored, already active"};
/// GNSS data fusion started
inline constexpr Event<> check_estimator_gnss_fusion_started{32069699u, "GNSS data fusion started"};
/// Invalid configuration: Airspeed max \< 5 m/s or min \> 100 m/s (arg0, arg1)
inline constexpr Event<float, float> fixedwing_position_control_conf_invalid_airspeed_bounds{32094647u, "Invalid configuration: Airspeed max \\< 5 m/s or min \\> 100 m/s"};
/// Launch detected: enablecontrol, waiting {1:.1}s until full throttle (arg0)
inline constexpr Event<float> launch_detection_wait_for_throttle{32151083u, "Launch detected: enablecontrol, waiting {1:.1}s until full throttle"};
/// Invalid configuration for speed control: Neither feed forward (RO_MAX_THR_SPEED) nor feedback (RO_SPEED_P) is setup (arg0, arg1)
inline constexpr Event<float, float> differential_speed_control_conf_invalid_speed_control{32215987u, "Invalid configuration for speed control: Neither feed forward (RO_MAX_THR_SPEED) nor feedback (RO_SPEED_P) is setup"};
/// Geofence load failed, fence is not active
inline constexpr Event<> navigator_geofence_load_failed{32220214u, "Geofence load failed, fence is not active"};
/// Accel {1} clipping, not safe to fly! (arg0)
inline constexpr Event<uint8_t> vehicle_imu_accel_clipping{32233829u, "Accel {1} clipping, not safe to fly!"};
/// Autotune axis selection not supported through Mission. Use FW_AT_AXES to set axes for fixed-wing vehicles
inline constexpr Event<> navigator_autotune_unsupported_ax{32276366u, "Autotune axis selection not supported through Mission. Use FW_AT_AXES to set axes for fixed-wing vehicles"};
/// External mode is unresponsive, falling back to internal
inline constexpr Event<> commander_mode_fallback_internal{32313668u, "External mode is unresponsive, falling back to internal"};
/// Executing Mission
inline constexpr Event<> mission_execute{32375217u, "Executing Mission"};
/// Dangerously low battery! Shutting system down
inline constexpr Event<> commander_low_bat_shutdown{32380487u, "Dangerously low battery! Shutting system down"};
/// Wind speed above limit ({1:.1m/s}), landing advised (arg0)
inline constexpr Event<float> check_above_wind_limits_warning{32401730u, "Wind speed above limit ({1:.1m/s}), landing advised"};
/// parameter_rc_channel_index out of bounds
inline constexpr Event<> mavlink_param_rc_chan_out_of_bounds{18346249u, "parameter_rc_channel_index out of bounds"};
/// External mode stopped sending setpoints, switching to its fallback mode
inline constexpr Event<> commander_mode_fallback_registered_setpoints{32565625u, "External mode stopped sending setpoints, switching to its fallback mode"};
/// Quad-chute triggered due to transition timeout
inline constexpr Event<> vtol_att_ctrl_quadchute_tout{32646728u, "Quad-chute triggered due to transition timeout"};
/// Quad-chute triggered due to minimum altitude breach
inline constexpr Event<> vtol_att_ctrl_quadchute_min_alt{32677920u, "Quad-chute triggered due to minimum altitude breach"};
/// Route rejoin unavailable, holding
inline constexpr Event<> mission_route_rejoin_unavailable{32680572u, "Route rejoin unavailable, holding"};
/// Cruise speed has been constrained by maximum speed (arg0)
inline constexpr Event<float> mc_pos_ctrl_cruise_set{32686809u, "Cruise speed has been constrained by maximum speed"};
/// Target relative: unsupported coordinate frame {1} when the q_sensor is not filled (arg0)
inline constexpr Event<uint8_t> mavlink_rcv_target_rel_q_sensor_not_filled{32713747u, "Target relative: unsupported coordinate frame {1} when the q_sensor is not filled"};
/// Vehicle disarmed by {1} (arg0)
inline constexpr Event<uint8_t> commander_disarmed_by{32794487u, "Vehicle disarmed by {1}"};
/// Terrain collision risk, descent is stopped
inline constexpr Event<> navigator_terrain_collision_risk{18381511u, "Terrain collision risk, descent is stopped"};
/// Storage full: {1} MiB free (arg0)
inline constexpr Event<uint32_t> logger_storage_full{32826017u, "Storage full: {1} MiB free"};
/// Geofence data invalid (code {1}), Return will fly directly (arg0)
inline constexpr Event<uint8_t> rtl_avoidance_build_failed{32868025u, "Geofence data invalid (code {1}), Return will fly directly"};
/// Landing aborted by operator
inline constexpr Event<> fixedwing_position_control_landing_abort_status_operator_abort{33000294u, "Landing aborted by operator"};
/// Emergency geofence breach ended
inline constexpr Event<> navigator_gf_emer_breach_ended{18404741u, "Emergency geofence breach ended"};
/// Invalid configuration of necessary parameter RO_YAW_RATE_LIM (arg0)
inline constexpr Event<float> ackermann_rate_control_conf_invalid_yaw_rate_lim{33107083u, "Invalid configuration of necessary parameter RO_YAW_RATE_LIM"};
/// Landing, flaring
inline constexpr Event<> fixedwing_position_control_landing_circle_flaring{33124855u, "Landing, flaring"};
/// Return: out of memory for mission route, holding
inline constexpr Event<> rtl_route_executor_failed{33148391u, "Return: out of memory for mission route, holding"};
/// Return: no mission route, holding
inline constexpr Event<> rtl_route_unavailable{33154906u, "Return: no mission route, holding"};
/// Geofence update failed, previous fence still active
inline constexpr Event<> navigator_geofence_update_failed{33185605u, "Geofence update failed, previous fence still active"};
/// ODOMETRY: unsupported estimator_type {1} (arg0)
inline constexpr Event<uint8_t> mavlink_rcv_odom_unsup_estimator_type{33217581u, "ODOMETRY: unsupported estimator_type {1}"};
/// Mission rejected: Add Takeoff item or remove Landing
inline constexpr Event<> navigator_mis_add_to_or_rm_land{33286782u, "Mission rejected: Add Takeoff item or remove Landing"};
/// Vehicle disarmed, don't throw
inline constexpr Event<> mc_throw_launch_not_ready{33335702u, "Vehicle disarmed, don't throw"};
/// Control high latency failed! Telemetry unavailable
inline constexpr Event<> commander_ctrl_high_latency_failed{33368711u, "Control high latency failed! Telemetry unavailable"};
/// Altitude change is outside the emergency geofence
inline constexpr Event<> navigator_course_change_altitude_outside_geofence{33430373u, "Altitude change is outside the emergency geofence"};
/// Mission rejected: takeoff is not the first waypoint item
inline constexpr Event<> navigator_mis_takeoff_not_first{33440290u, "Mission rejected: takeoff is not the first waypoint item"};
/// Kill disengaged
inline constexpr Event<> commander_kill_sw_disengaged{33459871u, "Kill disengaged"};
/// Ignoring mission item, invalid item
inline constexpr Event<> mavlink_mission_mis_item_invalid{33469040u, "Ignoring mission item, invalid item"};
/// Return: completed, loitering
inline constexpr Event<> rtl_completed_loiter{33502559u, "Return: completed, loitering"};
/// Pilot took over using sticks
inline constexpr Event<> commander_rc_override{18523838u, "Pilot took over using sticks"};
/// Rejoining mission route
inline constexpr Event<> mission_route_rejoin{18542649u, "Rejoining mission route"};
/// Return: land at destination
inline constexpr Event<> rtl_land_at_destination{16962474u, "Return: land at destination"};
/// Altitude change is outside the emergency geofence
inline constexpr Event<> navigator_change_altitude_outside_geofence{18658125u, "Altitude change is outside the emergency geofence"};
/// Mission rejected: starts with landing
inline constexpr Event<> navigator_mis_starts_w_landing2{18702382u, "Mission rejected: starts with landing"};
/// Roll command reduced due to uncertain velocity/wind estimates!
inline constexpr Event<> npfg_roll_command_uncertain{18798156u, "Roll command reduced due to uncertain velocity/wind estimates!"};
/// Vehicle arming denied: calibrating
inline constexpr Event<> commander_arm_denied_calibrating{18843603u, "Vehicle arming denied: calibrating"};
/// Orbit radius limit exceeded
inline constexpr Event<> orbit_radius_exceeded{18865022u, "Orbit radius limit exceeded"};
/// Low remaining flight time, return advised
inline constexpr Event<> commander_failsafe_enter_low_flight_time_warn{19085767u, "Low remaining flight time, return advised"};
/// Already higher than takeoff altitude (not descending)
inline constexpr Event<> navigator_takeoff_already_higher{19098816u, "Already higher than takeoff altitude (not descending)"};
/// Unsupported ARM_DISARM param: {1:.3} (arg0)
inline constexpr Event<float> commander_unsupported_arm_disarm_param{19217309u, "Unsupported ARM_DISARM param: {1:.3}"};
/// GPS heading not used: set the antenna positions
inline constexpr Event<> sensors_gnss_heading_no_baseline{19228455u, "GPS heading not used: set the antenna positions"};
/// Critical battery level, land now
inline constexpr Event<> commander_failsafe_enter_crit_bat_warn{19252160u, "Critical battery level, land now"};
/// Disabling transmitting with IRIDIUM mavlink on instance {1} by command (arg0)
inline constexpr Event<int8_t> mavlink_iridium_disable_cmd{19344187u, "Disabling transmitting with IRIDIUM mavlink on instance {1} by command"};
/// Mission rejected: item {1} is below the minimum height above ground of {2:.1m} (arg0, arg1)
inline constexpr Event<int16_t, float> navigator_mis_terrain_alt_below_min_gnd_dist{19415978u, "Mission rejected: item {1} is below the minimum height above ground of {2:.1m}"};
/// Waypoint index eceeds list capacity (maximum: {1}) (arg0)
inline constexpr Event<uint16_t> mavlink_mission_wp_index_exceeds_list{19437046u, "Waypoint index eceeds list capacity (maximum: {1})"};
/// Mission upload busy, ignoring MISSION_COUNT
inline constexpr Event<> mavlink_mission_ignore_mis_count{19532089u, "Mission upload busy, ignoring MISSION_COUNT"};
/// Unsupported main mode
inline constexpr Event<> commander_unsupported_main_mode{19545959u, "Unsupported main mode"};
/// Mission rejected: Add Landing item or remove Takeoff
inline constexpr Event<> navigator_mis_add_land_or_rm_to{19546926u, "Mission rejected: Add Landing item or remove Takeoff"};
/// Geofence breach for waypoint {1} (arg0)
inline constexpr Event<int16_t> navigator_mis_geofence_violation{19608877u, "Geofence breach for waypoint {1}"};
/// Mission rejected: Landing waypoint/pattern required
inline constexpr Event<> feasibility_mis_in_air_landing_req{19619824u, "Mission rejected: Landing waypoint/pattern required"};
/// Received unknown mission type, abort
inline constexpr Event<> mavlink_mission_unknown_mis_type{19815484u, "Received unknown mission type, abort"};
/// Geofence loaded, no fence configured
inline constexpr Event<> navigator_geofence_empty_load_recovered{19841570u, "Geofence loaded, no fence configured"};
/// Unsupported auto mode
inline constexpr Event<> commander_unsupported_auto_mode{19869445u, "Unsupported auto mode"};
/// Mission rejected: the approach waypoint must be above the landing point
inline constexpr Event<> navigator_mis_approach_wp_below_land{19975651u, "Mission rejected: the approach waypoint must be above the landing point"};
/// Landing, flaring
inline constexpr Event<> fixedwing_position_control_landing_flaring{20015022u, "Landing, flaring"};
/// Waypoint index out of bounds (current {1} \>= total {2}) (arg0, arg1)
inline constexpr Event<uint16_t, uint16_t> mavlink_mission_wp_index_out_of_bounds{20099152u, "Waypoint index out of bounds (current {1} \\>= total {2})"};
/// Landing at current position
inline constexpr Event<> commander_landing_current_pos{20099806u, "Landing at current position"};
/// Return: avoiding geofence
inline constexpr Event<> rtl_avoiding_geofence{20104484u, "Return: avoiding geofence"};
/// Remote ID system regained
inline constexpr Event<> commander_open_drone_id_regained{20106437u, "Remote ID system regained"};
/// Invalid configuration of necessary parameter RA_MAX_STR_ANG (arg0)
inline constexpr Event<float> ackermann_rate_control_conf_invalid_max_str_ang{20135193u, "Invalid configuration of necessary parameter RA_MAX_STR_ANG"};
/// Mission rejected: No home position, waypoint {1} uses relative altitude (arg0)
inline constexpr Event<int16_t> navigator_mis_no_home_rel_alt{20155474u, "Mission rejected: No home position, waypoint {1} uses relative altitude"};
/// Mission rejected: dataman read failed at item {1} (dm_id={2}) (arg0, arg1)
inline constexpr Event<uint16_t, uint8_t> navigator_mis_dm_read_fail{20160430u, "Mission rejected: dataman read failed at item {1} (dm_id={2})"};
/// No valid mission available, loitering
inline constexpr Event<> mission_not_valid_loiter{20167372u, "No valid mission available, loitering"};
/// Geofence requires a valid home position
inline constexpr Event<> navigator_mis_geofence_no_home2{20230345u, "Geofence requires a valid home position"};
/// Launch detection running
inline constexpr Event<> launch_detection_running_info{17123527u, "Launch detection running"};
/// Switching to Return
inline constexpr Event<> commander_rtl{20262116u, "Switching to Return"};
/// Geofence too large for Return avoidance (needs {1} of {2} nodes), Return will fly directly (arg0, arg1)
inline constexpr Event<uint16_t, uint16_t> rtl_avoidance_budget_exceeded{20363092u, "Geofence too large for Return avoidance (needs {1} of {2} nodes), Return will fly directly"};
/// Invalid configuration: Airspeed max smaller than min (arg0, arg1)
inline constexpr Event<float, float> fixedwing_position_control_conf_invalid_airspeed{20400461u, "Invalid configuration: Airspeed max smaller than min"};
/// High latency data link lost
inline constexpr Event<> commander_high_latency_lost{20423130u, "High latency data link lost"};
/// DAA: removed (arg0, arg1, arg2, arg3, arg4)
inline constexpr Event<uint64_t, uint8_t, uint8_t, uint8_t, uint32_t> navigator_traffic_remove{20498821u, "DAA: removed"};
/// Hover thrust has been constrained by min/max thrust (arg0)
inline constexpr Event<float> mc_pos_ctrl_hover_thrust_set{20557127u, "Hover thrust has been constrained by min/max thrust"};
/// Invalid mission state
inline constexpr Event<> mission_invalid_mission_state{20595106u, "Invalid mission state"};
/// Using default takeoff altitude: {1:.2m} (arg0)
inline constexpr Event<float> navigator_takeoff_default_alt{20656071u, "Using default takeoff altitude: {1:.2m}"};
/// Rejecting mission request command, component or system ID mismatch
inline constexpr Event<> mavlink_mission_partner_id_mismatch2{20691444u, "Rejecting mission request command, component or system ID mismatch"};
/// Land tilt limit has been constrained by maximum tilt (arg0)
inline constexpr Event<float> mc_pos_ctrl_land_tilt_set{20716921u, "Land tilt limit has been constrained by maximum tilt"};
/// Provided autotune command is not supported. To enable autotune in mission, set param1 to 1
inline constexpr Event<> navigator_autotune_unsupported_input{20853045u, "Provided autotune command is not supported. To enable autotune in mission, set param1 to 1"};
/// Invalid configuration of necessary parameter RO_YAW_P (arg0)
inline constexpr Event<float> differential_att_control_conf_invalid_yaw_p{20863918u, "Invalid configuration of necessary parameter RO_YAW_P"};
/// Rejecting waypoint command, component or system ID mismatch
inline constexpr Event<> mavlink_mission_partner_id_mismatch{20866702u, "Rejecting waypoint command, component or system ID mismatch"};
/// Start loiter with fixed bank angle
inline constexpr Event<> fixedwing_position_control_fb_loiter{20940763u, "Start loiter with fixed bank angle"};
/// Geofence breach on path to waypoint {1} (arg0)
inline constexpr Event<uint16_t> navigator_mis_geofence_path_violation{20975037u, "Geofence breach on path to waypoint {1}"};
/// Ignoring mission clear command, busy
inline constexpr Event<> mavlink_mission_ignore_clear{20980031u, "Ignoring mission clear command, busy"};
/// Takeoff detected
inline constexpr Event<> commander_takeoff_detected{21054825u, "Takeoff detected"};
/// Ignoring mission item, no transfer in progress
inline constexpr Event<> mavlink_mission_no_transfer{17216882u, "Ignoring mission item, no transfer in progress"};
/// Quad-chute triggered due to pusher failure
inline constexpr Event<> vtol_att_ctrl_quadchute_pusher{21242811u, "Quad-chute triggered due to pusher failure"};
/// Failsafe activated: switching to {2} in {3} seconds (arg0, arg1, arg2)
inline constexpr Event<uint32_t, uint8_t, uint16_t> commander_failsafe_enter_generic_hold{21279712u, "Failsafe activated: switching to {2} in {3} seconds"};
/// Blank storage, parameters reset to default
inline constexpr Event<> commander_load_param_blank{21280105u, "Blank storage, parameters reset to default"};
/// Invalid configuration: Airspeed trim out of min or max bounds (arg0, arg1, arg2)
inline constexpr Event<float, float, float> fixedwing_position_control_conf_invalid_trim_bounds{21296366u, "Invalid configuration: Airspeed trim out of min or max bounds"};
/// logging: opening log file sess{1}/log{2}.ulg (arg0, arg1)
inline constexpr Event<uint16_t, uint16_t> logger_open_file_sess{21312348u, "logging: opening log file sess{1}/log{2}.ulg"};
/// Mission finished, loitering
inline constexpr Event<> mission_finished_loiter{21455606u, "Mission finished, loitering"};
/// Geofence imported
inline constexpr Event<> navigator_geofence_imported{21481642u, "Geofence imported"};
/// Mission rejected: the landing glide slope is steeper than the vehicle setting of {1}.{2} degrees (arg0, arg1)
inline constexpr Event<uint8_t, uint8_t> navigator_mis_glide_slope_too_steep{21551397u, "Mission rejected: the landing glide slope is steeper than the vehicle setting of {1}.{2} degrees"};
/// Mission upload busy, already receiving waypoint
inline constexpr Event<> mavlink_mission_getlist_busy{21573515u, "Mission upload busy, already receiving waypoint"};
/// No valid mission available, refusing takeoff
inline constexpr Event<> mission_not_valid_refuse{21631531u, "No valid mission available, refusing takeoff"};
/// Gyro {1} clipping, not safe to fly! (arg0)
inline constexpr Event<uint8_t> vehicle_imu_gyro_clipping{21712140u, "Gyro {1} clipping, not safe to fly!"};
/// Error saving settings
inline constexpr Event<> commander_save_param_failed{21841159u, "Error saving settings"};
/// Manual sideways speed has been constrained by forward speed (arg0)
inline constexpr Event<float> mc_pos_ctrl_man_vel_side_set{21843004u, "Manual sideways speed has been constrained by forward speed"};
/// ESCs calibration denied
inline constexpr Event<> commander_esc_calibration_denied{21885242u, "ESCs calibration denied"};
/// Emergency battery level, land immediately
inline constexpr Event<> commander_failsafe_enter_crit_low_bat_warn{16828543u, "Emergency battery level, land immediately"};
/// Invalid configuration of necessary parameter RO_SPEED_LIM (arg0)
inline constexpr Event<float> differential_speed_control_conf_invalid_speed_lim{21914848u, "Invalid configuration of necessary parameter RO_SPEED_LIM"};
/// No airspeed sensor detected, switching to non-airspeed mode
inline constexpr Event<> airspeed_selector_switch{21935427u, "No airspeed sensor detected, switching to non-airspeed mode"};
/// Contingency geofence breach ended
inline constexpr Event<> navigator_gf_cont_breach_ended{21986634u, "Contingency geofence breach ended"};
/// Return: cannot follow the mission; flying directly
inline constexpr Event<> rtl_mission_executor_failed{22025736u, "Return: cannot follow the mission; flying directly"};
/// DAA conflict update (arg0, arg1, arg2, arg3, arg4, arg5)
inline constexpr Event<uint64_t, uint8_t, uint8_t, uint8_t, uint32_t, uint8_t> navigator_traffic_conflict_update{22077817u, "DAA conflict update"};
/// First waypoint far away from Home: {1m} Correct mission loaded? (arg0)
inline constexpr Event<uint32_t> navigator_mis_first_wp_far{22091529u, "First waypoint far away from Home: {1m} Correct mission loaded?"};
/// Return: start return at {1m_v} above destination ({2m_v} AMSL) (arg0, arg1)
inline constexpr Event<int32_t, int32_t> rtl_return_at_above_dest{22130819u, "Return: start return at {1m_v} above destination ({2m_v} AMSL)"};
/// Magnetometer sensor #{1} failure: {2} (arg0, arg1)
inline constexpr Event<uint8_t, uint16_t> sensor_failover_mag{22148870u, "Magnetometer sensor #{1} failure: {2}"};
/// Geofence breach on DO_JUMP {1} path (arg0)
inline constexpr Event<uint16_t> navigator_mis_geofence_jump_breach{22206850u, "Geofence breach on DO_JUMP {1} path"};
/// Mission rejected: Takeoff waypoint required
inline constexpr Event<> navigator_mis_takeoff_missing{22271714u, "Mission rejected: Takeoff waypoint required"};
/// Mission rejected: item {1} uses terrain-relative altitude, only supported for fixed-wing waypoints and loiters (arg0)
inline constexpr Event<int16_t> navigator_mis_terrain_alt_cmd{17327147u, "Mission rejected: item {1} uses terrain-relative altitude, only supported for fixed-wing waypoints and loiters"};
/// Manual control lost
inline constexpr Event<> commander_rc_lost{22400324u, "Manual control lost"};
/// SET_POSITION_TARGET_LOCAL_NED: invalid, missing position, velocity or acceleration
inline constexpr Event<> mavlink_rcv_sp_target_invalid{22427557u, "SET_POSITION_TARGET_LOCAL_NED: invalid, missing position, velocity or acceleration"};
/// High wind speed detected ({1:.1m/s}), landing advised (arg0)
inline constexpr Event<float> check_high_wind_warning{22503920u, "High wind speed detected ({1:.1m/s}), landing advised"};
/// Return destination breaches geofence, will fly directly
inline constexpr Event<> rtl_destination_breaches{22524574u, "Return destination breaches geofence, will fly directly"};
/// Geofence requires a valid home position
inline constexpr Event<> navigator_mis_geofence_no_home{22572417u, "Geofence requires a valid home position"};
/// Ascent speed has been constrained by max speed (arg0)
inline constexpr Event<float> mc_pos_ctrl_up_vel_set{22592207u, "Ascent speed has been constrained by max speed"};
/// Dangerously low battery! System shut down failed
inline constexpr Event<> commander_low_bat_shutdown_failed{22624381u, "Dangerously low battery! System shut down failed"};
/// Received unknown mission type, abort
inline constexpr Event<> mavlink_mission_recv_unknown_mis_type{22688555u, "Received unknown mission type, abort"};
/// Mission rejected: geofence path check unavailable
inline constexpr Event<> navigator_mis_geofence_unavailable{22768616u, "Mission rejected: geofence path check unavailable"};
/// Quad-chute triggered due to maximum pitch angle exceeded
inline constexpr Event<> vtol_att_ctrl_quadchute_max_pitch{22784023u, "Quad-chute triggered due to maximum pitch angle exceeded"};
/// Mission rejected: DO_JUMP {1} must target an earlier item (arg0)
inline constexpr Event<uint16_t> navigator_mis_jump_not_backward{22802823u, "Mission rejected: DO_JUMP {1} must target an earlier item"};
/// Mission rejected: starts with landing
inline constexpr Event<> navigator_mis_starts_w_landing{22901736u, "Mission rejected: starts with landing"};
/// Mission rejected: unsupported landing approach entrance waypoint type. Only ORBIT_TO_ALT or WAYPOINT allowed
inline constexpr Event<> navigator_mis_unsupported_landing_approach_wp{17390995u, "Mission rejected: unsupported landing approach entrance waypoint type. Only ORBIT_TO_ALT or WAYPOINT allowed"};
/// Arm stick gesture disabled if arm switch in use
inline constexpr Event<> stick_gesture_disabled_by_arm_switch{17398486u, "Arm stick gesture disabled if arm switch in use"};
/// Calibration: Restoring RC input
inline constexpr Event<> commander_calib_rc_on{23126771u, "Calibration: Restoring RC input"};
/// Airspeed estimation valid
inline constexpr Event<> airspeed_selector_estimation_valid{23140505u, "Airspeed estimation valid"};
/// RC trim calibration completed
inline constexpr Event<> commander_cal_trim_done{23192328u, "RC trim calibration completed"};
/// No velocity estimate, loitering instead of holding course
inline constexpr Event<> navigator_takeoff_hold_course_no_velocity{23240165u, "No velocity estimate, loitering instead of holding course"};
/// Takeoff complete, continuing on course {1:.0} deg (arg0)
inline constexpr Event<float> navigator_takeoff_hold_course{23501301u, "Takeoff complete, continuing on course {1:.0} deg"};
/// DAA: resolve air-traffic conflict before flight
inline constexpr Event<> navigator_traffic_ground_conflict{23516097u, "DAA: resolve air-traffic conflict before flight"};
/// Target relative: unsupported type {1} (arg0)
inline constexpr Event<uint8_t> mavlink_rcv_target_rel_unsup_type{23607772u, "Target relative: unsupported type {1}"};
/// Parachute system regained
inline constexpr Event<> commander_parachute_regained{23620517u, "Parachute system regained"};
/// Quad-chute triggered due to maximum roll angle exceeded
inline constexpr Event<> vtol_att_ctrl_quadchute_max_roll{23624820u, "Quad-chute triggered due to maximum roll angle exceeded"};
/// Approaching max flight time (system will switch to Return mode in {1} minutes) (arg0)
inline constexpr Event<int16_t> commander_max_flight_time_warning_minutes{23657844u, "Approaching max flight time (system will switch to Return mode in {1} minutes)"};
/// DO JUMP could not be saved, continuing without the jump
inline constexpr Event<> mission_failed_to_write_do_jump{23699228u, "DO JUMP could not be saved, continuing without the jump"};
/// Unexpected waypoint index, aborting transfer
inline constexpr Event<> mavlink_mission_wp_unexpected{23752078u, "Unexpected waypoint index, aborting transfer"};
/// RC trim calibration: failed to set parameters
inline constexpr Event<> commander_cal_trim_param_set_failed{17475074u, "RC trim calibration: failed to set parameters"};
/// Rejecting mission item, component or system ID mismatch
inline constexpr Event<> mavlink_mission_item_partner_id_mismatch{23792908u, "Rejecting mission item, component or system ID mismatch"};
/// Airspeed sensor failure detected. Check connection and reboot
inline constexpr Event<> airspeed_selector_sensor_failure_disarmed{23805498u, "Airspeed sensor failure detected. Check connection and reboot"};
/// Mission failure: unable to reach heading within timeout
inline constexpr Event<> navigator_mission_failure_heading{17487895u, "Mission failure: unable to reach heading within timeout"};
/// Manual control regained after {1:.1} s (arg0)
inline constexpr Event<float> commander_rc_regained{17490621u, "Manual control regained after {1:.1} s"};
/// External mode is unresponsive, switching to its fallback mode
inline constexpr Event<> commander_mode_fallback_registered{23939197u, "External mode is unresponsive, switching to its fallback mode"};
/// Yaw Airmode requires disabling the stick arm gesture
inline constexpr Event<> commander_airmode_requires_no_arm_gesture{23963573u, "Yaw Airmode requires disabling the stick arm gesture"};
/// Invalid configuration of necessary parameter RO_YAW_RATE_LIM (arg0)
inline constexpr Event<float> mecanum_rate_control_conf_invalid_yaw_rate_lim{16850797u, "Invalid configuration of necessary parameter RO_YAW_RATE_LIM"};
/// Invalid configuration for rate control: Neither feed forward (RO_MAX_THR_SPEED) nor feedback (RO_YAW_RATE_P) is setup (arg0, arg1, arg2)
inline constexpr Event<float, float, float> mecanum_rate_control_conf_invalid_rate_control{24141734u, "Invalid configuration for rate control: Neither feed forward (RO_MAX_THR_SPEED) nor feedback (RO_YAW_RATE_P) is setup"};
/// Approaching max flight time (system will switch to Return mode in {1} seconds) (arg0)
inline constexpr Event<int16_t> commander_max_flight_time_warning_seconds{24491452u, "Approaching max flight time (system will switch to Return mode in {1} seconds)"};
/// Airspeed sensor healthy, start using again (arg0, arg1)
inline constexpr Event<uint8_t, uint8_t> airspeed_selector_estimation_regain{24568971u, "Airspeed sensor healthy, start using again"};
/// Mission finished, landed
inline constexpr Event<> mission_finished{24580612u, "Mission finished, landed"};
/// Invalid configuration of necessary parameter RO_SPEED_LIM (arg0)
inline constexpr Event<float> mecanum_vel_control_conf_invalid_speed_lim{24630327u, "Invalid configuration of necessary parameter RO_SPEED_LIM"};
/// Mission rejected: land start item before Return item is not possible
inline constexpr Event<> navigator_mis_land_before_rtl{24637881u, "Mission rejected: land start item before Return item is not possible"};
/// Invalid configuration for rate control: Neither feed forward nor feedback is setup (arg0, arg1, arg2)
inline constexpr Event<float, float, float> differential_rate_control_conf_invalid_rate_control{24716773u, "Invalid configuration for rate control: Neither feed forward nor feedback is setup"};
/// Climb to {1:.1m_v} above home (arg0)
inline constexpr Event<float> mission_climb_before_start{24986204u, "Climb to {1:.1m_v} above home"};
/// DAA automated action (arg0, arg1, arg2, arg3, arg4)
inline constexpr Event<uint64_t, uint8_t, uint8_t, uint8_t, uint32_t> navigator_traffic_action{25040919u, "DAA automated action"};
/// Airspeed estimation invalid
inline constexpr Event<> airspeed_selector_estimation_invalid{25058136u, "Airspeed estimation invalid"};
/// Landing using precision landing
inline constexpr Event<> commander_landing_prec_land{25087420u, "Landing using precision landing"};
/// Not yet ready for mission, no position lock
inline constexpr Event<> navigator_mis_no_pos_lock{25102077u, "Not yet ready for mission, no position lock"};
/// Local position lost, GNSS check failed: {1} (arg0)
inline constexpr Event<uint16_t> check_estimator_position_lost_gnss_reason{25187168u, "Local position lost, GNSS check failed: {1}"};
/// Mission rejected: Landing waypoint/pattern required
inline constexpr Event<> navigator_mis_land_missing{25237137u, "Mission rejected: Landing waypoint/pattern required"};
/// Return: no geofence avoidance path; flying directly
inline constexpr Event<> rtl_avoidance_runtime_fallback{25295226u, "Return: no geofence avoidance path; flying directly"};
/// Ignoring mission item, busy
inline constexpr Event<> mavlink_mission_mis_item_busy{25323968u, "Ignoring mission item, busy"};
/// Failsafe warning: {2} (arg0, arg1)
inline constexpr Event<uint32_t, uint8_t> commander_failsafe_enter_warn{25334767u, "Failsafe warning: {2}"};
/// Not enough bandwidth to enable log streaming ({1} \< 5000) (arg0)
inline constexpr Event<uint32_t> mavlink_log_not_enough_bw{25450689u, "Not enough bandwidth to enable log streaming ({1} \\< 5000)"};
/// Geofence loaded, fence is active
inline constexpr Event<> navigator_geofence_load_recovered{25453200u, "Geofence loaded, fence is active"};
/// Geofence breach by loiter circle of waypoint {1} (arg0)
inline constexpr Event<uint16_t> navigator_mis_geofence_loiter_breach{25481627u, "Geofence breach by loiter circle of waypoint {1}"};
/// Manual backward speed has been constrained by forward speed (arg0)
inline constexpr Event<float> mc_pos_ctrl_man_vel_back_set{25483276u, "Manual backward speed has been constrained by forward speed"};
/// Releasing parachute, terminating flight
inline constexpr Event<> fw_mode_manager_parachute_landing_release{25490418u, "Releasing parachute, terminating flight"};
/// New traffic (arg0, arg1, arg2, arg3)
inline constexpr Event<uint64_t, uint8_t, uint8_t, uint32_t> navigator_new_traffic{25493773u, "New traffic"};
/// Mission rejected: item {1}: unsupported command: {2} (arg0, arg1)
inline constexpr Event<uint16_t, uint16_t> navigator_mis_unsup_cmd{25552931u, "Mission rejected: item {1}: unsupported command: {2}"};
/// No inputs, aborting RC trim calibration
inline constexpr Event<> commander_cal_no_inputs{25610492u, "No inputs, aborting RC trim calibration"};
/// Geofence: import error
inline constexpr Event<> navigator_geofence_import_failed{25642673u, "Geofence: import error"};
/// Mission upload over Iridium timed out, aborting transfer
inline constexpr Event<> mavlink_mission_iridium_timeout{25642746u, "Mission upload over Iridium timed out, aborting transfer"};
/// Mission rejected: the landing point must be outside the orbit radius
inline constexpr Event<> navigator_mis_land_wp_inside_orbit_radius{25671925u, "Mission rejected: the landing point must be outside the orbit radius"};
/// Mission manager currently busy, ignoring new waypoint index
inline constexpr Event<> mavlink_mission_state_busy{25712744u, "Mission manager currently busy, ignoring new waypoint index"};
/// Mission rejected: DO_JUMP {1} must target an earlier item and repeat at most 65535 times (arg0)
inline constexpr Event<uint16_t> mavlink_mission_jump_invalid{17672495u, "Mission rejected: DO_JUMP {1} must target an earlier item and repeat at most 65535 times"};
/// Mission with {1} items exceeds the route cache capacity {2} (arg0, arg1)
inline constexpr Event<uint16_t, int32_t> navigator_route_cache_too_large{25737816u, "Mission with {1} items exceeds the route cache capacity {2}"};
/// Invalid configuration: FW_AIRSPD_MAX too low to sustain max bank angle (arg0, arg1, arg2)
inline constexpr Event<float, float, float> fixedwing_position_control_conf_invalid_maxbank_infeasible{25745669u, "Invalid configuration: FW_AIRSPD_MAX too low to sustain max bank angle"};
/// Ignoring mission request, currently busy
inline constexpr Event<> mavlink_mission_mis_req_ignored_busy{25790300u, "Ignoring mission request, currently busy"};
/// Vehicle disarming denied: not landed
inline constexpr Event<> commander_disarm_denied_not_landed{25868725u, "Vehicle disarming denied: not landed"};
/// Unexpected waypoint index, aborting mission transfer
inline constexpr Event<> mavlink_mission_wp_unexpected2{25870068u, "Unexpected waypoint index, aborting mission transfer"};
/// GNSS signal spoofed
inline constexpr Event<> check_estimator_gnss_warning_spoofing{25957751u, "GNSS signal spoofed"};
/// Estimated position error is approaching the failsafe threshold
inline constexpr Event<> check_estimator_position_failure_imminent{17706741u, "Estimated position error is approaching the failsafe threshold"};
/// Reached clearance altitude
inline constexpr Event<> runway_takeoff_reached_clearance_altitude{26123793u, "Reached clearance altitude"};
/// Could not set mission closest to position
inline constexpr Event<> mission_failed_set_closest{26132744u, "Could not set mission closest to position"};
/// Front transition skipped after quad-chute, continuing in multicopter mode
inline constexpr Event<> navigator_front_transition_skipped{26190183u, "Front transition skipped after quad-chute, continuing in multicopter mode"};
/// Baro sensor #{1} failure: {2} (arg0, arg1)
inline constexpr Event<uint8_t, uint16_t> sensor_failover_baro{26198989u, "Baro sensor #{1} failure: {2}"};
/// Mission could not reset jump count
inline constexpr Event<> mission_failed_set_jump_count{26204481u, "Mission could not reset jump count"};
/// Geofence invalid, doesn't contain current vehicle position
inline constexpr Event<> navigator_geofence_invalid_against_cur_pos{26209321u, "Geofence invalid, doesn't contain current vehicle position"};
/// Quad-chute triggered due to uncommanded descent detection
inline constexpr Event<> vtol_att_ctrl_quadchute_alt_loss{26254163u, "Quad-chute triggered due to uncommanded descent detection"};
/// Vehicle armed by {1} (arg0)
inline constexpr Event<uint8_t> commander_armed_by{26266355u, "Vehicle armed by {1}"};
/// Obstacle message received in unsupported frame {1} (arg0)
inline constexpr Event<uint8_t> col_prev_unsup_frame{26314295u, "Obstacle message received in unsupported frame {1}"};
/// Mission rejected: the approach waypoint can not use terrain-relative altitude
inline constexpr Event<> navigator_mis_approach_wp_terrain{26331333u, "Mission rejected: the approach waypoint can not use terrain-relative altitude"};
/// Pilot took over using sticks
inline constexpr Event<> failsafe_rc_override{17738815u, "Pilot took over using sticks"};
/// 5V overcurrent detected, landing advised
inline constexpr Event<> check_power_oc_report{26398671u, "5V overcurrent detected, landing advised"};
/// Geofence item {1} invalid, fence is not active (arg0)
inline constexpr Event<uint16_t> navigator_geofence_invalid_item{26523789u, "Geofence item {1} invalid, fence is not active"};
/// {3}: switching to {2} (arg0, arg1, arg2)
inline constexpr Event<uint32_t, uint8_t, uint8_t> commander_failsafe_enter{26528394u, "{3}: switching to {2}"};
/// Mission item could not be set
inline constexpr Event<> mission_item_set_failed{26535746u, "Mission item could not be set"};
/// GNSS signal jammed
inline constexpr Event<> check_estimator_gnss_warning_jamming{26605541u, "GNSS signal jammed"};
/// Landing detected
inline constexpr Event<> commander_landing_detected{26622124u, "Landing detected"};
/// Open Drone ID system missing (modes, health_component_index)
inline constexpr Event<uint32_t, uint8_t> check_open_drone_id_missing{26938432u, "Open Drone ID system missing"};
/// Battery {3} missing (modes, health_component_index, arg0)
inline constexpr Event<uint32_t, uint8_t, uint8_t> check_battery_missing{27095490u, "Battery {3} missing"};
/// No barometer enabled (modes, health_component_index)
inline constexpr Event<uint32_t, uint8_t> check_baro_none_enabled{27110195u, "No barometer enabled"};
/// CPU load too high: {3:.1}% (modes, health_component_index, arg0)
inline constexpr Event<uint32_t, uint8_t, float> check_cpuload_too_high{17836172u, "CPU load too high: {3:.1}%"};
/// No valid data from optical flow sensor (modes, health_component_index)
inline constexpr Event<uint32_t, uint8_t> check_optical_flow_sensor_invalid{27903148u, "No valid data from optical flow sensor"};
/// No valid data from Gyro {3} (modes, health_component_index, arg0)
inline constexpr Event<uint32_t, uint8_t, uint8_t> check_gyro_no_data{28255544u, "No valid data from Gyro {3}"};
/// Motor {3} not spinning (modes, health_component_index, arg0)
inline constexpr Event<uint32_t, uint8_t, uint8_t> check_esc_motor_not_spinning{17979356u, "Motor {3} not spinning"};
/// Battery unhealthy (modes, health_component_index)
inline constexpr Event<uint32_t, uint8_t> check_battery_unhealthy{30121562u, "Battery unhealthy"};
/// Parachute system not ready (modes, health_component_index)
inline constexpr Event<uint32_t, uint8_t> check_parachute_unhealthy{30149368u, "Parachute system not ready"};
/// Distance sensor {3} missing (modes, health_component_index, arg0)
inline constexpr Event<uint32_t, uint8_t, uint8_t> check_distance_sensor_missing{30998685u, "Distance sensor {3} missing"};
/// RAM usage too high: {3:.1}% (modes, health_component_index, arg0)
inline constexpr Event<uint32_t, uint8_t, float> check_ram_usage_too_high{31198698u, "RAM usage too high: {3:.1}%"};
/// ESC {3} offline (modes, health_component_index, arg0)
inline constexpr Event<uint32_t, uint8_t, uint8_t> check_escs_offline{31343262u, "ESC {3} offline"};
/// GPS receivers disagree by {3:.1}m horizontally, {4:.1}m vertically (modes, health_component_index, arg0, arg1)
inline constexpr Event<uint32_t, uint8_t, float, float> check_gps_position_divergence{18234377u, "GPS receivers disagree by {3:.1}m horizontally, {4:.1}m vertically"};
/// Avionics Power high: {3:.2} Volt (modes, health_component_index, arg0, arg1)
inline constexpr Event<uint32_t, uint8_t, float, float> check_avionics_power_high{32067059u, "Avionics Power high: {3:.2} Volt"};
/// {3} of {4} batteries connected (modes, health_component_index, arg0, arg1)
inline constexpr Event<uint32_t, uint8_t, uint8_t, uint8_t> check_battery_count_low{32123740u, "{3} of {4} batteries connected"};
/// Compass sensor {3} missing (modes, health_component_index, arg0)
inline constexpr Event<uint32_t, uint8_t, uint8_t> check_mag_missing{32165976u, "Compass sensor {3} missing"};
/// Battery {3}: {4}. {5} (modes, health_component_index, arg0, arg1, arg2)
inline constexpr Event<uint32_t, uint8_t, uint8_t, uint8_t, uint8_t> check_battery_fault{32379714u, "Battery {3}: {4}. {5}"};
/// ESC {3}: {4} (modes, health_component_index, arg0, arg1, arg2)
inline constexpr Event<uint32_t, uint8_t, uint8_t, uint8_t, uint8_t> check_failure_detector_arm_esc{32570390u, "ESC {3}: {4}"};
/// Parachute system missing (modes, health_component_index)
inline constexpr Event<uint32_t, uint8_t> check_parachute_missing{32742900u, "Parachute system missing"};
/// No valid data from Accelerometer {3} (modes, health_component_index, arg0)
inline constexpr Event<uint32_t, uint8_t, uint8_t> check_accel_no_data{33007247u, "No valid data from Accelerometer {3}"};
/// Avionics Power low: {3:.2} Volt (modes, health_component_index, arg0, arg1)
inline constexpr Event<uint32_t, uint8_t, float, float> check_avionics_power_low{18447583u, "Avionics Power low: {3:.2} Volt"};
/// Health report summary event (chunk_idx, is_present, error, warning)
inline constexpr Event<uint8_t, uint32_t, uint32_t, uint32_t> commander_health_summary{18691879u, "Health report summary event"};
/// Motor {3} overcurrent detected (modes, health_component_index, arg0)
inline constexpr Event<uint32_t, uint8_t, uint8_t> check_motor_overcurrent{19859213u, "Motor {3} overcurrent detected"};
/// No valid data from barometer {3} (modes, health_component_index, arg0)
inline constexpr Event<uint32_t, uint8_t, uint8_t> check_baro_no_data{19966445u, "No valid data from barometer {3}"};
/// Gyro sensor {3} missing (modes, health_component_index, arg0)
inline constexpr Event<uint32_t, uint8_t, uint8_t> check_gyro_missing{20345936u, "Gyro sensor {3} missing"};
/// Companion computer temperature warning, {3} C (modes, health_component_index, arg0)
inline constexpr Event<uint32_t, uint8_t, int8_t> check_companion_computer_temperature_high{20490940u, "Companion computer temperature warning, {3} C"};
/// GPS {3} offline (modes, health_component_index, arg0)
inline constexpr Event<uint32_t, uint8_t, uint8_t> check_gnss_receiver_offline{20873969u, "GPS {3} offline"};
/// Crash dumps present on SD card (modes, health_component_index)
inline constexpr Event<uint32_t, uint8_t> check_hardfault_present{21225307u, "Crash dumps present on SD card"};
/// Airspeed invalid (modes, health_component_index)
inline constexpr Event<uint32_t, uint8_t> check_airspeed_invalid{21420339u, "Airspeed invalid"};
/// No valid barometer data (modes, health_component_index)
inline constexpr Event<uint32_t, uint8_t> check_baro_none_selected{21600191u, "No valid barometer data"};
/// Imbalanced propeller detected (modes, health_component_index)
inline constexpr Event<uint32_t, uint8_t> check_failure_detector_imbalanced_prop{21654568u, "Imbalanced propeller detected"};
/// Barometer {3} missing (modes, health_component_index, arg0)
inline constexpr Event<uint32_t, uint8_t, uint8_t> check_baro_missing{21872809u, "Barometer {3} missing"};
/// Overcurrent detected for the peripheral 5V supply (modes, health_component_index)
inline constexpr Event<uint32_t, uint8_t> check_power_oc_periph{22476331u, "Overcurrent detected for the peripheral 5V supply"};
/// No valid data from Compass {3} (modes, health_component_index, arg0)
inline constexpr Event<uint32_t, uint8_t, uint8_t> check_mag_no_data{23187824u, "No valid data from Compass {3}"};
/// Motor {3} undercurrent detected (modes, health_component_index, arg0)
inline constexpr Event<uint32_t, uint8_t, uint8_t> check_motor_undercurrent{23221017u, "Motor {3} undercurrent detected"};
/// Not all ESCs are armed (modes, health_component_index)
inline constexpr Event<uint32_t, uint8_t> check_escs_not_all_armed{23409424u, "Not all ESCs are armed"};
/// Overcurrent detected for the hipower 5V supply (modes, health_component_index)
inline constexpr Event<uint32_t, uint8_t> check_power_oc_hipower{23739863u, "Overcurrent detected for the hipower 5V supply"};
/// ESC {3} temperature warning, {4:C} (modes, health_component_index, arg0, arg1)
inline constexpr Event<uint32_t, uint8_t, uint8_t, uint8_t> check_esc_over_temperature{23973913u, "ESC {3} temperature warning, {4:C}"};
/// System power unavailable (modes, health_component_index)
inline constexpr Event<uint32_t, uint8_t> check_missing_system_power{23991930u, "System power unavailable"};
/// GNSS {3} fails its checks (modes, health_component_index, arg0)
inline constexpr Event<uint32_t, uint8_t, uint8_t> check_gnss_receiver_unhealthy{24613754u, "GNSS {3} fails its checks"};
/// Power module not connected (modes, health_component_index)
inline constexpr Event<uint32_t, uint8_t> check_avionics_power_missing{24685549u, "Power module not connected"};
/// Accelerometer sensor {3} missing (modes, health_component_index, arg0)
inline constexpr Event<uint32_t, uint8_t, uint8_t> check_accel_missing{25005055u, "Accelerometer sensor {3} missing"};
/// Open Drone ID system not ready (modes, health_component_index)
inline constexpr Event<uint32_t, uint8_t> check_open_drone_id_unhealthy{25218996u, "Open Drone ID system not ready"};
/// No valid data from distance sensor {3} (modes, health_component_index, arg0)
inline constexpr Event<uint32_t, uint8_t, uint8_t> check_distance_sensor_invalid{25321862u, "No valid data from distance sensor {3}"};
/// Optical flow sensor missing (modes, health_component_index)
inline constexpr Event<uint32_t, uint8_t> check_optical_sensor_missing{25569984u, "Optical flow sensor missing"};
/// Battery {3} disconnected (modes, health_component_index, arg0)
inline constexpr Event<uint32_t, uint8_t, uint8_t> check_battery_disconnected{25576769u, "Battery {3} disconnected"};
/// Traffic avoidance system missing (modes, health_component_index)
inline constexpr Event<uint32_t, uint8_t> check_traffic_avoidance_missing{25911355u, "Traffic avoidance system missing"};
/// ESC telemetry missing (modes, health_component_index)
inline constexpr Event<uint32_t, uint8_t> check_escs_telem_missing{25968665u, "ESC telemetry missing"};
/// No CPU and RAM load information (modes, health_component_index)
inline constexpr Event<uint32_t, uint8_t> check_missing_cpuload{26044037u, "No CPU and RAM load information"};
/// Task watchdog dumps present on SD card (modes, health_component_index)
inline constexpr Event<uint32_t, uint8_t> check_task_watchdog_present{26187085u, "Task watchdog dumps present on SD card"};
/// No airspeed data (modes, health_component_index)
inline constexpr Event<uint32_t, uint8_t> check_airspeed_no_data{26270848u, "No airspeed data"};
/// Battery {3} timed out (modes, health_component_index, arg0)
inline constexpr Event<uint32_t, uint8_t, uint8_t> check_battery_stale{26614443u, "Battery {3} timed out"};

} // namespace event
} // namespace px4