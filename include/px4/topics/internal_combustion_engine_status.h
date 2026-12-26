// Generated from msg/InternalCombustionEngineStatus.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct internal_combustion_engine_status_s {
	uint64_t timestamp; ///< [us] Time since system start
	uint32_t flags; ///< [@enum FLAG] Engine status flags bitmap
	uint32_t engine_speed_rpm; ///< [rpm] [@range 0, inf] Engine speed
	float spark_dwell_time_ms; ///< [ms] [@range 0, inf] Spark dwell time
	float atmospheric_pressure_kpa; ///< [kPa] [@range 0, inf] Atmospheric (barometric) pressure
	float intake_manifold_pressure_kpa; ///< [kPa] [@range 0, inf] Engine intake manifold pressure
	float intake_manifold_temperature; ///< [K] [@range 0, inf] Engine intake manifold temperature
	float coolant_temperature; ///< [K] [@range 0, inf] Engine coolant temperature
	float oil_pressure; ///< [kPa] [@range 0, inf] Oil pressure
	float oil_temperature; ///< [K] [@range 0, inf] Oil temperature
	float fuel_pressure; ///< [kPa] [@range 0, inf] Fuel pressure
	float fuel_consumption_rate_cm3pm; ///< [cm^3/min] [@range 0, inf] Instant fuel consumption estimate
	float estimated_consumed_fuel_volume_cm3; ///< [cm^3] [@range 0, inf] Estimate of the consumed fuel since the start of the engine
	float ignition_timing_deg; ///< [deg] [@range -inf, inf] Cylinder ignition timing, angular degrees of the crankshaft
	float injection_time_ms; ///< [ms] [@range 0, inf] Fuel injection time
	float cylinder_head_temperature; ///< [K] [@range 0, inf] Cylinder head temperature (CHT)
	float exhaust_gas_temperature; ///< [K] [@range 0, inf] Exhaust gas temperature (EGT)
	float lambda_coefficient; ///< [-] [@range 0, inf] Estimated lambda coefficient, dimensionless ratio
	float pid_idle_rpm_integral; ///< [-] [@range -1, 1] Integral of the PID for the closed loop idle RPM controller
	uint8_t state; ///< [@enum STATE] Engine state
	uint8_t substate; ///< [@enum SUBSTATE] Engine substate
	uint8_t engine_load_percent; ///< [%] [@range 0, 127] Engine load estimate
	uint8_t throttle_position_percent; ///< [%] [@range 0, 100] Throttle position
	uint8_t ecu_index; ///< [-] [@range 0, 255] The index of the publishing ECU
	uint8_t spark_plug_usage; ///< [@enum SPARK_PLUG] Spark plug activity report
	uint8_t _padding0[2];
#ifdef __cplusplus

	static constexpr uint8_t STATE_STOPPED = 0; ///< The engine is not running. This is the default state.
	static constexpr uint8_t STATE_STARTING = 1; ///< The engine is starting. This is a transient state.
	static constexpr uint8_t STATE_RUNNING = 2; ///< The engine is running normally.
	static constexpr uint8_t STATE_FAULT = 3; ///< The engine can no longer function.
	static constexpr uint8_t SUBSTATE_RUN = 0; ///< The engine is running. This is the default state.
	static constexpr uint8_t SUBSTATE_IDLE = 1; ///< The engine idle rpm controller is running.
	static constexpr uint8_t SUBSTATE_REST = 2; ///< The engine is at rest.
	static constexpr uint32_t FLAG_GENERAL_ERROR = 1; ///< General error.
	static constexpr uint32_t FLAG_CRANKSHAFT_SENSOR_ERROR_SUPPORTED = 2; ///< Error of the crankshaft sensor. This flag is optional.
	static constexpr uint32_t FLAG_CRANKSHAFT_SENSOR_ERROR = 4;
	static constexpr uint32_t FLAG_TEMPERATURE_SUPPORTED = 8; ///< Temperature levels. These flags are optional
	static constexpr uint32_t FLAG_TEMPERATURE_BELOW_NOMINAL = 16; ///< Under-temperature warning
	static constexpr uint32_t FLAG_TEMPERATURE_ABOVE_NOMINAL = 32; ///< Over-temperature warning
	static constexpr uint32_t FLAG_TEMPERATURE_OVERHEATING = 64; ///< Critical overheating
	static constexpr uint32_t FLAG_TEMPERATURE_EGT_ABOVE_NOMINAL = 128; ///< Exhaust gas over-temperature warning
	static constexpr uint32_t FLAG_FUEL_PRESSURE_SUPPORTED = 256; ///< Fuel pressure. These flags are optional
	static constexpr uint32_t FLAG_FUEL_PRESSURE_BELOW_NOMINAL = 512; ///< Under-pressure warning
	static constexpr uint32_t FLAG_FUEL_PRESSURE_ABOVE_NOMINAL = 1024; ///< Over-pressure warning
	static constexpr uint32_t FLAG_DETONATION_SUPPORTED = 2048; ///< Detonation warning. This flag is optional.
	static constexpr uint32_t FLAG_DETONATION_OBSERVED = 4096; ///< Detonation condition observed warning
	static constexpr uint32_t FLAG_MISFIRE_SUPPORTED = 8192; ///< Misfire warning. This flag is optional.
	static constexpr uint32_t FLAG_MISFIRE_OBSERVED = 16384; ///< Misfire condition observed warning
	static constexpr uint32_t FLAG_OIL_PRESSURE_SUPPORTED = 32768; ///< Oil pressure. These flags are optional
	static constexpr uint32_t FLAG_OIL_PRESSURE_BELOW_NOMINAL = 65536; ///< Under-pressure warning
	static constexpr uint32_t FLAG_OIL_PRESSURE_ABOVE_NOMINAL = 131072; ///< Over-pressure warning
	static constexpr uint32_t FLAG_DEBRIS_SUPPORTED = 262144; ///< Debris warning. This flag is optional
	static constexpr uint32_t FLAG_DEBRIS_DETECTED = 524288; ///< Detection of debris warning
	static constexpr uint8_t SPARK_PLUG_SINGLE = 0;
	static constexpr uint8_t SPARK_PLUG_FIRST_ACTIVE = 1;
	static constexpr uint8_t SPARK_PLUG_SECOND_ACTIVE = 2;
	static constexpr uint8_t SPARK_PLUG_BOTH_ACTIVE = 3;
