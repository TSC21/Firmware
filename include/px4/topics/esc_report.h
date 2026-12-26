// Generated from msg/EscReport.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct esc_report_s {
	uint64_t timestamp; ///< [us] Time since system start
	uint32_t esc_errorcount; ///< [-] Number of reported errors by ESC - if supported
	int32_t esc_rpm; ///< [rpm] Motor RPM, negative for reverse rotation - if supported
	float esc_voltage; ///< [V] Voltage measured from current ESC - if supported
	float esc_current; ///< [A] Current measured from current ESC - if supported
	float esc_temperature; ///< [degC] Temperature measured from current ESC - if supported
	int16_t motor_temperature; ///< [degC] Temperature measured from current motor - if supported
	uint16_t failures; ///< [@enum FAILURE] Bitmask to indicate the internal ESC faults
	uint8_t esc_state; ///< [-] State of ESC - depend on Vendor
	uint8_t actuator_function; ///< [-] Actuator output function (one of Motor1...MotorN)
	int8_t esc_power; ///< [%] [@range 0,100] Applied power (negative values reserved)
	uint8_t _padding0[5];
#ifdef __cplusplus

	static constexpr uint8_t ACTUATOR_FUNCTION_MOTOR1 = 101;
	static constexpr uint8_t ACTUATOR_FUNCTION_MOTOR_MAX = 112; ///< output_functions.yaml Motor.start + Motor.count - 1
	static constexpr uint8_t FAILURE_OVER_CURRENT = 0; ///< (1 << 0)
	static constexpr uint8_t FAILURE_OVER_VOLTAGE = 1; ///< (1 << 1)
	static constexpr uint8_t FAILURE_MOTOR_OVER_TEMPERATURE = 2; ///< (1 << 2)
	static constexpr uint8_t FAILURE_OVER_RPM = 3; ///< (1 << 3)
	static constexpr uint8_t FAILURE_INCONSISTENT_CMD = 4; ///< (1 << 4) Set if ESC received an inconsistent command (i.e out of boundaries)
	static constexpr uint8_t FAILURE_MOTOR_STUCK = 5; ///< (1 << 5)
	static constexpr uint8_t FAILURE_GENERIC = 6; ///< (1 << 6)
	static constexpr uint8_t FAILURE_MOTOR_WARN_TEMPERATURE = 7; ///< (1 << 7)
	static constexpr uint8_t FAILURE_WARN_ESC_TEMPERATURE = 8; ///< (1 << 8)
	static constexpr uint8_t FAILURE_OVER_ESC_TEMPERATURE = 9; ///< (1 << 9)
	static constexpr uint8_t ESC_FAILURE_COUNT = 10; ///< Counter - keep it as last element!
#endif
};

PX4_MESSAGES_END

#ifndef __cplusplus
#define ESC_REPORT_ACTUATOR_FUNCTION_MOTOR1 101
#define ESC_REPORT_ACTUATOR_FUNCTION_MOTOR_MAX 112
#define ESC_REPORT_FAILURE_OVER_CURRENT 0
#define ESC_REPORT_FAILURE_OVER_VOLTAGE 1
#define ESC_REPORT_FAILURE_MOTOR_OVER_TEMPERATURE 2
#define ESC_REPORT_FAILURE_OVER_RPM 3
#define ESC_REPORT_FAILURE_INCONSISTENT_CMD 4
#define ESC_REPORT_FAILURE_MOTOR_STUCK 5
#define ESC_REPORT_FAILURE_GENERIC 6
#define ESC_REPORT_FAILURE_MOTOR_WARN_TEMPERATURE 7
#define ESC_REPORT_FAILURE_WARN_ESC_TEMPERATURE 8
#define ESC_REPORT_FAILURE_OVER_ESC_TEMPERATURE 9
#define ESC_REPORT_ESC_FAILURE_COUNT 10
#endif

#define PX4_FIELDS_esc_report "esc_report:uint64_t timestamp;uint32_t esc_errorcount;int32_t esc_rpm;float esc_voltage;float esc_current;float esc_temperature;int16_t motor_temperature;uint16_t failures;uint8_t esc_state;uint8_t actuator_function;int8_t esc_power;uint8_t[5] _padding0;"

PX4_TOPIC(esc_report, esc_report_s, 40, 382162337u, PX4_FIELDS_esc_report)
