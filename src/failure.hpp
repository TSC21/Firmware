/**
 * @file failure.hpp
 *
 * How the parts of the library report a failure to each other: thrown here, caught in sitl.cpp. Nothing passes the C functions.
 */

#pragma once

#include <px4/sitl.h>

#include <stdexcept>
#include <string>

struct Failure : std::runtime_error {
	Failure(px4_sitl_status_t failure_status, const std::string &text) : std::runtime_error(text), status(failure_status) {}
	px4_sitl_status_t status;
};
