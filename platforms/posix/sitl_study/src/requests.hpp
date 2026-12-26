/**
 * @file requests.hpp
 *
 * What PX4 was asked for, and its answers: vehicle commands and lines for the shell
 */

#pragma once

#include <px4/topics/vehicle_command.h>
#include <px4/topics/vehicle_command_ack.h>

#include <cstdint>
#include <optional>
#include <string>
#include <vector>

class Requests
{
public:
	struct Request {
		uint32_t command; ///< vehicle_command_s::VEHICLE_CMD_*, 0 for a line in the shell
		int32_t result;
		std::string text; ///< what the shell has printed
		std::optional<px4::vehicle_command_s> next; ///< to send when this one is accepted. The request ends with its answer
	};

	/** @return the number of the request */
	uint32_t add(uint32_t command, const std::optional<px4::vehicle_command_s> &next = {});

	const Request &get(uint32_t id) const { return _requests.at(id); }

	void set_shell_result(uint32_t id, int32_t result, const std::string &text);

	/** @return the next command, if this was the answer to the first of two */
	std::optional<px4::vehicle_command_s> handle_answer(const px4::vehicle_command_ack_s &answer);

private:
	std::vector<Request> _requests{};
};

/** @param system_id MAV_SYS_ID */
px4::vehicle_command_s make_command(uint32_t system_id, uint32_t command, const double (&parameters)[7]);
