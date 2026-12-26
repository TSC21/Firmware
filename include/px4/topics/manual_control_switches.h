// Generated from msg/ManualControlSwitches.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct manual_control_switches_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	uint64_t timestamp_sample; ///< the timestamp of the raw data (microseconds)
	uint32_t switch_changes; ///< number of switch changes
	uint8_t mode_slot; ///< the slot a specific model selector is in
	uint8_t arm_switch; ///< arm/disarm switch: _DISARMED_, ARMED
	uint8_t return_switch; ///< Return mode 2 position switch (mandatory): _NORMAL_, RETURN
	uint8_t loiter_switch; ///< loiter 2 position switch (optional): _MISSION_, LOITER
	uint8_t offboard_switch; ///< offboard 2 position switch (optional): _NORMAL_, OFFBOARD
	uint8_t kill_switch; ///< throttle kill: _NORMAL_, KILL
	uint8_t termination_switch; ///< trigger termination which cannot be undone
	uint8_t gear_switch; ///< landing gear switch: _DOWN_, UP
	uint8_t transition_switch; ///< VTOL transition switch: _HOVER, FORWARD_FLIGHT
	uint8_t photo_switch; ///< Photo trigger switch
	uint8_t video_switch; ///< Photo trigger switch
	uint8_t engage_main_motor_switch; ///< Engage the main motor (for helicopters)
	uint8_t payload_power_switch; ///< Payload power switch
	uint8_t _padding0[7];
#ifdef __cplusplus

	static constexpr uint8_t SWITCH_POS_NONE = 0; ///< switch is not mapped
	static constexpr uint8_t SWITCH_POS_ON = 1; ///< switch activated (value = 1)
	static constexpr uint8_t SWITCH_POS_MIDDLE = 2; ///< middle position (value = 0)
	static constexpr uint8_t SWITCH_POS_OFF = 3; ///< switch not activated (value = -1)
	static constexpr uint8_t MODE_SLOT_NONE = 0; ///< no mode slot assigned
	static constexpr uint8_t MODE_SLOT_1 = 1; ///< mode slot 1 selected
	static constexpr uint8_t MODE_SLOT_2 = 2; ///< mode slot 2 selected
	static constexpr uint8_t MODE_SLOT_3 = 3; ///< mode slot 3 selected
	static constexpr uint8_t MODE_SLOT_4 = 4; ///< mode slot 4 selected
	static constexpr uint8_t MODE_SLOT_5 = 5; ///< mode slot 5 selected
	static constexpr uint8_t MODE_SLOT_6 = 6; ///< mode slot 6 selected
	static constexpr uint8_t MODE_SLOT_NUM = 6; ///< number of slots
#endif
};

PX4_MESSAGES_END

#ifndef __cplusplus
#define MANUAL_CONTROL_SWITCHES_SWITCH_POS_NONE 0
#define MANUAL_CONTROL_SWITCHES_SWITCH_POS_ON 1
#define MANUAL_CONTROL_SWITCHES_SWITCH_POS_MIDDLE 2
#define MANUAL_CONTROL_SWITCHES_SWITCH_POS_OFF 3
#define MANUAL_CONTROL_SWITCHES_MODE_SLOT_NONE 0
#define MANUAL_CONTROL_SWITCHES_MODE_SLOT_1 1
#define MANUAL_CONTROL_SWITCHES_MODE_SLOT_2 2
#define MANUAL_CONTROL_SWITCHES_MODE_SLOT_3 3
#define MANUAL_CONTROL_SWITCHES_MODE_SLOT_4 4
#define MANUAL_CONTROL_SWITCHES_MODE_SLOT_5 5
#define MANUAL_CONTROL_SWITCHES_MODE_SLOT_6 6
#define MANUAL_CONTROL_SWITCHES_MODE_SLOT_NUM 6
#endif

#define PX4_FIELDS_manual_control_switches "manual_control_switches:uint64_t timestamp;uint64_t timestamp_sample;uint32_t switch_changes;uint8_t mode_slot;uint8_t arm_switch;uint8_t return_switch;uint8_t loiter_switch;uint8_t offboard_switch;uint8_t kill_switch;uint8_t termination_switch;uint8_t gear_switch;uint8_t transition_switch;uint8_t photo_switch;uint8_t video_switch;uint8_t engage_main_motor_switch;uint8_t payload_power_switch;uint8_t[7] _padding0;"

PX4_TOPIC(manual_control_switches, manual_control_switches_s, 40, 1729246715u, PX4_FIELDS_manual_control_switches)
