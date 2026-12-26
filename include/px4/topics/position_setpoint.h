// Generated from msg/PositionSetpoint.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct position_setpoint_s {
	uint64_t timestamp; ///< [us] Time since system start
	double lat; ///< [deg] Latitude
	double lon; ///< [deg] Longitude
	float vx; ///< [m/s] [@frame NED] Velocity setpoint along the north axis
	float vy; ///< [m/s] [@frame NED] Velocity setpoint along the east axis
	float vz; ///< [m/s] [@frame NED] Velocity setpoint along the down axis
	float alt; ///< [m] [@invalid NaN If unused] Altitude setpoint, in the reference given by alt_ref
	float yaw; ///< [rad] [@range -pi, pi] [@invalid NaN Leave to flight task] Heading setpoint, only used in hover
	float loiter_radius; ///< [m] [@range 0, INF] Loiter major axis radius
	float loiter_minor_radius; ///< [m] [@range 0, INF] Loiter minor axis radius (used for non-circular loiter shapes)
	float loiter_orientation; ///< [rad] [@range -pi, pi] Orientation of the loiter major axis with respect to true north
	float acceptance_radius; ///< [m] Horizontal acceptance radius
	float alt_acceptance_radius; ///< [m] [@invalid NaN Let the navigator and guidance choose] Vertical acceptance radius
	float course; ///< [rad] [@range -pi, pi] [@invalid NaN If unused] Course setpoint: desired direction of motion over the ground
	float cruising_speed; ///< [m/s] [@invalid NaN or non-positive to use the default] Generally desired cruising speed (not a hard constraint)
	float cruising_throttle; ///< [-] [@range 0, 1] [@invalid NaN or negative to use the default] Generally desired cruising throttle (not a hard constraint), only has an effect for rover
	bool valid; ///< True if the setpoint is valid
	uint8_t type; ///< [@enum SETPOINT_TYPE] Setpoint type, adjusts the behavior of the position controller
	uint8_t alt_ref; ///< [@enum ALT_REF] Reference of alt. An unset reference means the setpoint has no valid altitude
	bool loiter_direction_counter_clockwise; ///< Loiter direction is clockwise by default and can be changed using this field
	uint8_t loiter_pattern; ///< [@enum LOITER_TYPE] Loiter pattern to follow
	bool gliding_enabled; ///< Commands the vehicle to glide if the capability is available (fixed-wing only)
	uint8_t _padding0[6];
#ifdef __cplusplus

	static constexpr uint8_t SETPOINT_TYPE_POSITION = 0; ///< Position setpoint
	static constexpr uint8_t SETPOINT_TYPE_VELOCITY = 1; ///< Velocity setpoint
	static constexpr uint8_t SETPOINT_TYPE_LOITER = 2; ///< Loiter setpoint
	static constexpr uint8_t SETPOINT_TYPE_TAKEOFF = 3; ///< Takeoff setpoint
	static constexpr uint8_t SETPOINT_TYPE_LAND = 4; ///< Land setpoint, altitude must be ignored, descend until landing
	static constexpr uint8_t SETPOINT_TYPE_IDLE = 5; ///< Do nothing, switch off motors or keep at idle speed (multicopter)
	static constexpr uint8_t ALT_REF_UNSET = 0; ///< Not set: alt is not valid
	static constexpr uint8_t ALT_REF_AMSL = 1; ///< Above mean sea level
	static constexpr uint8_t ALT_REF_TERRAIN = 2; ///< Above the terrain below the vehicle, which follows the terrain along the whole leg
	static constexpr uint8_t LOITER_TYPE_ORBIT = 0; ///< Circular pattern
	static constexpr uint8_t LOITER_TYPE_FIGUREEIGHT = 1; ///< Pattern resembling an 8
#endif
};

PX4_MESSAGES_END

#ifndef __cplusplus
#define POSITION_SETPOINT_SETPOINT_TYPE_POSITION 0
#define POSITION_SETPOINT_SETPOINT_TYPE_VELOCITY 1
#define POSITION_SETPOINT_SETPOINT_TYPE_LOITER 2
#define POSITION_SETPOINT_SETPOINT_TYPE_TAKEOFF 3
#define POSITION_SETPOINT_SETPOINT_TYPE_LAND 4
#define POSITION_SETPOINT_SETPOINT_TYPE_IDLE 5
#define POSITION_SETPOINT_ALT_REF_UNSET 0
#define POSITION_SETPOINT_ALT_REF_AMSL 1
#define POSITION_SETPOINT_ALT_REF_TERRAIN 2
#define POSITION_SETPOINT_LOITER_TYPE_ORBIT 0
#define POSITION_SETPOINT_LOITER_TYPE_FIGUREEIGHT 1
#endif

#define PX4_FIELDS_position_setpoint "position_setpoint:uint64_t timestamp;double lat;double lon;float vx;float vy;float vz;float alt;float yaw;float loiter_radius;float loiter_minor_radius;float loiter_orientation;float acceptance_radius;float alt_acceptance_radius;float course;float cruising_speed;float cruising_throttle;bool valid;uint8_t type;uint8_t alt_ref;bool loiter_direction_counter_clockwise;uint8_t loiter_pattern;bool gliding_enabled;uint8_t[6] _padding0;"

PX4_TOPIC(position_setpoint, position_setpoint_s, 88, 3454468397u, PX4_FIELDS_position_setpoint)
