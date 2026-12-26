#include "message_layout.hpp"

#include <algorithm>
#include <cstring>
#include <map>

namespace
{

size_t size_of(const std::string &type)
{
	static const std::map<std::string, size_t> sizes {
		{"int8_t", 1}, {"uint8_t", 1}, {"bool", 1}, {"char", 1}, {"int16_t", 2}, {"uint16_t", 2},
		{"int32_t", 4}, {"uint32_t", 4}, {"float", 4}, {"int64_t", 8}, {"uint64_t", 8}, {"double", 8}
	};
	const auto found = sizes.find(type);
	return found != sizes.end() ? found->second : 0;
}

/** Adds the fields of one message type. @return the offset behind them */
size_t add_fields(const std::map<std::string, std::string> &types, const std::string &type_name, const std::string &path,
		  size_t offset, std::vector<MessageLayout::Field> &fields)
{
	const std::string &text = types.at(type_name);

	for (size_t start = 0; start < text.size();) {
		const size_t end = text.find(';', start);
		const size_t space = text.find(' ', start);
		const std::string type = text.substr(start, space - start);
		const std::string name = text.substr(space + 1, end - space - 1);
		const size_t bracket = type.find('[');
		const std::string base = type.substr(0, bracket);
		const size_t count = bracket == std::string::npos ? 1 : std::stoul(type.substr(bracket + 1));
		start = end + 1;

		if (const size_t size = size_of(base) * count) {
			if (name.rfind("_padding", 0) != 0) {
				fields.push_back({type, path + name, offset, size});
			}

			offset += size;

		} else {
			for (size_t i = 0; i < count; i++) {
				const std::string index = bracket == std::string::npos ? "" : '[' + std::to_string(i) + ']';
				offset = add_fields(types, base, path + name + index + '.', offset, fields);
			}
		}
	}

	return offset;
}

} // namespace

MessageLayout::MessageLayout(const std::string &fields)
{
	std::map<std::string, std::string> types;
	const std::string first = fields.substr(0, fields.find(':'));

	for (size_t start = 0; start < fields.size();) {
		const size_t end = std::min(fields.find('\n', start), fields.size());
		const size_t colon = fields.find(':', start);
		types[fields.substr(start, colon - start)] = fields.substr(colon + 1, end - colon - 1);
		start = end + 1;
	}

	_size = add_fields(types, first, "", 0, _fields);
}

static const MessageLayout::Field *find_field(const MessageLayout &layout, const MessageLayout::Field &wanted)
{
	for (const MessageLayout::Field &field : layout.fields()) {
		if (field.name == wanted.name && field.type == wanted.type) {
			return &field;
		}
	}

	return nullptr;
}

const MessageLayout::Field *find_missing_field(const MessageLayout &wanted, const MessageLayout &available)
{
	for (const MessageLayout::Field &field : wanted.fields()) {
		if (find_field(available, field) == nullptr) {
			return &field;
		}
	}

	return nullptr;
}

MessageCopy::MessageCopy(const MessageLayout &source, const MessageLayout &target) :
	_target_size(target.size())
{
	for (const MessageLayout::Field &field : target.fields()) {
		if (const MessageLayout::Field *from = find_field(source, field)) {
			_parts.push_back({from->offset, field.offset, field.size});
		}
	}
}

std::vector<uint8_t> MessageCopy::operator()(const uint8_t *source) const
{
	std::vector<uint8_t> target(_target_size);

	for (const Part &part : _parts) {
		std::memcpy(target.data() + part.to, source + part.from, part.size);
	}

	return target;
}
