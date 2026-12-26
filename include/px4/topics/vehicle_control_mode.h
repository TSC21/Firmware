// Generated from msg/VehicleControlMode.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct vehicle_control_mode_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	bool flag_armed; ///< synonym for actuator_armed.armed
	bool flag_multicopter_position_control_enabled;
	bool flag_control_manual_enabled; ///< true if manual input is mixed in
	bool flag_control_auto_enabled; ///< true if onboard autopilot should act
	bool flag_control_offboard_enabled; ///< true if offboard control should be used
	bool flag_control_position_enabled; ///< true if position is controlled
	bool flag_control_velocity_enabled; ///< true if horizontal velocity (implies direction) is controlled
	bool flag_control_altitude_enabled; ///< true if altitude is controlled
	bool flag_control_climb_rate_enabled; ///< true if climb rate is controlled
	bool flag_control_attitude_enabled; ///< true if attitude stabilization is mixed in
	bool flag_control_rates_enabled; ///< true if rates are stabilized
	bool flag_control_allocation_enabled; ///< true if control allocation is enabled
	uint8_t _padding0[4];
};

PX4_MESSAGES_END

#define PX4_FIELDS_vehicle_control_mode "vehicle_control_mode:uint64_t timestamp;bool flag_armed;bool flag_multicopter_position_control_enabled;bool flag_control_manual_enabled;bool flag_control_auto_enabled;bool flag_control_offboard_enabled;bool flag_control_position_enabled;bool flag_control_velocity_enabled;bool flag_control_altitude_enabled;bool flag_control_climb_rate_enabled;bool flag_control_attitude_enabled;bool flag_control_rates_enabled;bool flag_control_allocation_enabled;uint8_t[4] _padding0;"

PX4_TOPIC(vehicle_control_mode, vehicle_control_mode_s, 24, 525093463u, PX4_FIELDS_vehicle_control_mode)
