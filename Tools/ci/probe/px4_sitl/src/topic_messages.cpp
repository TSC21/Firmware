#include "topic_messages.hpp"

#include <cstring>

#include "step_protocol.h"
#include <px4_sitl/topics.hpp>

namespace px4::sitl
{

namespace
{

template<typename Data>
bool read(const TopicReader &reader, Data &data)
{
	if (reader.topic().id != TopicId<Data>::ID || reader.instance() != 0) {
		return false;
	}

	std::memcpy(&data, reader.data(), sizeof(Data));
	return true;
}

Mode mode_of(std::uint8_t navigation_state)
{
	switch (navigation_state) {
	case vehicle_status_s::NAVIGATION_STATE_MANUAL: return Mode::manual;

	case vehicle_status_s::NAVIGATION_STATE_ALTCTL: return Mode::altitude;

	case vehicle_status_s::NAVIGATION_STATE_POSCTL: return Mode::position;

	case vehicle_status_s::NAVIGATION_STATE_AUTO_MISSION: return Mode::mission;

	case vehicle_status_s::NAVIGATION_STATE_AUTO_LOITER: return Mode::hold;

	case vehicle_status_s::NAVIGATION_STATE_AUTO_RTL: return Mode::return_to_launch;

	case vehicle_status_s::NAVIGATION_STATE_ACRO: return Mode::acro;

	case vehicle_status_s::NAVIGATION_STATE_OFFBOARD: return Mode::offboard;

	case vehicle_status_s::NAVIGATION_STATE_STAB: return Mode::stabilized;

	case vehicle_status_s::NAVIGATION_STATE_AUTO_TAKEOFF: return Mode::takeoff;

	case vehicle_status_s::NAVIGATION_STATE_AUTO_LAND: return Mode::land;

	default: return Mode::other;
	}
}

} // namespace

const std::vector<Topic> &state_topics()
{
	static const std::vector<Topic> topics{topic_of<vehicle_status_s>(), topic_of<vehicle_attitude_s>(), topic_of<vehicle_local_position_s>(),
					       topic_of<vehicle_land_detected_s>(), topic_of<battery_status_s>(), topic_of<vehicle_command_ack_s>()};
	return topics;
}

void write_topic(const Topic &topic, int instance, const void *data, std::vector<std::uint8_t> &bytes)
{
	const step_protocol::Topic header{topic.hash, topic.id, static_cast<std::uint16_t>(data ? topic.size : 0), static_cast<std::uint8_t>(instance), {}};
	const auto *head = reinterpret_cast<const std::uint8_t *>(&header);
	bytes.insert(bytes.end(), head, head + sizeof(header));

	if (data) {
		const auto *body = static_cast<const std::uint8_t *>(data);
		bytes.insert(bytes.end(), body, body + topic.size);
	}
}

bool TopicReader::next()
{
	step_protocol::Topic header;

	if (static_cast<std::size_t>(_end - _bytes) < sizeof(header)) {
		return false;
	}

	std::memcpy(&header, _bytes, sizeof(header));
	_bytes += sizeof(header);

	if (static_cast<std::size_t>(_end - _bytes) < header.size) {
		return false;
	}

	_topic = {header.id, header.hash, header.size};
	_instance = header.instance;
	_data = _bytes;
	_bytes += header.size;
	return true;
}

void write_command(const Command &command, std::vector<std::uint8_t> &bytes)
{
	vehicle_command_s data{};
	data.command = command.id;
	data.param1 = static_cast<float>(command.params[0]);
	data.param2 = static_cast<float>(command.params[1]);
	data.param3 = static_cast<float>(command.params[2]);
	data.param4 = static_cast<float>(command.params[3]);
	data.param5 = command.params[4];
	data.param6 = command.params[5];
	data.param7 = static_cast<float>(command.params[6]);
	data.target_system = 0; // whoever this PX4 is
	data.target_component = 0;
	data.source_system = 255;
	data.source_component = 1;
	data.from_external = true;
	write_topic(topic_of<decltype(data)>(), 0, &data, bytes);
}

void write_sticks(const Sticks &sticks, std::vector<std::uint8_t> &bytes)
{
	manual_control_setpoint_s data{};
	data.valid = true;
	data.data_source = manual_control_setpoint_s::SOURCE_MAVLINK_0;
	data.roll = sticks.roll;
	data.pitch = sticks.pitch;
	data.yaw = sticks.yaw;
	data.throttle = sticks.throttle;
	write_topic(topic_of<decltype(data)>(), 0, &data, bytes);
}

void update_state(const TopicReader &reader, State &state, std::vector<Answer> &answers)
{
	vehicle_status_s status;
	vehicle_attitude_s attitude;
	vehicle_local_position_s position;
	vehicle_land_detected_s land;
	battery_status_s battery;
	vehicle_command_ack_s answer;

	if (read(reader, status)) {
		state.armed = status.arming_state == vehicle_status_s::ARMING_STATE_ARMED;
		state.ready_to_arm = status.pre_flight_checks_pass;
		state.failsafe = status.failsafe;
		state.mode = mode_of(status.nav_state);

	} else if (read(reader, attitude)) {
		state.attitude = {attitude.q[0], attitude.q[1], attitude.q[2], attitude.q[3]};

	} else if (read(reader, position)) {
		state.position = {position.x, position.y, position.z};
		state.velocity = {position.vx, position.vy, position.vz};

	} else if (read(reader, land)) {
		state.landed = land.landed;

	} else if (read(reader, battery)) {
		state.battery = battery.remaining;

	} else if (read(reader, answer)) {
		answers.push_back({static_cast<std::uint16_t>(answer.command), answer.result == vehicle_command_ack_s::VEHICLE_CMD_RESULT_ACCEPTED});
	}
}

} // namespace px4::sitl
