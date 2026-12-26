// Generated from msg/FuelTankStatus.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct fuel_tank_status_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	float maximum_fuel_capacity; ///< maximum fuel capacity. Must always be provided, either from the driver or a parameter
	float consumed_fuel; ///< consumed fuel, NaN if not measured. Should not be inferred from the max fuel capacity
	float fuel_consumption_rate; ///< fuel consumption rate, NaN if not measured
	float remaining_fuel; ///< remaining fuel, NaN if not measured. Should not be inferred from the max fuel capacity
	uint32_t fuel_type; ///< type of fuel based on MAV_FUEL_TYPE enum. Set to MAV_FUEL_TYPE_UNKNOWN if unknown or it does not fit the provided types
	float temperature; ///< fuel temperature in Kelvin, NaN if not measured
	uint8_t percent_remaining; ///< percentage of remaining fuel, UINT8_MAX if not provided
	uint8_t fuel_tank_id; ///< identifier for the fuel tank. Must match ID of other messages for same fuel system. 0 by default when only a single tank exists
	uint8_t _padding0[6];
#ifdef __cplusplus

	static constexpr uint8_t MAX_INSTANCES = 3;
	static constexpr uint8_t MAV_FUEL_TYPE_UNKNOWN = 0; ///< fuel type not specified. Fuel levels are normalized (i.e., maximum is 1, and other levels are relative to 1).
	static constexpr uint8_t MAV_FUEL_TYPE_LIQUID = 1; ///< represents generic liquid fuels, such as gasoline or diesel. Fuel levels are measured in millilitres (ml), and flow rates in millilitres per second (ml/s).
	static constexpr uint8_t MAV_FUEL_TYPE_GAS = 2; ///< represents a gas fuel, such as hydrogen, methane, or propane. Fuel levels are in kilo-Pascal (kPa), and flow rates are in milliliters per second (ml/s).
#endif
};

PX4_MESSAGES_END

#ifndef __cplusplus
#define FUEL_TANK_STATUS_MAX_INSTANCES 3
#define FUEL_TANK_STATUS_MAV_FUEL_TYPE_UNKNOWN 0
#define FUEL_TANK_STATUS_MAV_FUEL_TYPE_LIQUID 1
#define FUEL_TANK_STATUS_MAV_FUEL_TYPE_GAS 2
#endif

#define PX4_FIELDS_fuel_tank_status "fuel_tank_status:uint64_t timestamp;float maximum_fuel_capacity;float consumed_fuel;float fuel_consumption_rate;float remaining_fuel;uint32_t fuel_type;float temperature;uint8_t percent_remaining;uint8_t fuel_tank_id;uint8_t[6] _padding0;"

PX4_TOPIC(fuel_tank_status, fuel_tank_status_s, 40, 3147204232u, PX4_FIELDS_fuel_tank_status)
