// Generated from msg/versioned/BatteryStatus.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct battery_status_s {
	uint64_t timestamp; ///< [us] Time since system start
	float voltage_v; ///< [V] [@invalid 0] Battery voltage
	float current_a; ///< [A] [@invalid -1] Battery current
	float current_average_a; ///< [A] [@invalid -1] Battery current average (for FW average in level flight)
	float discharged_mah; ///< [mAh] [@invalid -1] Discharged amount
	float remaining; ///< [@range 0,1] [@invalid -1] Remaining capacity
	float scale; ///< [-] [@range 1,] [@invalid -1] Scaling factor to compensate for lower actuation power caused by voltage sag
	float time_remaining_s; ///< [s] [@invalid NaN] Predicted time remaining until battery is empty under previous averaged load
	float temperature; ///< [degC] [@invalid NaN] Temperature of the battery
	float voltage_cell_v[14]; ///< [V] [@invalid 0] Battery individual cell voltages
	float max_cell_voltage_delta; ///< [V] Max difference between individual cell voltages
	float full_charge_capacity_wh; ///< [Wh] Compensated battery capacity
	float remaining_capacity_wh; ///< [Wh] [@invalid NaN] Compensated battery capacity remaining
	float nominal_voltage; ///< [V] [@invalid NaN] Nominal voltage of the battery pack
	float internal_resistance_estimate; ///< [Ohm] Internal resistance per cell estimate
	float ocv_estimate; ///< [V] Open circuit voltage estimate
	float ocv_estimate_filtered; ///< [V] Filtered open circuit voltage estimate
	float volt_based_soc_estimate; ///< [-] [@range 0, 1] Normalized volt based state of charge estimate
	float voltage_prediction; ///< [V] Predicted voltage
	float prediction_error; ///< [V] Prediction error
	float estimation_covariance_norm; ///< [-] Norm of the covariance matrix
	uint16_t capacity; ///< [mAh] Capacity of the battery when fully charged
	uint16_t cycle_count; ///< [-] Number of discharge cycles the battery has experienced
	uint16_t average_time_to_empty; ///< [minutes] Predicted remaining battery capacity based on the average rate of discharge
	uint16_t manufacture_date; ///< [-] Manufacture date, part of serial number of the battery pack. Formatted as: Day + Month×32 + (Year–1980)×512
	uint16_t state_of_health; ///< [%] [@range 0, 100] State of health. FullChargeCapacity/DesignCapacity
	uint16_t max_error; ///< [%] [@range 1, 100] Max error, expected margin of error in the state-of-charge calculation
	uint16_t interface_error; ///< [-] Interface error counter
	uint16_t faults; ///< [@enum FAULT] Smart battery supply status/fault flags (bitmask) for health indication
	uint16_t over_discharge_count; ///< [-] Number of battery overdischarge
	bool connected; ///< Whether or not a battery is connected. For power modules this is based on a voltage threshold.
	uint8_t cell_count; ///< [-] [@invalid 0] Number of cells
	uint8_t source; ///< [@enum SOURCE] Battery source
	uint8_t priority; ///< [-] Zero based priority is the connection on the Power Controller V1..Vn AKA BrickN-1
	uint8_t id; ///< [-] ID number of a battery. Should be unique and consistent for the lifetime of a vehicle. 1-indexed
	bool is_powering_off; ///< Power off event imminent indication, false if unknown
	bool is_required; ///< Set if the battery is explicitly required before arming
	uint8_t warning; ///< [@enum WARNING] Current battery warning
	uint8_t _padding0[2];
