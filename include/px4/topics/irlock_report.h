// Generated from msg/IrlockReport.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct irlock_report_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	float pos_x; ///< tan(theta), where theta is the angle between the target and the camera center of projection in camera x-axis
	float pos_y; ///< tan(theta), where theta is the angle between the target and the camera center of projection in camera y-axis
	float size_x; ///< /** size of target along camera x-axis in units of tan(theta) *
	float size_y; ///< /** size of target along camera y-axis in units of tan(theta) *
	uint16_t signature;
	uint8_t _padding0[6];
};

PX4_MESSAGES_END

#define PX4_FIELDS_irlock_report "irlock_report:uint64_t timestamp;float pos_x;float pos_y;float size_x;float size_y;uint16_t signature;uint8_t[6] _padding0;"

PX4_TOPIC(irlock_report, irlock_report_s, 32, 3014084234u, PX4_FIELDS_irlock_report)
