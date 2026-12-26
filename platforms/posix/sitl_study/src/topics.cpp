#include "topics.hpp"
#include "failure.hpp"

#include <cstring>

static constexpr size_t MOST_UNREAD = 16; ///< the longest queue of a topic in PX4

uint32_t Topics::add(const px4_topic_t &topic, Direction direction)
{
	_topics.push_back({topic.name, topic.fields, direction, topic.size, topic.size, {}, {}});
	return static_cast<uint32_t>(_topics.size()) - 1;
}

void Topics::set_px4_definition(uint32_t id, const std::string &px4_fields)
{
	Topic &topic = _topics.at(id);
	const MessageLayout program{topic.fields};
	const MessageLayout px4{px4_fields};
	const bool is_from_px4 = topic.direction == Direction::FromPx4;

	if (const MessageLayout::Field *missing = is_from_px4 ? find_missing_field(program, px4) : find_missing_field(px4, program)) {
		throw Failure{PX4_SITL_ERROR_DEFINITION, topic.name + (is_from_px4 ? ": the program needs \"" : ": PX4 needs \"") + missing->type + ' ' + missing->name
			      + (is_from_px4 ? "\", which this PX4 does not have" : "\", which the program does not know")};
	}

	topic.px4_size = px4.size();
	topic.copy = is_from_px4 ? MessageCopy{px4, program} : MessageCopy{program, px4};
}

void Topics::store(uint32_t id, const uint8_t *message, size_t size)
{
	Topic &topic = _topics.at(id);

	if (topic.unread.size() == MOST_UNREAD) { // the program does not read them
		topic.unread.pop_front();
	}

	topic.unread.emplace_back(message, message + size);
}

bool Topics::read(uint32_t id, void *message, size_t size)
{
	Topic &topic = find(id, Direction::FromPx4, size);

	if (topic.unread.empty()) {
		return false;
	}

	const std::vector<uint8_t> &next = topic.unread.front();

	if (next.size() == topic.px4_size) {
		std::memcpy(message, topic.copy ? (*topic.copy)(next.data()).data() : next.data(), size);
	}

	topic.unread.pop_front();
	return true;
}

std::vector<uint8_t> Topics::convert_for_px4(uint32_t id, const void *message, size_t size)
{
	const Topic &topic = find(id, Direction::ToPx4, size);
	const uint8_t *bytes = static_cast<const uint8_t *>(message);
	return topic.copy ? (*topic.copy)(bytes) : std::vector<uint8_t>(bytes, bytes + size);
}

Topics::Topic &Topics::find(uint32_t id, Direction direction, size_t size)
{
	Topic &topic = _topics.at(id);

	if (topic.direction != direction || topic.size != size) {
		throw Failure{PX4_SITL_ERROR_ARGUMENT, topic.name + " has messages of " + std::to_string(topic.size) + " bytes"};
	}

	return topic;
}
