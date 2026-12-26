// Generated from msg/FailureInjection.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct failure_injection_s {
	uint64_t timestamp; ///< [us] Time since system start
	uint16_t instance_mask[4]; ///< Bit i targets instance (i+1); 0xFFFF = all instances
	uint8_t count; ///< number of valid entries in the arrays below
	uint8_t unit[4]; ///< [@enum FAILURE_UNIT] Affected component per entry
	uint8_t failure_type[4]; ///< [@enum FAILURE_TYPE] failure mode per entry
	uint8_t _padding0[7];
#ifdef __cplusplus

	static constexpr uint8_t MAX_FAILURES = 4; ///< maximum number of simultaneous failures
	static constexpr uint8_t FAILURE_UNIT_SENSOR_GYRO = 0;
	static constexpr uint8_t FAILURE_UNIT_SENSOR_ACCEL = 1;
	static constexpr uint8_t FAILURE_UNIT_SENSOR_MAG = 2;
	static constexpr uint8_t FAILURE_UNIT_SENSOR_BARO = 3;
	static constexpr uint8_t FAILURE_UNIT_SENSOR_GPS = 4;
	static constexpr uint8_t FAILURE_UNIT_SENSOR_OPTICAL_FLOW = 5;
	static constexpr uint8_t FAILURE_UNIT_SENSOR_VIO = 6;
	static constexpr uint8_t FAILURE_UNIT_SENSOR_DISTANCE_SENSOR = 7;
	static constexpr uint8_t FAILURE_UNIT_SENSOR_AIRSPEED = 8;
	static constexpr uint8_t FAILURE_UNIT_SYSTEM_BATTERY = 100;
	static constexpr uint8_t FAILURE_UNIT_SYSTEM_MOTOR = 101;
	static constexpr uint8_t FAILURE_UNIT_SYSTEM_SERVO = 102;
	static constexpr uint8_t FAILURE_UNIT_SYSTEM_AVOIDANCE = 103;
	static constexpr uint8_t FAILURE_UNIT_SYSTEM_RC_SIGNAL = 104;
	static constexpr uint8_t FAILURE_UNIT_SYSTEM_MAVLINK_SIGNAL = 105;
	static constexpr uint8_t FAILURE_UNIT_SYSTEM_ESC = 106;
	static constexpr uint8_t FAILURE_UNIT_SYSTEM_TRAFFIC_AVOIDANCE = 107;
	static constexpr uint8_t FAILURE_UNIT_DATALINK_LTE = 150;
	static constexpr uint8_t FAILURE_UNIT_DATALINK_WIFI = 151;
	static constexpr uint8_t FAILURE_UNIT_DATALINK_TELEM_RADIO = 152;
	static constexpr uint8_t FAILURE_UNIT_BUS_CAN = 200;
	static constexpr uint8_t FAILURE_UNIT_BUS_I2C = 201;
	static constexpr uint8_t FAILURE_TYPE_OK = 0;
	static constexpr uint8_t FAILURE_TYPE_OFF = 1;
	static constexpr uint8_t FAILURE_TYPE_STUCK = 2;
	static constexpr uint8_t FAILURE_TYPE_GARBAGE = 3;
	static constexpr uint8_t FAILURE_TYPE_WRONG = 4;
	static constexpr uint8_t FAILURE_TYPE_SLOW = 5;
	static constexpr uint8_t FAILURE_TYPE_DELAYED = 6;
	static constexpr uint8_t FAILURE_TYPE_INTERMITTENT = 7;
	static constexpr uint8_t FAILURE_TYPE_DRIFT = 8;
#endif
};

PX4_MESSAGES_END

#ifndef __cplusplus
#define FAILURE_INJECTION_MAX_FAILURES 4
#define FAILURE_INJECTION_FAILURE_UNIT_SENSOR_GYRO 0
#define FAILURE_INJECTION_FAILURE_UNIT_SENSOR_ACCEL 1
#define FAILURE_INJECTION_FAILURE_UNIT_SENSOR_MAG 2
#define FAILURE_INJECTION_FAILURE_UNIT_SENSOR_BARO 3
#define FAILURE_INJECTION_FAILURE_UNIT_SENSOR_GPS 4
#define FAILURE_INJECTION_FAILURE_UNIT_SENSOR_OPTICAL_FLOW 5
#define FAILURE_INJECTION_FAILURE_UNIT_SENSOR_VIO 6
#define FAILURE_INJECTION_FAILURE_UNIT_SENSOR_DISTANCE_SENSOR 7
#define FAILURE_INJECTION_FAILURE_UNIT_SENSOR_AIRSPEED 8
#define FAILURE_INJECTION_FAILURE_UNIT_SYSTEM_BATTERY 100
#define FAILURE_INJECTION_FAILURE_UNIT_SYSTEM_MOTOR 101
#define FAILURE_INJECTION_FAILURE_UNIT_SYSTEM_SERVO 102
#define FAILURE_INJECTION_FAILURE_UNIT_SYSTEM_AVOIDANCE 103
#define FAILURE_INJECTION_FAILURE_UNIT_SYSTEM_RC_SIGNAL 104
#define FAILURE_INJECTION_FAILURE_UNIT_SYSTEM_MAVLINK_SIGNAL 105
#define FAILURE_INJECTION_FAILURE_UNIT_SYSTEM_ESC 106
#define FAILURE_INJECTION_FAILURE_UNIT_SYSTEM_TRAFFIC_AVOIDANCE 107
#define FAILURE_INJECTION_FAILURE_UNIT_DATALINK_LTE 150
#define FAILURE_INJECTION_FAILURE_UNIT_DATALINK_WIFI 151
#define FAILURE_INJECTION_FAILURE_UNIT_DATALINK_TELEM_RADIO 152
#define FAILURE_INJECTION_FAILURE_UNIT_BUS_CAN 200
#define FAILURE_INJECTION_FAILURE_UNIT_BUS_I2C 201
#define FAILURE_INJECTION_FAILURE_TYPE_OK 0
#define FAILURE_INJECTION_FAILURE_TYPE_OFF 1
#define FAILURE_INJECTION_FAILURE_TYPE_STUCK 2
#define FAILURE_INJECTION_FAILURE_TYPE_GARBAGE 3
#define FAILURE_INJECTION_FAILURE_TYPE_WRONG 4
#define FAILURE_INJECTION_FAILURE_TYPE_SLOW 5
#define FAILURE_INJECTION_FAILURE_TYPE_DELAYED 6
#define FAILURE_INJECTION_FAILURE_TYPE_INTERMITTENT 7
#define FAILURE_INJECTION_FAILURE_TYPE_DRIFT 8
#endif

#define PX4_FIELDS_failure_injection "failure_injection:uint64_t timestamp;uint16_t[4] instance_mask;uint8_t count;uint8_t[4] unit;uint8_t[4] failure_type;uint8_t[7] _padding0;"

PX4_TOPIC(failure_injection, failure_injection_s, 32, 3825592676u, PX4_FIELDS_failure_injection)
