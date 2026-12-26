// Generated from msg/FigureEightStatus.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct figure_eight_status_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	float major_radius; ///< Major axis radius of the figure eight [m]. Positive values orbit clockwise, negative values orbit counter-clockwise.
	float minor_radius; ///< Minor axis radius of the figure eight [m].
	float orientation; ///< Orientation of the major axis of the figure eight [rad].
	int32_t x; ///< X coordinate of center point. Coordinate system depends on frame field: local = x position in meters * 1e4, global = latitude in degrees * 1e7.
	int32_t y; ///< Y coordinate of center point. Coordinate system depends on frame field: local = y position in meters * 1e4, global = latitude in degrees * 1e7.
	float z; ///< Altitude of center point. Coordinate system depends on frame field.
	uint8_t frame; ///< The coordinate system of the fields: x, y, z.
	uint8_t _padding0[7];
};

PX4_MESSAGES_END

#define PX4_FIELDS_figure_eight_status "figure_eight_status:uint64_t timestamp;float major_radius;float minor_radius;float orientation;int32_t x;int32_t y;float z;uint8_t frame;uint8_t[7] _padding0;"

PX4_TOPIC(figure_eight_status, figure_eight_status_s, 40, 3156526641u, PX4_FIELDS_figure_eight_status)
