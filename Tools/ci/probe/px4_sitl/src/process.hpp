/**
 * @file process.hpp
 *
 * A px4 that runs beside this program.
 */

#pragma once

#include <chrono>
#include <filesystem>
#include <optional>
#include <string>
#include <vector>

namespace px4::sitl
{

struct ProcessConfig {
	std::filesystem::path program;
	std::vector<std::string> arguments;
	std::vector<std::pair<std::string, std::string>> environment; ///< added to that of this program
	std::filesystem::path output;                                 ///< file for everything it prints
	int descriptor{-1};                                           ///< POSIX: px4 gets this one as number 3
};

/** Ends with this object */
class Process
{
public:
	Process() = default;
	~Process() { kill(); }
	Process(const Process &) = delete;
	Process &operator=(const Process &) = delete;

	bool start(const ProcessConfig &config, std::string &error);

	/** @return how it has ended, such as "exit code 1" or "signal 11", nothing if it still runs after the timeout */
	std::optional<std::string> wait(std::chrono::milliseconds timeout);
	void kill();

	long id() const { return static_cast<long>(_id); }

private:
	std::intptr_t _id{0}; ///< POSIX: process id. Windows: handle
};

} // namespace px4::sitl
