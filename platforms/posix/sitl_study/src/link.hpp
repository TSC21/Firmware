/**
 * @file link.hpp
 *
 * How a request of sitl_link.h gets to PX4 and its reply back. There is one class for each
 * way to run PX4, and nothing else in the library knows which one it is.
 */

#pragma once

#include <chrono>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

class Link
{
public:
	virtual ~Link() = default; ///< ends PX4

	/** Both throw a Failure when PX4 has ended */
	virtual void send(const std::vector<uint8_t> &request) = 0;

	/** @return false if there is no reply after LinkOptions::timeout: call it again */
	virtual bool receive(std::vector<uint8_t> &reply) = 0;
};

/** What all of them need to know */
struct LinkOptions {
	std::string px4_dir;
	std::string work_dir;
	std::string address;
	std::vector<std::string> environment;
	unsigned instance{0};
	bool network{false};
	std::chrono::milliseconds timeout{0};
};

enum class PX4Place { OwnProcess, ThisProcess, Elsewhere };

std::unique_ptr<Link> make_socket_link(const LinkOptions &options, PX4Place place);

#if !defined(_WIN32)
/** For comparison: the library of platforms/posix/embed, with a private copy for each vehicle */
std::unique_ptr<Link> make_library_link(const LinkOptions &options);
#endif
