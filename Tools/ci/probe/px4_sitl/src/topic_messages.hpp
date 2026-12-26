/**
 * @file topic_messages.hpp
 *
 * Commands and state travel as uORB topics, PX4's own language, inside of the
 * step that they belong to.
 */

#pragma once

#include <px4_sitl/autopilot.hpp>

namespace px4::sitl
{

/** The topics that State and Answer are made of */
const std::vector<Topic> &state_topics();

/** Data: a topic. No data: the wish to get it from now on */
void write_topic(const Topic &topic, int instance, const void *data, std::vector<std::uint8_t> &bytes);
void write_command(const Command &command, std::vector<std::uint8_t> &bytes);
void write_sticks(const Sticks &sticks, std::vector<std::uint8_t> &bytes);

/** Goes through the topics that PX4 has published in a step */
class TopicReader
{
public:
	TopicReader(const std::uint8_t *bytes, std::size_t size) : _bytes(bytes), _end(bytes + size) {}
	bool next();
	const Topic &topic() const { return _topic; }
	int instance() const { return _instance; }
	const std::uint8_t *data() const { return _data; }

private:
	const std::uint8_t *_bytes;
	const std::uint8_t *_end;
	Topic _topic{};
	int _instance{0};
	const std::uint8_t *_data{nullptr};
};

void update_state(const TopicReader &reader, State &state, std::vector<Answer> &answers);

} // namespace px4::sitl
