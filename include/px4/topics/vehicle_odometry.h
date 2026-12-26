// Generated from msg/versioned/VehicleOdometry.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct vehicle_odometry_s {
	uint64_t timestamp; ///< [us] Time since system start
	uint64_t timestamp_sample; ///< [us] Timestamp sample
	float position[3]; ///< [m] [@frame local frame] [@invalid NaN If invalid/unknown] Position. Origin is position of GC at startup.
	float q[4]; ///< [-] [@invalid NaN First value if invalid/unknown] Attitude (expressed as a quaternion) relative to pose reference frame at current location. Follows the Hamiltonian convention (w, x, y, z, right-handed, passive rotations from body to world)
	float velocity[3]; ///< [m/s] [@frame @velocity_frame] [@invalid NaN If invalid/unknown] Velocity.
	float angular_velocity[3]; ///< [rad/s] [@frame @VELOCITY_FRAME_BODY_FRD] [@invalid NaN If invalid/unknown] Angular velocity in body-fixed frame
	float position_variance[3]; ///< [m^2] Variance of position error
	float orientation_variance[3]; ///< [rad^2] Variance of orientation/attitude error (expressed in body frame)
	float velocity_variance[3]; ///< [m^2/s^2] Variance of velocity error
	uint8_t pose_frame; ///< [@enum POSE_FRAME] Position and orientation frame of reference
	uint8_t velocity_frame; ///< [@enum VELOCITY_FRAME] Reference frame of the velocity data
	uint8_t reset_counter; ///< [-] Reset counter. Counts reset events on attitude, velocity and position.
	int8_t quality; ///< [-] [@invalid 0] Quality. Unused.
	uint8_t _padding0[4];
#ifdef __cplusplus

	static constexpr uint32_t MESSAGE_VERSION = 0;
	static constexpr uint8_t POSE_FRAME_UNKNOWN = 0; ///< Unknown frame
	static constexpr uint8_t POSE_FRAME_NED = 1; ///< North-East-Down (NED) navigation frame. Aligned with True North.
	static constexpr uint8_t POSE_FRAME_FRD = 2; ///< Forward-Right-Down (FRD) frame. Constant arbitrary heading offset from True North. Z is down.
	static constexpr uint8_t VELOCITY_FRAME_UNKNOWN = 0; ///< Unknown frame
	static constexpr uint8_t VELOCITY_FRAME_NED = 1; ///< NED navigation frame at current position.
	static constexpr uint8_t VELOCITY_FRAME_FRD = 2; ///< FRD navigation frame at current position. Constant arbitrary heading offset from True North. Z is down.
	static constexpr uint8_t VELOCITY_FRAME_BODY_FRD = 3; ///< FRD body-fixed frame
#endif
};

PX4_MESSAGES_END

#ifndef __cplusplus
#define VEHICLE_ODOMETRY_MESSAGE_VERSION 0
#define VEHICLE_ODOMETRY_POSE_FRAME_UNKNOWN 0
#define VEHICLE_ODOMETRY_POSE_FRAME_NED 1
#define VEHICLE_ODOMETRY_POSE_FRAME_FRD 2
#define VEHICLE_ODOMETRY_VELOCITY_FRAME_UNKNOWN 0
#define VEHICLE_ODOMETRY_VELOCITY_FRAME_NED 1
#define VEHICLE_ODOMETRY_VELOCITY_FRAME_FRD 2
#define VEHICLE_ODOMETRY_VELOCITY_FRAME_BODY_FRD 3
#endif

#define PX4_FIELDS_vehicle_odometry "vehicle_odometry:uint64_t timestamp;uint64_t timestamp_sample;float[3] position;float[4] q;float[3] velocity;float[3] angular_velocity;float[3] position_variance;float[3] orientation_variance;float[3] velocity_variance;uint8_t pose_frame;uint8_t velocity_frame;uint8_t reset_counter;int8_t quality;uint8_t[4] _padding0;"

PX4_TOPIC(vehicle_odometry, vehicle_odometry_s, 112, 988836982u, PX4_FIELDS_vehicle_odometry)
PX4_TOPIC(vehicle_mocap_odometry, vehicle_odometry_s, 112, 988836982u, PX4_FIELDS_vehicle_odometry)
PX4_TOPIC(vehicle_visual_odometry, vehicle_odometry_s, 112, 988836982u, PX4_FIELDS_vehicle_odometry)
PX4_TOPIC(estimator_odometry, vehicle_odometry_s, 112, 988836982u, PX4_FIELDS_vehicle_odometry)
