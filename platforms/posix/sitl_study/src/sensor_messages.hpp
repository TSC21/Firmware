/**
 * @file sensor_messages.hpp
 *
 * Sensors as the simulator interface of PX4 has them: MAVLink HIL_SENSOR and HIL_GPS
 */

#pragma once

#include <px4/sitl.h>

#include <cstdint>
#include <vector>

/** Throws a Failure for the mistakes that people make with units, frames and clocks, as far as numbers can tell */
void check_sensors(const px4_sitl_sensors_t &sensors, uint64_t last_time_us);

/** @param id number of the IMU, and of the GNSS receiver */
void add_sensors(const px4_sitl_sensors_t &sensors, uint8_t id, std::vector<uint8_t> &messages);
