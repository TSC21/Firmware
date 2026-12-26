// Generated from msg/SurfaceVehicleSpeedStatus.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct surface_vehicle_speed_status_s {
	uint64_t timestamp; ///< [us] Time since system start
	float measured_speed_body_x; ///< [m/s] [@range -inf (Backwards), inf (Forwards)] [@frame Body] Measured speed along the body X axis
	float adjusted_speed_body_x_setpoint; ///< [m/s] [@range -inf (Backwards), inf (Forwards)] [@frame Body] Speed setpoint along the body X axis that is being tracked (Applied slew rates)
	float pid_thrust_body_x_integral; ///< [-] [@range -1, 1] Integral of the PID for the closed loop controller of the speed along the body X axis
	float measured_speed_body_y; ///< [m/s] [@range -inf (Left), inf (Right)] [@frame Body] [@invalid NaN If not omnidirectional] Omnidirectional vehicles only: Measured speed along the body Y axis
	float adjusted_speed_body_y_setpoint; ///< [m/s] [@range -inf (Left), inf (Right)] [@frame Body] [@invalid NaN If not omnidirectional] Omnidirectional vehicles only: Speed setpoint along the body Y axis that is being tracked (Applied slew rates)
	float pid_thrust_body_y_integral; ///< [-] [@range -1, 1] [@invalid NaN If not omnidirectional] Omnidirectional vehicles only: Integral of the PID for the closed loop controller of the speed along the body Y axis
};

PX4_MESSAGES_END

#define PX4_FIELDS_surface_vehicle_speed_status "surface_vehicle_speed_status:uint64_t timestamp;float measured_speed_body_x;float adjusted_speed_body_x_setpoint;float pid_thrust_body_x_integral;float measured_speed_body_y;float adjusted_speed_body_y_setpoint;float pid_thrust_body_y_integral;"

PX4_TOPIC(surface_vehicle_speed_status, surface_vehicle_speed_status_s, 32, 391998848u, PX4_FIELDS_surface_vehicle_speed_status)
