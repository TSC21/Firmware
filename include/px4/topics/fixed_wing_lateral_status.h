// Generated from msg/FixedWingLateralStatus.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct fixed_wing_lateral_status_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	float lateral_acceleration_setpoint; ///< [m/s^2] [FRD] resultant lateral acceleration setpoint
	float can_run_factor; ///< [norm] [@range 0, 1] estimate of certainty of the correct functionality of the npfg roll setpoint
};

PX4_MESSAGES_END

#define PX4_FIELDS_fixed_wing_lateral_status "fixed_wing_lateral_status:uint64_t timestamp;float lateral_acceleration_setpoint;float can_run_factor;"

PX4_TOPIC(fixed_wing_lateral_status, fixed_wing_lateral_status_s, 16, 3708645992u, PX4_FIELDS_fixed_wing_lateral_status)
