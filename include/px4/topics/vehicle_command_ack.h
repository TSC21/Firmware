// Generated from msg/versioned/VehicleCommandAck.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct vehicle_command_ack_s {
	uint64_t timestamp; ///< [us] time since system start
	uint32_t command; ///< [-] Command that is being acknowledged
	int32_t result_param2; ///< [enum ARM_AUTH_DENIED_REASON] Additional parameter of the result, example: which parameter of MAV_CMD_NAV_WAYPOINT caused it to be denied, or what ARM_AUTH_DENIED_REASON
	uint32_t target_system; ///< [-] Target system
	uint16_t target_component; ///< Target component / mode executor
	uint8_t result; ///< [@enum VEHICLE_CMD_RESULT] Command result
	uint8_t result_param1; ///< [-] Can be set with the reason why the command was denied, or the progress percentage when result is MAV_RESULT_IN_PROGRESS (%)
	bool from_external; ///< Indicates if the command came from an external source
	uint8_t _padding0[7];
#ifdef __cplusplus

	static constexpr uint32_t MESSAGE_VERSION = 2;
	static constexpr uint8_t ORB_QUEUE_LENGTH = 8;
	static constexpr uint8_t VEHICLE_CMD_RESULT_ACCEPTED = 0; ///< Command ACCEPTED and EXECUTED
	static constexpr uint8_t VEHICLE_CMD_RESULT_TEMPORARILY_REJECTED = 1; ///< Command TEMPORARY REJECTED/DENIED
	static constexpr uint8_t VEHICLE_CMD_RESULT_DENIED = 2; ///< Command PERMANENTLY DENIED
	static constexpr uint8_t VEHICLE_CMD_RESULT_UNSUPPORTED = 3; ///< Command UNKNOWN/UNSUPPORTED
	static constexpr uint8_t VEHICLE_CMD_RESULT_FAILED = 4; ///< Command executed, but failed
	static constexpr uint8_t VEHICLE_CMD_RESULT_IN_PROGRESS = 5; ///< Command being executed
	static constexpr uint8_t VEHICLE_CMD_RESULT_CANCELLED = 6; ///< Command Canceled
	static constexpr uint8_t VEHICLE_CMD_RESULT_COMMAND_LONG_ONLY = 7; ///< Command is only accepted when sent as a COMMAND_LONG
	static constexpr uint8_t VEHICLE_CMD_RESULT_COMMAND_INT_ONLY = 8; ///< Command is only accepted when sent as a COMMAND_INT
	static constexpr uint8_t VEHICLE_CMD_RESULT_UNSUPPORTED_MAV_FRAME = 9; ///< Command does not support specified frame
	static constexpr uint16_t ARM_AUTH_DENIED_REASON_GENERIC = 0;
	static constexpr uint16_t ARM_AUTH_DENIED_REASON_NONE = 1;
	static constexpr uint16_t ARM_AUTH_DENIED_REASON_INVALID_WAYPOINT = 2;
	static constexpr uint16_t ARM_AUTH_DENIED_REASON_TIMEOUT = 3;
	static constexpr uint16_t ARM_AUTH_DENIED_REASON_AIRSPACE_IN_USE = 4;
	static constexpr uint16_t ARM_AUTH_DENIED_REASON_BAD_WEATHER = 5;
#endif
};

PX4_MESSAGES_END

#ifndef __cplusplus
#define VEHICLE_COMMAND_ACK_MESSAGE_VERSION 2
#define VEHICLE_COMMAND_ACK_ORB_QUEUE_LENGTH 8
#define VEHICLE_COMMAND_ACK_VEHICLE_CMD_RESULT_ACCEPTED 0
#define VEHICLE_COMMAND_ACK_VEHICLE_CMD_RESULT_TEMPORARILY_REJECTED 1
#define VEHICLE_COMMAND_ACK_VEHICLE_CMD_RESULT_DENIED 2
#define VEHICLE_COMMAND_ACK_VEHICLE_CMD_RESULT_UNSUPPORTED 3
#define VEHICLE_COMMAND_ACK_VEHICLE_CMD_RESULT_FAILED 4
#define VEHICLE_COMMAND_ACK_VEHICLE_CMD_RESULT_IN_PROGRESS 5
#define VEHICLE_COMMAND_ACK_VEHICLE_CMD_RESULT_CANCELLED 6
#define VEHICLE_COMMAND_ACK_VEHICLE_CMD_RESULT_COMMAND_LONG_ONLY 7
#define VEHICLE_COMMAND_ACK_VEHICLE_CMD_RESULT_COMMAND_INT_ONLY 8
#define VEHICLE_COMMAND_ACK_VEHICLE_CMD_RESULT_UNSUPPORTED_MAV_FRAME 9
#define VEHICLE_COMMAND_ACK_ARM_AUTH_DENIED_REASON_GENERIC 0
#define VEHICLE_COMMAND_ACK_ARM_AUTH_DENIED_REASON_NONE 1
#define VEHICLE_COMMAND_ACK_ARM_AUTH_DENIED_REASON_INVALID_WAYPOINT 2
#define VEHICLE_COMMAND_ACK_ARM_AUTH_DENIED_REASON_TIMEOUT 3
#define VEHICLE_COMMAND_ACK_ARM_AUTH_DENIED_REASON_AIRSPACE_IN_USE 4
#define VEHICLE_COMMAND_ACK_ARM_AUTH_DENIED_REASON_BAD_WEATHER 5
#endif

#define PX4_FIELDS_vehicle_command_ack "vehicle_command_ack:uint64_t timestamp;uint32_t command;int32_t result_param2;uint32_t target_system;uint16_t target_component;uint8_t result;uint8_t result_param1;bool from_external;uint8_t[7] _padding0;"

PX4_TOPIC(vehicle_command_ack, vehicle_command_ack_s, 32, 720933845u, PX4_FIELDS_vehicle_command_ack)
