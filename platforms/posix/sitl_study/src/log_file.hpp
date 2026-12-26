/**
 * @file log_file.hpp
 *
 * What PX4 prints, in px4.log
 */

#pragma once

#include <cstddef>
#include <string>

class LogFile
{
public:
	void open(const std::string &path) { _path = path; }

	/** @return the whole lines since the last call. Valid until the next one */
	const char *read();

	/** @return the line with ERROR that says why PX4 has ended, or nothing */
	std::string find_error() const;

private:
	std::string _path{};
	size_t _position{0};
	std::string _text{};
};