#ifdef __cplusplus

	static constexpr uint32_t MESSAGE_VERSION = 1;
	static constexpr uint8_t MAX_INSTANCES = 3;
	static constexpr uint8_t SOURCE_POWER_MODULE = 0; ///< Power module (analog ADC or I2C power monitor)
	static constexpr uint8_t SOURCE_EXTERNAL = 1; ///< External (MAVLink, CAN, or external driver)
	static constexpr uint8_t SOURCE_ESCS = 2; ///< ESCs (via ESC telemetry)
	static constexpr uint8_t WARNING_NONE = 0; ///< No battery low voltage warning active
	static constexpr uint8_t WARNING_LOW = 1; ///< Low voltage warning
	static constexpr uint8_t WARNING_CRITICAL = 2; ///< Critical voltage, return / abort immediately
	static constexpr uint8_t WARNING_EMERGENCY = 3; ///< Immediate landing required
	static constexpr uint8_t WARNING_FAILED = 4; ///< Battery has failed completely
	static constexpr uint8_t WARNING_UNHEALTHY = 6; ///< Battery is diagnosed to be defective or an error occurred, usage is discouraged / prohibited. Possible causes (faults) are listed in faults field
	static constexpr uint8_t WARNING_CHARGING = 7; ///< Battery is charging and no other warning applies. A state, not a severity: do not compare it by value
	static constexpr uint8_t FAULT_DEEP_DISCHARGE = 0; ///< Battery has deep discharged
	static constexpr uint8_t FAULT_SPIKES = 1; ///< Voltage spikes
	static constexpr uint8_t FAULT_CELL_FAIL = 2; ///< One or more cells have failed
	static constexpr uint8_t FAULT_OVER_CURRENT = 3; ///< Over-current
	static constexpr uint8_t FAULT_OVER_TEMPERATURE = 4; ///< Over-temperature
	static constexpr uint8_t FAULT_UNDER_TEMPERATURE = 5; ///< Under-temperature fault
	static constexpr uint8_t FAULT_INCOMPATIBLE_VOLTAGE = 6; ///< Vehicle voltage is not compatible with this battery (batteries on same power rail should have similar voltage)
	static constexpr uint8_t FAULT_INCOMPATIBLE_FIRMWARE = 7; ///< Battery firmware is not compatible with current autopilot firmware
	static constexpr uint8_t FAULT_INCOMPATIBLE_MODEL = 8; ///< Battery model is not supported by the system
	static constexpr uint8_t FAULT_HARDWARE_FAILURE = 9; ///< Hardware problem
	static constexpr uint8_t FAULT_FAILED_TO_ARM = 10; ///< Battery had a problem while arming
	static constexpr uint8_t FAULT_COUNT = 11; ///< Counter. Keep this as last element
#endif
};

PX4_MESSAGES_END

#ifndef __cplusplus
#define BATTERY_STATUS_MESSAGE_VERSION 1
#define BATTERY_STATUS_MAX_INSTANCES 3
#define BATTERY_STATUS_SOURCE_POWER_MODULE 0
#define BATTERY_STATUS_SOURCE_EXTERNAL 1
#define BATTERY_STATUS_SOURCE_ESCS 2
#define BATTERY_STATUS_WARNING_NONE 0
#define BATTERY_STATUS_WARNING_LOW 1
#define BATTERY_STATUS_WARNING_CRITICAL 2
#define BATTERY_STATUS_WARNING_EMERGENCY 3
#define BATTERY_STATUS_WARNING_FAILED 4
#define BATTERY_STATUS_WARNING_UNHEALTHY 6
#define BATTERY_STATUS_WARNING_CHARGING 7
#define BATTERY_STATUS_FAULT_DEEP_DISCHARGE 0
#define BATTERY_STATUS_FAULT_SPIKES 1
#define BATTERY_STATUS_FAULT_CELL_FAIL 2
#define BATTERY_STATUS_FAULT_OVER_CURRENT 3
#define BATTERY_STATUS_FAULT_OVER_TEMPERATURE 4
#define BATTERY_STATUS_FAULT_UNDER_TEMPERATURE 5
#define BATTERY_STATUS_FAULT_INCOMPATIBLE_VOLTAGE 6
#define BATTERY_STATUS_FAULT_INCOMPATIBLE_FIRMWARE 7
#define BATTERY_STATUS_FAULT_INCOMPATIBLE_MODEL 8
#define BATTERY_STATUS_FAULT_HARDWARE_FAILURE 9
#define BATTERY_STATUS_FAULT_FAILED_TO_ARM 10
#define BATTERY_STATUS_FAULT_COUNT 11
#endif

#define PX4_FIELDS_battery_status "battery_status:uint64_t timestamp;float voltage_v;float current_a;float current_average_a;float discharged_mah;float remaining;float scale;float time_remaining_s;float temperature;float[14] voltage_cell_v;float max_cell_voltage_delta;float full_charge_capacity_wh;float remaining_capacity_wh;float nominal_voltage;float internal_resistance_estimate;float ocv_estimate;float ocv_estimate_filtered;float volt_based_soc_estimate;float voltage_prediction;float prediction_error;float estimation_covariance_norm;uint16_t capacity;uint16_t cycle_count;uint16_t average_time_to_empty;uint16_t manufacture_date;uint16_t state_of_health;uint16_t max_error;uint16_t interface_error;uint16_t faults;uint16_t over_discharge_count;bool connected;uint8_t cell_count;uint8_t source;uint8_t priority;uint8_t id;bool is_powering_off;bool is_required;uint8_t warning;uint8_t[2] _padding0;"

PX4_TOPIC(battery_status, battery_status_s, 168, 4247980388u, PX4_FIELDS_battery_status)
