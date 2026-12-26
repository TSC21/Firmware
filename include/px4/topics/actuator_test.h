// Generated from msg/ActuatorTest.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct actuator_test_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	float value; ///< range: [-1, 1], where 1 means maximum positive output,
	uint32_t timeout_ms; ///< timeout in ms after which to exit test mode (if 0, do not time out)
	uint16_t function; ///< actuator output function
	uint8_t action; ///< one of ACTION_*
	uint8_t _padding0[5];
#ifdef __cplusplus

	static constexpr uint8_t ACTION_RELEASE_CONTROL = 0; ///< exit test mode for the given function
	static constexpr uint8_t ACTION_DO_CONTROL = 1; ///< enable actuator test mode
	static constexpr uint8_t FUNCTION_MOTOR1 = 101;
	static constexpr uint8_t MAX_NUM_MOTORS = 12;
	static constexpr uint8_t FUNCTION_SERVO1 = 201;
	static constexpr uint8_t MAX_NUM_SERVOS = 15;
	static constexpr uint8_t ORB_QUEUE_LENGTH = 16; ///< >= MAX_NUM_MOTORS to support code in esc_calibration
#endif
};

PX4_MESSAGES_END

#ifndef __cplusplus
#define ACTUATOR_TEST_ACTION_RELEASE_CONTROL 0
#define ACTUATOR_TEST_ACTION_DO_CONTROL 1
#define ACTUATOR_TEST_FUNCTION_MOTOR1 101
#define ACTUATOR_TEST_MAX_NUM_MOTORS 12
#define ACTUATOR_TEST_FUNCTION_SERVO1 201
#define ACTUATOR_TEST_MAX_NUM_SERVOS 15
#define ACTUATOR_TEST_ORB_QUEUE_LENGTH 16
#endif

#define PX4_FIELDS_actuator_test "actuator_test:uint64_t timestamp;float value;uint32_t timeout_ms;uint16_t function;uint8_t action;uint8_t[5] _padding0;"

PX4_TOPIC(actuator_test, actuator_test_s, 24, 1462833159u, PX4_FIELDS_actuator_test)
