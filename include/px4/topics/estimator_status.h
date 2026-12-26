// Generated from msg/EstimatorStatus.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct estimator_status_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	uint64_t timestamp_sample; ///< the timestamp of the raw data (microseconds)
	uint64_t control_mode_flags; ///< Bitmask to indicate EKF logic state
	float output_tracking_error[3]; ///< return a vector containing the output predictor angular, velocity and position tracking error magnitudes (rad), (m/s), (m)
	uint32_t filter_fault_flags; ///< Bitmask to indicate EKF internal faults
	float pos_horiz_accuracy; ///< 1-Sigma estimated horizontal position accuracy relative to the estimators origin (m)
	float pos_vert_accuracy; ///< 1-Sigma estimated vertical position accuracy relative to the estimators origin (m)
	float hdg_test_ratio; ///< low-pass filtered ratio of the largest heading innovation component to the innovation test limit
	float vel_test_ratio; ///< low-pass filtered ratio of the largest velocity innovation component to the innovation test limit
	float pos_test_ratio; ///< low-pass filtered ratio of the largest horizontal position innovation component to the innovation test limit
	float hgt_test_ratio; ///< low-pass filtered ratio of the vertical position innovation to the innovation test limit
	float tas_test_ratio; ///< low-pass filtered ratio of the true airspeed innovation to the innovation test limit
	float hagl_test_ratio; ///< low-pass filtered ratio of the height above ground innovation to the innovation test limit
	float beta_test_ratio; ///< low-pass filtered ratio of the synthetic sideslip innovation to the innovation test limit
	float time_slip; ///< cumulative amount of time in seconds that the EKF inertial calculation has slipped relative to system time
	uint32_t accel_device_id;
	uint32_t gyro_device_id;
	uint32_t baro_device_id;
	uint32_t mag_device_id;
	float mag_inclination_deg;
	float mag_inclination_ref_deg;
	float mag_strength_gs;
	float mag_strength_ref_gs;
	uint16_t gps_check_fail_flags; ///< Bitmask to indicate status of GPS checks - see definition below
	uint16_t solution_status_flags; ///< Bitmask indicating which filter kinematic state outputs are valid for flight control use.
	uint8_t reset_count_vel_ne; ///< number of horizontal position reset events (allow to wrap if count exceeds 255)
	uint8_t reset_count_vel_d; ///< number of vertical velocity reset events (allow to wrap if count exceeds 255)
	uint8_t reset_count_pos_ne; ///< number of horizontal position reset events (allow to wrap if count exceeds 255)
	uint8_t reset_count_pod_d; ///< number of vertical position reset events (allow to wrap if count exceeds 255)
	uint8_t reset_count_quat; ///< number of quaternion reset events (allow to wrap if count exceeds 255)
	bool pre_flt_fail_innov_heading;
	bool pre_flt_fail_innov_height;
	bool pre_flt_fail_innov_pos_horiz;
	bool pre_flt_fail_innov_vel_horiz;
	bool pre_flt_fail_innov_vel_vert;
	bool pre_flt_fail_mag_field_disturbed;
	uint8_t health_flags; ///< Bitmask to indicate sensor health states (vel, pos, hgt)
	uint8_t timeout_flags; ///< Bitmask to indicate timeout flags (vel, pos, hgt)
	uint8_t _padding0[7];
