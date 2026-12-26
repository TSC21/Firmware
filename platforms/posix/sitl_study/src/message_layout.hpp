/**
 * @file message_layout.hpp
 *
 * The fields of a uORB message as text, the way ULog has them, and how to copy a message
 * from the definition of one side to that of the other.
 */

#pragma once

#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

class MessageLayout
{
public:
	/** @param fields px4_topic.fields: "name:type field;...", nested messages in the lines after it */
	explicit MessageLayout(const std::string &fields);

	size_t size() const { return _size; }

	struct Field {
		std::string type; ///< with the length of an array, such as "float[4]"
		std::string name; ///< of a nested message with its path, such as "esc[2].esc_rpm"
		size_t offset;
		size_t size;
	};

	const std::vector<Field> &fields() const { return _fields; }

private:
	std::vector<Field> _fields{}; ///< without padding
	size_t _size{0};
};

/** @return the first field of `wanted` that `available` does not have with this name and type, or null */
const MessageLayout::Field *find_missing_field(const MessageLayout &wanted, const MessageLayout &available);

/** Copies the fields that both definitions have, the others are zero */
class MessageCopy
{
public:
	MessageCopy(const MessageLayout &source, const MessageLayout &target);

	std::vector<uint8_t> operator()(const uint8_t *source) const;

private:
	struct Part {
		size_t from;
		size_t to;
		size_t size;
	};

	std::vector<Part> _parts{};
	size_t _target_size;
};
