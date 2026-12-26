// Generated from msg/ControlAllocatorStatus.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct control_allocator_status_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	float unallocated_torque[3]; ///< Unallocated torque. Equal to 0 if the setpoint was achieved.
	float unallocated_thrust[3]; ///< Unallocated thrust. Equal to 0 if the setpoint was achieved.
	uint16_t handled_motor_failure_mask; ///< Bitmask of failed motors that were removed from the allocation / effectiveness matrix. Not necessarily identical to the report from FailureDetector
	uint16_t motor_stop_mask; ///< Bitmaks of motors stopped by failure injection
	bool torque_setpoint_achieved; ///< Boolean indicating whether the 3D torque setpoint was correctly allocated to actuators. 0 if not achieved, 1 if achieved.
	bool thrust_setpoint_achieved; ///< Boolean indicating whether the 3D thrust setpoint was correctly allocated to actuators. 0 if not achieved, 1 if achieved.
	int8_t actuator_saturation[16]; ///< Indicates actuator saturation status.
	bool actuator_group_preflight_check_active; ///< True while an actuator group preflight check (VEHICLE_CMD_ACTUATOR_GROUP_TEST) is overriding the torque/thrust setpoint or collective-tilt
	uint8_t _padding0[1];
#ifdef __cplusplus

	static constexpr int8_t ACTUATOR_SATURATION_OK = 0; ///< The actuator is not saturated
	static constexpr int8_t ACTUATOR_SATURATION_UPPER_DYN = 1; ///< The actuator is saturated (with a value <= the desired value) because it cannot increase its value faster
	static constexpr int8_t ACTUATOR_SATURATION_UPPER = 2; ///< The actuator is saturated (with a value <= the desired value) because it has reached its maximum value
	static constexpr int8_t ACTUATOR_SATURATION_LOWER_DYN = -1; ///< The actuator is saturated (with a value >= the desired value) because it cannot decrease its value faster
	static constexpr int8_t ACTUATOR_SATURATION_LOWER = -2; ///< The actuator is saturated (with a value >= the desired value) because it has reached its minimum value
#endif
};

PX4_MESSAGES_END

#ifndef __cplusplus
#define CONTROL_ALLOCATOR_STATUS_ACTUATOR_SATURATION_OK 0
#define CONTROL_ALLOCATOR_STATUS_ACTUATOR_SATURATION_UPPER_DYN 1
#define CONTROL_ALLOCATOR_STATUS_ACTUATOR_SATURATION_UPPER 2
#define CONTROL_ALLOCATOR_STATUS_ACTUATOR_SATURATION_LOWER_DYN -1
#define CONTROL_ALLOCATOR_STATUS_ACTUATOR_SATURATION_LOWER -2
#endif

#define PX4_FIELDS_control_allocator_status "control_allocator_status:uint64_t timestamp;float[3] unallocated_torque;float[3] unallocated_thrust;uint16_t handled_motor_failure_mask;uint16_t motor_stop_mask;bool torque_setpoint_achieved;bool thrust_setpoint_achieved;int8_t[16] actuator_saturation;bool actuator_group_preflight_check_active;uint8_t[1] _padding0;"

PX4_TOPIC(control_allocator_status, control_allocator_status_s, 56, 2282433267u, PX4_FIELDS_control_allocator_status)
