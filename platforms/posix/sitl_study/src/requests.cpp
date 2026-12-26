#include "requests.hpp"

#include <px4/sitl.h>

static constexpr uint16_t OUR_COMPONENT = 191; // MAV_COMP_ID_ONBOARD_COMPUTER, tells our commands from others

uint32_t Requests::add(uint32_t command, const std::optional<px4::vehicle_command_s> &next)
{
	_requests.push_back({command, PX4_SITL_PENDING, "", next});
	return static_cast<uint32_t>(_requests.size()) - 1;
}

void Requests::set_shell_result(uint32_t id, int32_t result, const std::string &text)
{
	Request &request = _requests.at(id);
	request.result = result;
	request.text = text;
}

/** vehicle_command_ack has the command but no number: the oldest open request with that command gets it */
std::optional<px4::vehicle_command_s> Requests::handle_answer(const px4::vehicle_command_ack_s &answer)
{
	if (answer.target_component != OUR_COMPONENT) {
		return {};
	}

	for (Request &request : _requests) {
		const bool is_open = request.result == PX4_SITL_PENDING || request.result == PX4_SITL_IN_PROGRESS;

		if (is_open && request.command == answer.command) {
			if (request.next && answer.result == PX4_SITL_ACCEPTED) {
				const px4::vehicle_command_s next = *request.next;
				request.next.reset();
				request.command = next.command;
				return next;
			}

			request.result = answer.result;
			return {};
		}
	}

	return {};
}

px4::vehicle_command_s make_command(uint32_t system_id, uint32_t command, const double (&parameters)[7])
{
	px4::vehicle_command_s message{};
	message.command = command;
	message.param1 = static_cast<float>(parameters[0]);
	message.param2 = static_cast<float>(parameters[1]);
	message.param3 = static_cast<float>(parameters[2]);
	message.param4 = static_cast<float>(parameters[3]);
	message.param5 = parameters[4];
	message.param6 = parameters[5];
	message.param7 = static_cast<float>(parameters[6]);
	message.target_system = system_id;
	message.target_component = 1;
	message.source_system = system_id;
	message.source_component = OUR_COMPONENT;
	message.from_external = true;
	return message;
}