#endif
};

PX4_MESSAGES_END

#ifndef __cplusplus
#define INTERNAL_COMBUSTION_ENGINE_STATUS_STATE_STOPPED 0
#define INTERNAL_COMBUSTION_ENGINE_STATUS_STATE_STARTING 1
#define INTERNAL_COMBUSTION_ENGINE_STATUS_STATE_RUNNING 2
#define INTERNAL_COMBUSTION_ENGINE_STATUS_STATE_FAULT 3
#define INTERNAL_COMBUSTION_ENGINE_STATUS_SUBSTATE_RUN 0
#define INTERNAL_COMBUSTION_ENGINE_STATUS_SUBSTATE_IDLE 1
#define INTERNAL_COMBUSTION_ENGINE_STATUS_SUBSTATE_REST 2
#define INTERNAL_COMBUSTION_ENGINE_STATUS_FLAG_GENERAL_ERROR 1
#define INTERNAL_COMBUSTION_ENGINE_STATUS_FLAG_CRANKSHAFT_SENSOR_ERROR_SUPPORTED 2
#define INTERNAL_COMBUSTION_ENGINE_STATUS_FLAG_CRANKSHAFT_SENSOR_ERROR 4
#define INTERNAL_COMBUSTION_ENGINE_STATUS_FLAG_TEMPERATURE_SUPPORTED 8
#define INTERNAL_COMBUSTION_ENGINE_STATUS_FLAG_TEMPERATURE_BELOW_NOMINAL 16
#define INTERNAL_COMBUSTION_ENGINE_STATUS_FLAG_TEMPERATURE_ABOVE_NOMINAL 32
#define INTERNAL_COMBUSTION_ENGINE_STATUS_FLAG_TEMPERATURE_OVERHEATING 64
#define INTERNAL_COMBUSTION_ENGINE_STATUS_FLAG_TEMPERATURE_EGT_ABOVE_NOMINAL 128
#define INTERNAL_COMBUSTION_ENGINE_STATUS_FLAG_FUEL_PRESSURE_SUPPORTED 256
#define INTERNAL_COMBUSTION_ENGINE_STATUS_FLAG_FUEL_PRESSURE_BELOW_NOMINAL 512
#define INTERNAL_COMBUSTION_ENGINE_STATUS_FLAG_FUEL_PRESSURE_ABOVE_NOMINAL 1024
#define INTERNAL_COMBUSTION_ENGINE_STATUS_FLAG_DETONATION_SUPPORTED 2048
#define INTERNAL_COMBUSTION_ENGINE_STATUS_FLAG_DETONATION_OBSERVED 4096
#define INTERNAL_COMBUSTION_ENGINE_STATUS_FLAG_MISFIRE_SUPPORTED 8192
#define INTERNAL_COMBUSTION_ENGINE_STATUS_FLAG_MISFIRE_OBSERVED 16384
#define INTERNAL_COMBUSTION_ENGINE_STATUS_FLAG_OIL_PRESSURE_SUPPORTED 32768
#define INTERNAL_COMBUSTION_ENGINE_STATUS_FLAG_OIL_PRESSURE_BELOW_NOMINAL 65536
#define INTERNAL_COMBUSTION_ENGINE_STATUS_FLAG_OIL_PRESSURE_ABOVE_NOMINAL 131072
#define INTERNAL_COMBUSTION_ENGINE_STATUS_FLAG_DEBRIS_SUPPORTED 262144
#define INTERNAL_COMBUSTION_ENGINE_STATUS_FLAG_DEBRIS_DETECTED 524288
#define INTERNAL_COMBUSTION_ENGINE_STATUS_SPARK_PLUG_SINGLE 0
#define INTERNAL_COMBUSTION_ENGINE_STATUS_SPARK_PLUG_FIRST_ACTIVE 1
#define INTERNAL_COMBUSTION_ENGINE_STATUS_SPARK_PLUG_SECOND_ACTIVE 2
#define INTERNAL_COMBUSTION_ENGINE_STATUS_SPARK_PLUG_BOTH_ACTIVE 3
#endif

#define PX4_FIELDS_internal_combustion_engine_status "internal_combustion_engine_status:uint64_t timestamp;uint32_t flags;uint32_t engine_speed_rpm;float spark_dwell_time_ms;float atmospheric_pressure_kpa;float intake_manifold_pressure_kpa;float intake_manifold_temperature;float coolant_temperature;float oil_pressure;float oil_temperature;float fuel_pressure;float fuel_consumption_rate_cm3pm;float estimated_consumed_fuel_volume_cm3;float ignition_timing_deg;float injection_time_ms;float cylinder_head_temperature;float exhaust_gas_temperature;float lambda_coefficient;float pid_idle_rpm_integral;uint8_t state;uint8_t substate;uint8_t engine_load_percent;uint8_t throttle_position_percent;uint8_t ecu_index;uint8_t spark_plug_usage;uint8_t[2] _padding0;"

PX4_TOPIC(internal_combustion_engine_status, internal_combustion_engine_status_s, 88, 4065076193u, PX4_FIELDS_internal_combustion_engine_status)
