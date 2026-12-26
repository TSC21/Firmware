/** What happens when PX4's definition of a message and that of the program differ */

#include "../src/message_layout.hpp"

#include <px4/topics/esc_status.h>
#include <px4/topics/vehicle_attitude.h>
#include <px4/topics/vehicle_local_position.h>

#include <cstdio>
#include <cstring>
#include <cstdlib>

static int failures = 0;
#define CHECK(condition) do { if (!(condition)) { std::printf("%s:%d: %s\n", __FILE__, __LINE__, #condition); failures++; } } while (0)

static std::string without(std::string fields, const std::string &field)
{
	const size_t at = fields.find(field);
	CHECK(at != std::string::npos);
	return fields.erase(at, field.size());
}

static std::string replaced(std::string fields, const std::string &from, const std::string &to)
{
	const size_t at = fields.find(from);
	CHECK(at != std::string::npos);
	return fields.replace(at, from.size(), to);
}

static std::string missing(const MessageLayout &wanted, const MessageLayout &available)
{
	const MessageLayout::Field *field = find_missing_field(wanted, available);
	return field ? field->type + ' ' + field->name : "";
}

int main()
{
	using namespace px4;
	const std::string attitude = topic::vehicle_attitude.fields;
	const MessageLayout program{attitude};

	// GIVEN the definition of the program, THEN sizes and offsets are those of the compiler
	CHECK(program.size() == sizeof(vehicle_attitude_s));
	CHECK(program.fields().at(2).name == "q" && program.fields().at(2).offset == offsetof(vehicle_attitude_s, q));
	CHECK(MessageLayout{topic::vehicle_local_position.fields}.size() == sizeof(vehicle_local_position_s));

	// Nested messages too
	const MessageLayout esc{topic::esc_status.fields};
	CHECK(esc.size() == sizeof(esc_status_s));
	bool is_found = false;

	for (const MessageLayout::Field &field : esc.fields()) {
		is_found |= field.name == "esc[3].esc_rpm"
			    && field.offset == offsetof(esc_status_s, esc) + 3 * sizeof(esc_report_s) + offsetof(esc_report_s, esc_rpm);
	}

	CHECK(is_found);

	// GIVEN a PX4 with a new field
	const MessageLayout newer{replaced(attitude, "float[4] q;", "double added;float[4] q;")};
	uint8_t from_px4[256] {};
	const float q[4] {1.f, 2.f, 3.f, 4.f};
	std::memcpy(from_px4 + 24, q, sizeof(q));

	// THEN the program still reads its own fields, and cannot publish, because PX4 would read a zero
	CHECK(missing(program, newer) == "");
	const std::vector<uint8_t> message = MessageCopy{newer, program}(from_px4);
	CHECK(message.size() == sizeof(vehicle_attitude_s) && std::memcmp(message.data() + offsetof(vehicle_attitude_s, q), q, sizeof(q)) == 0);
	CHECK(missing(newer, program) == "double added");

	// GIVEN a PX4 where a field has another name or type, THEN the program learns which one
	CHECK(missing(program, MessageLayout{replaced(attitude, "quat_reset_counter", "reset_counter")}) == "uint8_t quat_reset_counter");
	CHECK(missing(program, MessageLayout{replaced(attitude, "float[4] q;", "double[4] q;")}) == "float[4] q");

	// GIVEN a PX4 with fewer fields, THEN the program can publish, and cannot read what is not there
	const MessageLayout older{without(attitude, "float[4] delta_q_reset;")};
	CHECK(missing(older, program) == "");
	CHECK(missing(program, older) == "float[4] delta_q_reset");

	std::printf("%d failures\n", failures);
	return failures != 0;
}
