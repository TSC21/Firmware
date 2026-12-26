/**
 * @file px4/event.h
 *
 * Something that PX4 tells its user, such as why it does not arm. px4/events.hpp has one
 * object for each event, generated from PX4's definitions. They come with the topic event:
 *
 *     auto events = sitl.subscribe(px4::topic::event).value();
 *
 *     while (events.update()) {
 *             if (auto armed = px4::event::commander_armed_by.read(events.get())) {
 *                     const auto [reason] = *armed;
 *             }
 *     }
 */

#pragma once

#include <px4/topics/event.h>

#include <cstring>
#include <optional>
#include <tuple>

namespace px4
{

/** @tparam Arguments of the event, in the order of its text */
template<typename... Arguments>
struct Event {
	uint32_t id;
	const char *text; ///< with {1}, {2} for the arguments

	/** @return the arguments if the message is this event */
	std::optional<std::tuple<Arguments...>> read(const event_s &message) const
	{
		if (message.id != id) {
			return {};
		}

		std::tuple<Arguments...> arguments;
		[[maybe_unused]] const uint8_t *next = message.arguments;
		std::apply([&next](Arguments & ... argument) { ((std::memcpy(&argument, next, sizeof(argument)), next += sizeof(argument)), ...); },
		arguments);
		return arguments;
	}
};

} // namespace px4
