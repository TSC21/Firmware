// Generated from msg/VehicleAirData.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct vehicle_air_data_s {
	uint64_t timestamp; ///< [us] Time since system start
	uint64_t timestamp_sample; ///< [us] Timestamp of the raw data
	uint32_t baro_device_id; ///< Unique device ID for the selected barometer
	float baro_alt_meter; ///< [m] [@frame MSL] Altitude above MSL calculated from temperature compensated baro sensor data using an ISA corrected for sea level pressure SENS_BARO_QNH
	float baro_pressure_pa; ///< [Pa] Absolute pressure
	float ambient_temperature; ///< [degC] Ambient temperature
	float rho; ///< [kg/m^3] Air density
	uint8_t temperature_source; ///< Source of temperature data: 0: Default Temperature (15°C), 1: External Baro, 2: Airspeed
	uint8_t calibration_count; ///< Calibration changed counter. Monotonically increases whenever calibration changes.
	uint8_t _padding0[2];
};

PX4_MESSAGES_END

#define PX4_FIELDS_vehicle_air_data "vehicle_air_data:uint64_t timestamp;uint64_t timestamp_sample;uint32_t baro_device_id;float baro_alt_meter;float baro_pressure_pa;float ambient_temperature;float rho;uint8_t temperature_source;uint8_t calibration_count;uint8_t[2] _padding0;"

PX4_TOPIC(vehicle_air_data, vehicle_air_data_s, 40, 3583171592u, PX4_FIELDS_vehicle_air_data)
