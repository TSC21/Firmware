/**
 * @file topics.hpp
 *
 * The topics that the program has subscribed to or publishes, in the program's own definition of them
 */

#pragma once

#include "message_layout.hpp"

#include <px4/topic.h>

#include <cstdint>
#include <deque>
#include <optional>
#include <string>
#include <vector>

class Topics
{
public:
	enum class Direction { FromPx4, ToPx4 };

	/** @return its number, which stands for it in all messages */
	uint32_t add(const px4_topic_t &topic, Direction direction);

	/**
	 * PX4 has the topic in another definition. Throws a Failure if the program cannot work with it
	 * @param px4_fields as px4_topic.fields
	 */
	void set_px4_definition(uint32_t id, const std::string &px4_fields);

	/** A message has come from PX4 */
	void store(uint32_t id, const uint8_t *message, size_t size);

	/** @return false if there is none that has not been read */
	bool read(uint32_t id, void *message, size_t size);

	/** @return the message as PX4 knows it */
	std::vector<uint8_t> convert_for_px4(uint32_t id, const void *message, size_t size);

private:
	struct Topic {
		std::string name;
		std::string fields;
		Direction direction;
		size_t size; ///< of the message in the program
		size_t px4_size; ///< of the message in PX4
		std::optional<MessageCopy> copy; ///< if the definitions are different
		std::deque<std::vector<uint8_t>> unread; ///< as PX4 has sent them
	};

	Topic &find(uint32_t id, Direction direction, size_t size);

	std::vector<Topic> _topics{};
};
