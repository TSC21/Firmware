/**
 * @file sensor_messages.hpp
 *
 * Between the types of autopilot.hpp and the MAVLink messages that PX4's
 * simulator interface has always had (HIL_SENSOR, HIL_GPS and others).
 */

#pragma once

#include <px4_sitl/autopilot.hpp>

namespace px4::sitl
{

/** @return nothing if they can be sent, or what is wrong with them */
std::optional<std::string> check(const Sensors &sensors);

/** Appends the samples of one step. HIL_SENSOR is the last message, because it moves the time */
void write_messages(Time time, const Sensors &sensors, std::vector<std::uint8_t> &bytes);

/** @return the answer of PX4 in these messages */
std::optional<Actuators> read_actuators(const std::uint8_t *bytes, std::size_t size);

} // namespace px4::sitl
