// Generated from msg/versioned/ManualControlSetpoint.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct manual_control_setpoint_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	uint64_t timestamp_sample; ///< the timestamp of the raw data (microseconds)
	uint32_t source_system_id; ///< [@invalid 0] MAVLink system ID of the manual control source
	float roll; ///< move right,   positive roll rotation,  right side down
	float pitch; ///< move forward, negative pitch rotation, nose down
	float yaw; ///< positive yaw rotation,   clockwise when seen top down
	float throttle; ///< move up,      positive thrust,         -1 is minimum available 0% or -100% +1 is 100% thrust
	float flaps; ///< position of flaps switch/knob/lever [-1, 1]
	float aux1;
	float aux2;
	float aux3;
	float aux4;
	float aux5;
	float aux6;
	uint16_t buttons; ///< From uint16 buttons field of Mavlink manual_control message
	bool valid;
	uint8_t data_source;
	uint8_t source_component_id; ///< [@invalid 0] MAVLink component ID of the manual control source
	bool sticks_moving; ///< manual control override request, only gets true if feature is enabled
	uint8_t _padding0[2];
#ifdef __cplusplus

	static constexpr uint32_t MESSAGE_VERSION = 2;
	static constexpr uint8_t SOURCE_UNKNOWN = 0;
	static constexpr uint8_t SOURCE_RC = 1; ///< radio control (input_rc)
	static constexpr uint8_t SOURCE_MAVLINK_0 = 2; ///< mavlink instance 0
	static constexpr uint8_t SOURCE_MAVLINK_1 = 3; ///< mavlink instance 1
	static constexpr uint8_t SOURCE_MAVLINK_2 = 4; ///< mavlink instance 2
	static constexpr uint8_t SOURCE_MAVLINK_3 = 5; ///< mavlink instance 3
	static constexpr uint8_t SOURCE_MAVLINK_4 = 6; ///< mavlink instance 4
	static constexpr uint8_t SOURCE_MAVLINK_5 = 7; ///< mavlink instance 5
#endif
};

PX4_MESSAGES_END

#ifndef __cplusplus
#define MANUAL_CONTROL_SETPOINT_MESSAGE_VERSION 2
#define MANUAL_CONTROL_SETPOINT_SOURCE_UNKNOWN 0
#define MANUAL_CONTROL_SETPOINT_SOURCE_RC 1
#define MANUAL_CONTROL_SETPOINT_SOURCE_MAVLINK_0 2
#define MANUAL_CONTROL_SETPOINT_SOURCE_MAVLINK_1 3
#define MANUAL_CONTROL_SETPOINT_SOURCE_MAVLINK_2 4
#define MANUAL_CONTROL_SETPOINT_SOURCE_MAVLINK_3 5
#define MANUAL_CONTROL_SETPOINT_SOURCE_MAVLINK_4 6
#define MANUAL_CONTROL_SETPOINT_SOURCE_MAVLINK_5 7
#endif

#define PX4_FIELDS_manual_control_setpoint "manual_control_setpoint:uint64_t timestamp;uint64_t timestamp_sample;uint32_t source_system_id;float roll;float pitch;float yaw;float throttle;float flaps;float aux1;float aux2;float aux3;float aux4;float aux5;float aux6;uint16_t buttons;bool valid;uint8_t data_source;uint8_t source_component_id;bool sticks_moving;uint8_t[2] _padding0;"

PX4_TOPIC(manual_control_setpoint, manual_control_setpoint_s, 72, 2988141001u, PX4_FIELDS_manual_control_setpoint)
PX4_TOPIC(manual_control_input, manual_control_setpoint_s, 72, 2988141001u, PX4_FIELDS_manual_control_setpoint)
