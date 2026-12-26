// Generated from msg/HeaterStatus.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct heater_status_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	uint32_t device_id;
	float temperature_sensor;
	float temperature_target;
	uint32_t controller_period_usec;
	uint32_t controller_time_on_usec;
	float proportional_value;
	float integrator_value;
	float feed_forward_value;
	float nominal_multiplier; ///< duty scaling from HEATERn_NOM_V: (V_nom/V)^2 above V_nom, 1 without compensation, 0 without battery data
	bool heater_on; ///< element driven this control period (controller_time_on_usec > 0)
	bool temperature_target_met;
	bool temperature_activation_threshold_met;
	uint8_t mode;
	uint8_t temperature_source;
	uint8_t _padding0[7];
#ifdef __cplusplus

	static constexpr uint8_t MODE_GPIO = 1;
	static constexpr uint8_t MODE_PX4IO = 2;
	static constexpr uint8_t TEMPERATURE_SOURCE_IMU = 0;
	static constexpr uint8_t TEMPERATURE_SOURCE_HYGRO = 1;
#endif
};

PX4_MESSAGES_END

#ifndef __cplusplus
#define HEATER_STATUS_MODE_GPIO 1
#define HEATER_STATUS_MODE_PX4IO 2
#define HEATER_STATUS_TEMPERATURE_SOURCE_IMU 0
#define HEATER_STATUS_TEMPERATURE_SOURCE_HYGRO 1
#endif

#define PX4_FIELDS_heater_status "heater_status:uint64_t timestamp;uint32_t device_id;float temperature_sensor;float temperature_target;uint32_t controller_period_usec;uint32_t controller_time_on_usec;float proportional_value;float integrator_value;float feed_forward_value;float nominal_multiplier;bool heater_on;bool temperature_target_met;bool temperature_activation_threshold_met;uint8_t mode;uint8_t temperature_source;uint8_t[7] _padding0;"

PX4_TOPIC(heater_status, heater_status_s, 56, 1655272048u, PX4_FIELDS_heater_status)
