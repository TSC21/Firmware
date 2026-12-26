// Generated from msg/versioned/SetpointConfig.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct setpoint_config_s {
	uint64_t timestamp; ///< [us] Time since system start
	uint16_t type; ///< [@enum TYPE] setpoint type (corresponding to one or more setpoint messages)
	uint16_t timeout_ms; ///< Configure setpoint timeout. If no setpoint received for this time, PX4 switches to the registered fallback mode, or triggers a failsafe. 0 disables the timeout (unresponsive modes still trigger a timeout through arming checks).
	uint8_t source_id; ///< nav_state of the mode
	bool should_apply; ///< if true: apply as current setpoint configuration (mode should be active). If false: setpoint configuration is not changed (can be used to check if a setpoint can be used with the current vehicle configuration).
	uint8_t _padding0[2];
#ifdef __cplusplus

	static constexpr uint32_t MESSAGE_VERSION = 0;
	static constexpr uint16_t TYPE_INVALID = 0;
	static constexpr uint16_t TYPE_DIRECT_ACTUATORS = 1; ///< ActuatorMotors and ActuatorServos
	static constexpr uint16_t TYPE_MULTICOPTER_GOTO = 2; ///< GotoSetpoint
	static constexpr uint16_t TYPE_FIXEDWING_LATERAL_LONGITUDINAL = 3; ///< FixedWingLateralSetpoint and FixedWingLongitudinalSetpoint
	static constexpr uint16_t TYPE_TRAJECTORY = 4; ///< TrajectorySetpoint
	static constexpr uint16_t TYPE_RATES = 5; ///< VehicleRatesSetpoint
	static constexpr uint16_t TYPE_ATTITUDE = 6; ///< VehicleAttitudeSetpoint
	static constexpr uint16_t TYPE_SURFACE_VEHICLE_POSITION = 7; ///< SurfaceVehiclePositionSetpoint
	static constexpr uint16_t TYPE_SURFACE_VEHICLE_SPEED_ATTITUDE = 8; ///< SurfaceVehicleSpeedSetpoint and SurfaceVehicleAttitudeSetpoint
	static constexpr uint16_t TYPE_SURFACE_VEHICLE_SPEED_RATE = 9; ///< SurfaceVehicleSpeedSetpoint and SurfaceVehicleRateSetpoint
	static constexpr uint16_t TYPE_SURFACE_VEHICLE_SPEED_STEERING = 10; ///< SurfaceVehicleSpeedSetpoint and SurfaceVehicleSteeringSetpoint
	static constexpr uint16_t TYPE_SURFACE_VEHICLE_THRUST_ATTITUDE = 11; ///< SurfaceVehicleThrustSetpoint and SurfaceVehicleAttitudeSetpoint
	static constexpr uint16_t TYPE_SURFACE_VEHICLE_THRUST_RATE = 12; ///< SurfaceVehicleThrustSetpoint and SurfaceVehicleRateSetpoint
	static constexpr uint16_t TYPE_SURFACE_VEHICLE_THRUST_STEERING = 13; ///< SurfaceVehicleThrustSetpoint and SurfaceVehicleSteeringSetpoint
	static constexpr uint16_t TYPE_TRAJECTORY_6DOF = 14; ///< TrajectorySetpoint6dof
	static constexpr uint16_t TYPE_THRUST_AND_TORQUE = 15; ///< VehicleThrustSetpoint and VehicleTorqueSetpoint
	static constexpr uint16_t TYPE_POSITION_TRIPLET = 16; ///< PositionSetpointTriplet
#endif
};

PX4_MESSAGES_END

#ifndef __cplusplus
#define SETPOINT_CONFIG_MESSAGE_VERSION 0
#define SETPOINT_CONFIG_TYPE_INVALID 0
#define SETPOINT_CONFIG_TYPE_DIRECT_ACTUATORS 1
#define SETPOINT_CONFIG_TYPE_MULTICOPTER_GOTO 2
#define SETPOINT_CONFIG_TYPE_FIXEDWING_LATERAL_LONGITUDINAL 3
#define SETPOINT_CONFIG_TYPE_TRAJECTORY 4
#define SETPOINT_CONFIG_TYPE_RATES 5
#define SETPOINT_CONFIG_TYPE_ATTITUDE 6
#define SETPOINT_CONFIG_TYPE_SURFACE_VEHICLE_POSITION 7
#define SETPOINT_CONFIG_TYPE_SURFACE_VEHICLE_SPEED_ATTITUDE 8
#define SETPOINT_CONFIG_TYPE_SURFACE_VEHICLE_SPEED_RATE 9
#define SETPOINT_CONFIG_TYPE_SURFACE_VEHICLE_SPEED_STEERING 10
#define SETPOINT_CONFIG_TYPE_SURFACE_VEHICLE_THRUST_ATTITUDE 11
#define SETPOINT_CONFIG_TYPE_SURFACE_VEHICLE_THRUST_RATE 12
#define SETPOINT_CONFIG_TYPE_SURFACE_VEHICLE_THRUST_STEERING 13
#define SETPOINT_CONFIG_TYPE_TRAJECTORY_6DOF 14
#define SETPOINT_CONFIG_TYPE_THRUST_AND_TORQUE 15
#define SETPOINT_CONFIG_TYPE_POSITION_TRIPLET 16
#endif

#define PX4_FIELDS_setpoint_config "setpoint_config:uint64_t timestamp;uint16_t type;uint16_t timeout_ms;uint8_t source_id;bool should_apply;uint8_t[2] _padding0;"

PX4_TOPIC(setpoint_config, setpoint_config_s, 16, 2119341206u, PX4_FIELDS_setpoint_config)
