// Generated from msg/GeneratorStatus.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct generator_status_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	uint64_t status; ///< Status flags
	float battery_current; ///< [A] Current into/out of battery. Positive for out. Negative for in. NaN: field not provided.
	float load_current; ///< [A] Current going to the UAV. If battery current not available this is the DC current from the generator. Positive for out. Negative for in. NaN: field not provided
	float power_generated; ///< [W] The power being generated. NaN: field not provided
	float bus_voltage; ///< [V] Voltage of the bus seen at the generator, or battery bus if battery bus is controlled by generator and at a different voltage to main bus.
	float bat_current_setpoint; ///< [A] The target battery current. Positive for out. Negative for in. NaN: field not provided
	uint32_t runtime; ///< [s] Seconds this generator has run since it was rebooted. UINT32_MAX: field not provided.
	int32_t time_until_maintenance; ///< [s] Seconds until this generator requires maintenance.  A negative value indicates maintenance is past-due. INT32_MAX: field not provided.
	uint16_t generator_speed; ///< [rpm] Speed of electrical generator or alternator. UINT16_MAX: field not provided.
	int16_t rectifier_temperature; ///< [degC] The temperature of the rectifier or power converter. INT16_MAX: field not provided.
	int16_t generator_temperature; ///< [degC] The temperature of the mechanical motor, fuel cell core or generator. INT16_MAX: field not provided.
	uint8_t _padding0[6];
#ifdef __cplusplus

	static constexpr uint64_t STATUS_FLAG_OFF = 1; ///< Generator is off.
	static constexpr uint64_t STATUS_FLAG_READY = 2; ///< Generator is ready to start generating power.
	static constexpr uint64_t STATUS_FLAG_GENERATING = 4; ///< Generator is generating power.
	static constexpr uint64_t STATUS_FLAG_CHARGING = 8; ///< Generator is charging the batteries (generating enough power to charge and provide the load).
	static constexpr uint64_t STATUS_FLAG_REDUCED_POWER = 16; ///< Generator is operating at a reduced maximum power.
	static constexpr uint64_t STATUS_FLAG_MAXPOWER = 32; ///< Generator is providing the maximum output.
	static constexpr uint64_t STATUS_FLAG_OVERTEMP_WARNING = 64; ///< Generator is near the maximum operating temperature, cooling is insufficient.
	static constexpr uint64_t STATUS_FLAG_OVERTEMP_FAULT = 128; ///< Generator hit the maximum operating temperature and shutdown.
	static constexpr uint64_t STATUS_FLAG_ELECTRONICS_OVERTEMP_WARNING = 256; ///< Power electronics are near the maximum operating temperature, cooling is insufficient.
	static constexpr uint64_t STATUS_FLAG_ELECTRONICS_OVERTEMP_FAULT = 512; ///< Power electronics hit the maximum operating temperature and shutdown.
	static constexpr uint64_t STATUS_FLAG_ELECTRONICS_FAULT = 1024; ///< Power electronics experienced a fault and shutdown.
	static constexpr uint64_t STATUS_FLAG_POWERSOURCE_FAULT = 2048; ///< The power source supplying the generator failed e.g. mechanical generator stopped, tether is no longer providing power, solar cell is in shade, hydrogen reaction no longer happening.
	static constexpr uint64_t STATUS_FLAG_COMMUNICATION_WARNING = 4096; ///< Generator controller having communication problems.
	static constexpr uint64_t STATUS_FLAG_COOLING_WARNING = 8192; ///< Power electronic or generator cooling system error.
	static constexpr uint64_t STATUS_FLAG_POWER_RAIL_FAULT = 16384; ///< Generator controller power rail experienced a fault.
	static constexpr uint64_t STATUS_FLAG_OVERCURRENT_FAULT = 32768; ///< Generator controller exceeded the overcurrent threshold and shutdown to prevent damage.
	static constexpr uint64_t STATUS_FLAG_BATTERY_OVERCHARGE_CURRENT_FAULT = 65536; ///< Generator controller detected a high current going into the batteries and shutdown to prevent battery damage. |
	static constexpr uint64_t STATUS_FLAG_OVERVOLTAGE_FAULT = 131072; ///< Generator controller exceeded it's overvoltage threshold and shutdown to prevent it exceeding the voltage rating.
	static constexpr uint64_t STATUS_FLAG_BATTERY_UNDERVOLT_FAULT = 262144; ///< Batteries are under voltage (generator will not start).
	static constexpr uint64_t STATUS_FLAG_START_INHIBITED = 524288; ///< Generator start is inhibited by e.g. a safety switch.
	static constexpr uint64_t STATUS_FLAG_MAINTENANCE_REQUIRED = 1048576; ///< Generator requires maintenance.
	static constexpr uint64_t STATUS_FLAG_WARMING_UP = 2097152; ///< Generator is not ready to generate yet.
	static constexpr uint64_t STATUS_FLAG_IDLE = 4194304; ///< Generator is idle.
