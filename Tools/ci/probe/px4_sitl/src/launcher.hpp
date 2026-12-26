/**
 * @file launcher.hpp
 *
 * The part that is different from system to system: how a PX4 comes to life.
 */

#pragma once

#include <memory>

#include "process.hpp"

namespace px4::sitl
{

class Launcher
{
public:
	virtual ~Launcher() = default;
	virtual bool start(const ProcessConfig &config, std::string &error) = 0;

	/** @return how it has ended, nothing if it still runs after the timeout */
	virtual std::optional<std::string> wait(std::chrono::milliseconds timeout) = 0;
	virtual void kill() = 0;
};

std::unique_ptr<Launcher> launch_process();
std::unique_ptr<Launcher> launch_library(); ///< px4_sitl_main() on a thread of this process
std::unique_ptr<Launcher> launch_nothing(); ///< somebody else does it

} // namespace px4::sitl