#ifdef __cplusplus

	static constexpr uint8_t GPS_CHECK_FAIL_GPS_FIX = 0; ///< 0 : insufficient fix type (no 3D solution)
	static constexpr uint8_t GPS_CHECK_FAIL_MIN_SAT_COUNT = 1; ///< 1 : minimum required sat count fail
	static constexpr uint8_t GPS_CHECK_FAIL_MAX_PDOP = 2; ///< 2 : maximum allowed PDOP fail
	static constexpr uint8_t GPS_CHECK_FAIL_MAX_HORZ_ERR = 3; ///< 3 : maximum allowed horizontal position error fail
	static constexpr uint8_t GPS_CHECK_FAIL_MAX_VERT_ERR = 4; ///< 4 : maximum allowed vertical position error fail
	static constexpr uint8_t GPS_CHECK_FAIL_MAX_SPD_ERR = 5; ///< 5 : maximum allowed speed error fail
	static constexpr uint8_t GPS_CHECK_FAIL_MAX_HORZ_DRIFT = 6; ///< 6 : maximum allowed horizontal position drift fail - requires stationary vehicle
	static constexpr uint8_t GPS_CHECK_FAIL_MAX_VERT_DRIFT = 7; ///< 7 : maximum allowed vertical position drift fail - requires stationary vehicle
	static constexpr uint8_t GPS_CHECK_FAIL_MAX_HORZ_SPD_ERR = 8; ///< 8 : maximum allowed horizontal speed fail - requires stationary vehicle
	static constexpr uint8_t GPS_CHECK_FAIL_MAX_VERT_SPD_ERR = 9; ///< 9 : maximum allowed vertical velocity discrepancy fail
	static constexpr uint8_t GPS_CHECK_FAIL_SPOOFED = 10; ///< 10 : GPS signal is spoofed
	static constexpr uint8_t GPS_CHECK_FAIL_JAMMED = 11; ///< 11 : GPS signal is jammed
	static constexpr uint8_t GPS_CHECK_FAIL_HKIN = 12; ///< 12 : GPS horizontal position change inconsistent with velocity
	static constexpr uint8_t CS_TILT_ALIGN = 0; ///< 0 - true if the filter tilt alignment is complete
	static constexpr uint8_t CS_YAW_ALIGN = 1; ///< 1 - true if the filter yaw alignment is complete
	static constexpr uint8_t CS_GNSS_POS = 2; ///< 2 - true if GNSS position measurements are being fused
	static constexpr uint8_t CS_OPT_FLOW = 3; ///< 3 - true if optical flow measurements are being fused
	static constexpr uint8_t CS_MAG_HDG = 4; ///< 4 - true if a simple magnetic yaw heading is being fused
	static constexpr uint8_t CS_MAG_3D = 5; ///< 5 - true if 3-axis magnetometer measurement are being fused
	static constexpr uint8_t CS_MAG_DEC = 6; ///< 6 - true if synthetic magnetic declination measurements are being fused
	static constexpr uint8_t CS_IN_AIR = 7; ///< 7 - true when thought to be airborne
	static constexpr uint8_t CS_WIND = 8; ///< 8 - true when wind velocity is being estimated
	static constexpr uint8_t CS_BARO_HGT = 9; ///< 9 - true when baro data is being fused
	static constexpr uint8_t CS_RNG_HGT = 10; ///< 10 - true when range finder data is being fused for height aiding
	static constexpr uint8_t CS_GPS_HGT = 11; ///< 11 - true when GPS altitude is being fused
	static constexpr uint8_t CS_EV_POS = 12; ///< 12 - true when local position data from external vision is being fused
	static constexpr uint8_t CS_EV_YAW = 13; ///< 13 - true when yaw data from external vision measurements is being fused
	static constexpr uint8_t CS_EV_HGT = 14; ///< 14 - true when height data from external vision measurements is being fused
	static constexpr uint8_t CS_BETA = 15; ///< 15 - true when synthetic sideslip measurements are being fused
	static constexpr uint8_t CS_MAG_FIELD = 16; ///< 16 - true when only the magnetic field states are updated by the magnetometer
	static constexpr uint8_t CS_FIXED_WING = 17; ///< 17 - true when thought to be operating as a fixed wing vehicle with constrained sideslip
	static constexpr uint8_t CS_MAG_FAULT = 18; ///< 18 - true when the magnetometer has been declared faulty and is no longer being used
	static constexpr uint8_t CS_ASPD = 19; ///< 19 - true when airspeed measurements are being fused
	static constexpr uint8_t CS_GND_EFFECT = 20; ///< 20 - true when when protection from ground effect induced static pressure rise is active
	static constexpr uint8_t CS_RNG_STUCK = 21; ///< 21 - true when a stuck range finder sensor has been detected
	static constexpr uint8_t CS_GPS_YAW = 22; ///< 22 - true when yaw (not ground course) data from a GPS receiver is being fused
	static constexpr uint8_t CS_MAG_ALIGNED = 23; ///< 23 - true when the in-flight mag field alignment has been completed
	static constexpr uint8_t CS_EV_VEL = 24; ///< 24 - true when local frame velocity data fusion from external vision measurements is intended
	static constexpr uint8_t CS_SYNTHETIC_MAG_Z = 25; ///< 25 - true when we are using a synthesized measurement for the magnetometer Z component
	static constexpr uint8_t CS_VEHICLE_AT_REST = 26; ///< 26 - true when the vehicle is at rest
	static constexpr uint8_t CS_GPS_YAW_FAULT = 27; ///< 27 - true when the GNSS heading has been declared faulty and is no longer being used
	static constexpr uint8_t CS_RNG_FAULT = 28; ///< 28 - true when the range finder has been declared faulty and is no longer being used
	static constexpr uint8_t CS_GNSS_VEL = 44; ///< 44 - true if GNSS velocity measurement fusion is intended
	static constexpr uint8_t CS_GNSS_FAULT = 45; ///< 45 - true if GNSS measurements have been declared faulty and are no longer used
	static constexpr uint8_t CS_YAW_MANUAL = 46; ///< 46 - true if yaw has been set manually
#endif
};

PX4_MESSAGES_END