#endif
};

PX4_MESSAGES_END

#ifndef __cplusplus
#define GENERATOR_STATUS_STATUS_FLAG_OFF 1
#define GENERATOR_STATUS_STATUS_FLAG_READY 2
#define GENERATOR_STATUS_STATUS_FLAG_GENERATING 4
#define GENERATOR_STATUS_STATUS_FLAG_CHARGING 8
#define GENERATOR_STATUS_STATUS_FLAG_REDUCED_POWER 16
#define GENERATOR_STATUS_STATUS_FLAG_MAXPOWER 32
#define GENERATOR_STATUS_STATUS_FLAG_OVERTEMP_WARNING 64
#define GENERATOR_STATUS_STATUS_FLAG_OVERTEMP_FAULT 128
#define GENERATOR_STATUS_STATUS_FLAG_ELECTRONICS_OVERTEMP_WARNING 256
#define GENERATOR_STATUS_STATUS_FLAG_ELECTRONICS_OVERTEMP_FAULT 512
#define GENERATOR_STATUS_STATUS_FLAG_ELECTRONICS_FAULT 1024
#define GENERATOR_STATUS_STATUS_FLAG_POWERSOURCE_FAULT 2048
#define GENERATOR_STATUS_STATUS_FLAG_COMMUNICATION_WARNING 4096
#define GENERATOR_STATUS_STATUS_FLAG_COOLING_WARNING 8192
#define GENERATOR_STATUS_STATUS_FLAG_POWER_RAIL_FAULT 16384
#define GENERATOR_STATUS_STATUS_FLAG_OVERCURRENT_FAULT 32768
#define GENERATOR_STATUS_STATUS_FLAG_BATTERY_OVERCHARGE_CURRENT_FAULT 65536
#define GENERATOR_STATUS_STATUS_FLAG_OVERVOLTAGE_FAULT 131072
#define GENERATOR_STATUS_STATUS_FLAG_BATTERY_UNDERVOLT_FAULT 262144
#define GENERATOR_STATUS_STATUS_FLAG_START_INHIBITED 524288
#define GENERATOR_STATUS_STATUS_FLAG_MAINTENANCE_REQUIRED 1048576
#define GENERATOR_STATUS_STATUS_FLAG_WARMING_UP 2097152
#define GENERATOR_STATUS_STATUS_FLAG_IDLE 4194304
#endif

#define PX4_FIELDS_generator_status "generator_status:uint64_t timestamp;uint64_t status;float battery_current;float load_current;float power_generated;float bus_voltage;float bat_current_setpoint;uint32_t runtime;int32_t time_until_maintenance;uint16_t generator_speed;int16_t rectifier_temperature;int16_t generator_temperature;uint8_t[6] _padding0;"

PX4_TOPIC(generator_status, generator_status_s, 56, 2682872246u, PX4_FIELDS_generator_status)
