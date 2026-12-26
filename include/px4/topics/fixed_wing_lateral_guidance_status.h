// Generated from msg/FixedWingLateralGuidanceStatus.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct fixed_wing_lateral_guidance_status_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	float course_setpoint; ///< [rad] [@range -pi, pi] Desired direction of travel over ground w.r.t (true) North. Set by guidance law
	float lateral_acceleration_ff; ///< [m/s^2] [FRD] lateral acceleration demand only for maintaining curvature
	float bearing_feas; ///< [@range 0,1] bearing feasibility
	float bearing_feas_on_track; ///< [@range 0,1] on-track bearing feasibility
	float signed_track_error; ///< [m] signed track error
	float track_error_bound; ///< [m] track error bound
	float switch_distance; ///< [m] [@range 0, INF] [@invalid NaN] distance from the current waypoint at which the navigator should advance to the next one (turn anticipation). If below NAV_ACC_RAD, the parameter value is used instead.
	float adapted_period; ///< [s] adapted period (if auto-tuning enabled)
	uint8_t wind_est_valid; ///< [boolean] true = wind estimate is valid and/or being used by controller (also indicates if wind estimate usage is disabled despite being valid)
	uint8_t _padding0[7];
};

PX4_MESSAGES_END

#define PX4_FIELDS_fixed_wing_lateral_guidance_status "fixed_wing_lateral_guidance_status:uint64_t timestamp;float course_setpoint;float lateral_acceleration_ff;float bearing_feas;float bearing_feas_on_track;float signed_track_error;float track_error_bound;float switch_distance;float adapted_period;uint8_t wind_est_valid;uint8_t[7] _padding0;"

PX4_TOPIC(fixed_wing_lateral_guidance_status, fixed_wing_lateral_guidance_status_s, 48, 100770467u, PX4_FIELDS_fixed_wing_lateral_guidance_status)