#ifndef __cplusplus
#define ESTIMATOR_STATUS_GPS_CHECK_FAIL_GPS_FIX 0
#define ESTIMATOR_STATUS_GPS_CHECK_FAIL_MIN_SAT_COUNT 1
#define ESTIMATOR_STATUS_GPS_CHECK_FAIL_MAX_PDOP 2
#define ESTIMATOR_STATUS_GPS_CHECK_FAIL_MAX_HORZ_ERR 3
#define ESTIMATOR_STATUS_GPS_CHECK_FAIL_MAX_VERT_ERR 4
#define ESTIMATOR_STATUS_GPS_CHECK_FAIL_MAX_SPD_ERR 5
#define ESTIMATOR_STATUS_GPS_CHECK_FAIL_MAX_HORZ_DRIFT 6
#define ESTIMATOR_STATUS_GPS_CHECK_FAIL_MAX_VERT_DRIFT 7
#define ESTIMATOR_STATUS_GPS_CHECK_FAIL_MAX_HORZ_SPD_ERR 8
#define ESTIMATOR_STATUS_GPS_CHECK_FAIL_MAX_VERT_SPD_ERR 9
#define ESTIMATOR_STATUS_GPS_CHECK_FAIL_SPOOFED 10
#define ESTIMATOR_STATUS_GPS_CHECK_FAIL_JAMMED 11
#define ESTIMATOR_STATUS_GPS_CHECK_FAIL_HKIN 12
#define ESTIMATOR_STATUS_CS_TILT_ALIGN 0
#define ESTIMATOR_STATUS_CS_YAW_ALIGN 1
#define ESTIMATOR_STATUS_CS_GNSS_POS 2
#define ESTIMATOR_STATUS_CS_OPT_FLOW 3
#define ESTIMATOR_STATUS_CS_MAG_HDG 4
#define ESTIMATOR_STATUS_CS_MAG_3D 5
#define ESTIMATOR_STATUS_CS_MAG_DEC 6
#define ESTIMATOR_STATUS_CS_IN_AIR 7
#define ESTIMATOR_STATUS_CS_WIND 8
#define ESTIMATOR_STATUS_CS_BARO_HGT 9
#define ESTIMATOR_STATUS_CS_RNG_HGT 10
#define ESTIMATOR_STATUS_CS_GPS_HGT 11
#define ESTIMATOR_STATUS_CS_EV_POS 12
#define ESTIMATOR_STATUS_CS_EV_YAW 13
#define ESTIMATOR_STATUS_CS_EV_HGT 14
#define ESTIMATOR_STATUS_CS_BETA 15
#define ESTIMATOR_STATUS_CS_MAG_FIELD 16
#define ESTIMATOR_STATUS_CS_FIXED_WING 17
#define ESTIMATOR_STATUS_CS_MAG_FAULT 18
#define ESTIMATOR_STATUS_CS_ASPD 19
#define ESTIMATOR_STATUS_CS_GND_EFFECT 20
#define ESTIMATOR_STATUS_CS_RNG_STUCK 21
#define ESTIMATOR_STATUS_CS_GPS_YAW 22
#define ESTIMATOR_STATUS_CS_MAG_ALIGNED 23
#define ESTIMATOR_STATUS_CS_EV_VEL 24
#define ESTIMATOR_STATUS_CS_SYNTHETIC_MAG_Z 25
#define ESTIMATOR_STATUS_CS_VEHICLE_AT_REST 26
#define ESTIMATOR_STATUS_CS_GPS_YAW_FAULT 27
#define ESTIMATOR_STATUS_CS_RNG_FAULT 28
#define ESTIMATOR_STATUS_CS_GNSS_VEL 44
#define ESTIMATOR_STATUS_CS_GNSS_FAULT 45
#define ESTIMATOR_STATUS_CS_YAW_MANUAL 46
#endif

#define PX4_FIELDS_estimator_status "estimator_status:uint64_t timestamp;uint64_t timestamp_sample;uint64_t control_mode_flags;float[3] output_tracking_error;uint32_t filter_fault_flags;float pos_horiz_accuracy;float pos_vert_accuracy;float hdg_test_ratio;float vel_test_ratio;float pos_test_ratio;float hgt_test_ratio;float tas_test_ratio;float hagl_test_ratio;float beta_test_ratio;float time_slip;uint32_t accel_device_id;uint32_t gyro_device_id;uint32_t baro_device_id;uint32_t mag_device_id;float mag_inclination_deg;float mag_inclination_ref_deg;float mag_strength_gs;float mag_strength_ref_gs;uint16_t gps_check_fail_flags;uint16_t solution_status_flags;uint8_t reset_count_vel_ne;uint8_t reset_count_vel_d;uint8_t reset_count_pos_ne;uint8_t reset_count_pod_d;uint8_t reset_count_quat;bool pre_flt_fail_innov_heading;bool pre_flt_fail_innov_height;bool pre_flt_fail_innov_pos_horiz;bool pre_flt_fail_innov_vel_horiz;bool pre_flt_fail_innov_vel_vert;bool pre_flt_fail_mag_field_disturbed;uint8_t health_flags;uint8_t timeout_flags;uint8_t[7] _padding0;"

PX4_TOPIC(estimator_status, estimator_status_s, 136, 4294025208u, PX4_FIELDS_estimator_status)
