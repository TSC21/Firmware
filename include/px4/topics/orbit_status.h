// Generated from msg/OrbitStatus.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct orbit_status_s {
	uint64_t timestamp; ///< [us] Time since system start
	double x; ///< X coordinate of center point. Coordinate system depends on frame field: `local = x position in meters * 1e4`, `global = latitude in degrees * 1e7`.
	double y; ///< Y coordinate of center point. Coordinate system depends on frame field: `local = y position in meters * 1e4`, `global = longitude in degrees * 1e7`.
	float radius; ///< [m] Radius of the orbit circle. Positive values orbit clockwise, negative values orbit counter-clockwise.
	float z; ///< Altitude of center point. Coordinate system depends on frame field.
	uint8_t frame; ///< [@enum FRAME] The coordinate system of the fields: x, y, z
	uint8_t yaw_behaviour; ///< [@enum ORBIT_YAW_BEHAVIOUR]
	uint8_t _padding0[6];
#ifdef __cplusplus

	static constexpr uint8_t FRAME_GLOBAL = 0; ///< WGS84 global frame, MSL altitude. x/y = latitude/longitude (degrees × 1e7)
	static constexpr uint8_t FRAME_LOCAL_NED = 1; ///< Local NED frame. x/y = north/east position (meters × 1e4)
	static constexpr uint8_t FRAME_GLOBAL_RELATIVE_ALT = 3; ///< WGS84 global frame, altitude above home. x/y = latitude/longitude (degrees × 1e7)
	static constexpr uint8_t FRAME_GLOBAL_TERRAIN_ALT = 10; ///< WGS84 global frame, altitude above terrain. x/y = latitude/longitude (degrees × 1e7)
	static constexpr uint8_t ORBIT_YAW_BEHAVIOUR_HOLD_FRONT_TO_CIRCLE_CENTER = 0; ///< Vehicle front points to the center (default).
	static constexpr uint8_t ORBIT_YAW_BEHAVIOUR_HOLD_INITIAL_HEADING = 1; ///< Vehicle front holds heading when message received.
	static constexpr uint8_t ORBIT_YAW_BEHAVIOUR_UNCONTROLLED = 2; ///< Yaw uncontrolled.
	static constexpr uint8_t ORBIT_YAW_BEHAVIOUR_HOLD_FRONT_TANGENT_TO_CIRCLE = 3; ///< Vehicle front follows flight path (tangential to circle).
	static constexpr uint8_t ORBIT_YAW_BEHAVIOUR_RC_CONTROLLED = 4; ///< Yaw controlled by RC input.
	static constexpr uint8_t ORBIT_YAW_BEHAVIOUR_UNCHANGED = 5; ///< Vehicle uses current yaw behaviour (unchanged). The vehicle-default yaw behaviour is used if this value is specified when orbit is first commanded.
#endif
};

PX4_MESSAGES_END

#ifndef __cplusplus
#define ORBIT_STATUS_FRAME_GLOBAL 0
#define ORBIT_STATUS_FRAME_LOCAL_NED 1
#define ORBIT_STATUS_FRAME_GLOBAL_RELATIVE_ALT 3
#define ORBIT_STATUS_FRAME_GLOBAL_TERRAIN_ALT 10
#define ORBIT_STATUS_ORBIT_YAW_BEHAVIOUR_HOLD_FRONT_TO_CIRCLE_CENTER 0
#define ORBIT_STATUS_ORBIT_YAW_BEHAVIOUR_HOLD_INITIAL_HEADING 1
#define ORBIT_STATUS_ORBIT_YAW_BEHAVIOUR_UNCONTROLLED 2
#define ORBIT_STATUS_ORBIT_YAW_BEHAVIOUR_HOLD_FRONT_TANGENT_TO_CIRCLE 3
#define ORBIT_STATUS_ORBIT_YAW_BEHAVIOUR_RC_CONTROLLED 4
#define ORBIT_STATUS_ORBIT_YAW_BEHAVIOUR_UNCHANGED 5
#endif

#define PX4_FIELDS_orbit_status "orbit_status:uint64_t timestamp;double x;double y;float radius;float z;uint8_t frame;uint8_t yaw_behaviour;uint8_t[6] _padding0;"

PX4_TOPIC(orbit_status, orbit_status_s, 40, 3155271884u, PX4_FIELDS_orbit_status)
