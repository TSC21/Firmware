#include "instance.hpp"
#include "sensor_messages.hpp"

#include <px4/topics/actuator_armed.h>
#include <px4/topics/actuator_outputs.h>

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <cstring>

using sitl_link::Reader;
using sitl_link::Type;
using sitl_link::Writer;
using Direction = Topics::Direction;

/*
 * Life
 */

static std::unique_ptr<Link> make_link(const px4_sitl_options_t &options)
{
	LinkOptions link;
	link.px4_dir = options.px4_dir;
	link.work_dir = options.work_dir;
	link.address = options.address ? options.address : "";
	link.instance = options.instance;
	link.network = options.network != 0;
	link.timeout = std::chrono::milliseconds(options.timeout_ms);
	link.environment.push_back(std::string{"PX4_SIM_MODEL="} + options.model);

	for (const char *const *variable = options.environment; variable && *variable; variable++) {
		link.environment.push_back(*variable);
	}

#if !defined(_WIN32)

	if (options.where == PX4_SITL_THIS_PROCESS && std::getenv("PX4_SITL_COPIES") != nullptr) {
		return make_library_link(link);
	}

#endif

	return make_socket_link(link, options.where == PX4_SITL_PROCESS ? PX4Place::OwnProcess :
				options.where == PX4_SITL_THIS_PROCESS ? PX4Place::ThisProcess : PX4Place::Elsewhere);
}

void px4_sitl::start(const px4_sitl_options_t &options)
{
	_log.open(std::string{options.work_dir} + "/px4.log");
	_has_own_physics = std::strncmp(options.model, "sihsim_", 7) == 0;

	try {
		_link = make_link(options);

		// The first answer comes when the startup script has ended
		_outputs_id = open_topic(px4::topic::actuator_outputs_sim, Direction::FromPx4, 0);
		_armed_id = open_topic(px4::topic::actuator_armed, Direction::FromPx4, 0);
		_answers_id = open_topic(px4::topic::vehicle_command_ack, Direction::FromPx4, 0);
		_commands_id = open_topic(px4::topic::vehicle_command, Direction::ToPx4, 0);
		_system_id = static_cast<uint32_t>(parameter("MAV_SYS_ID", nullptr).value.as_int);

	} catch (const Failure &failure) {
		if (failure.status == PX4_SITL_ERROR_ENDED || failure.status == PX4_SITL_ERROR_STARTUP) {
			const std::string reason = _log.find_error();
			throw Failure{PX4_SITL_ERROR_STARTUP, failure.what() + (reason.empty() ? "" : ": " + reason)};
		}

		if (failure.status == PX4_SITL_ERROR_TIMEOUT && _link) {
			throw Failure{PX4_SITL_ERROR_TIMEOUT, "PX4's startup script has not ended in time"};
		}

		throw;
	}
}

void px4_sitl::stop()
{
	check_running();
	set_ended("PX4 has been stopped");
}

void px4_sitl::set_ended(const std::string &reason)
{
	_link.reset();
	_end_reason = reason;
	_is_in_step = false;
}

void px4_sitl::check_running() const
{
	if (!_link) {
		throw Failure{PX4_SITL_ERROR_ENDED, _end_reason};
	}
}

void px4_sitl::check_no_step() const
{
	check_running();

	if (_is_in_step) {
		throw Failure{PX4_SITL_ERROR_ARGUMENT, "a step has begun and has not ended"};
	}
}

/*
 * Exchange
 */

void px4_sitl::ask()
{
	check_no_step();
	send(false, 0);
	receive();
}

void px4_sitl::send(bool is_step, uint64_t time_us)
{
	const sitl_link::Header header{static_cast<uint32_t>(_request.size()), sitl_link::VERSION, is_step, time_us};
	const uint8_t *bytes = reinterpret_cast<const uint8_t *>(&header);
	_request.insert(_request.begin(), bytes, bytes + sizeof(header));
	_link->send(_request);
	_request.clear();
}

void px4_sitl::receive()
{
	std::vector<uint8_t> reply;

	if (!_link->receive(reply)) {
		throw Failure{PX4_SITL_ERROR_TIMEOUT, "PX4 has not answered in time, it may still do. Its clock stands at " + std::to_string(_time_us) + " us"};
	}

	sitl_link::Header header;
	std::memcpy(&header, reply.data(), sizeof(header));
	_time_us = header.time_us;
	_answer = {};
	Reader message{reply.data() + sizeof(header), reply.size() - sizeof(header)};

	while (message.next()) {
		handle(message);
	}
}

void px4_sitl::handle(Reader &message)
{
	switch (message.type()) {
	case Type::Data: {
			const uint16_t id = message.take<uint16_t>();
			_topics.store(id, message.data(), message.size());
		}
		break;

	case Type::Fields:
		_answer.fields += (_answer.fields.empty() ? "" : "\n") + message.take_text(message.size());
		break;

	case Type::Unknown:
		_answer.is_unknown_topic = true;
		break;

	case Type::Parameter: {
			const std::string key = message.take_text(message.take<uint8_t>());
			const size_t space = key.find(' ');

			if (space != std::string::npos) { // otherwise PX4 does not know it
				px4_sitl_value_t value{};
				value.is_float = key.compare(0, space, "float") == 0;
				value.value.as_int = message.take<int32_t>();
				_answer.parameters[key.substr(space + 1)] = value;
			}
		}
		break;

	case Type::Command: {
			const uint16_t id = message.take<uint16_t>();
			const int32_t result = message.take<int32_t>();
			_requests.set_shell_result(id, result, message.take_text(message.size()));
		}
		break;

	default:
		break;
	}
}

/*
 * Steps
 */

void px4_sitl::begin_step(const std::vector<px4_sitl_sensors_t> &sensors)
{
	check_no_step();

	if (_has_own_physics != sensors.empty()) {
		throw Failure{PX4_SITL_ERROR_ARGUMENT, _has_own_physics ? "this model flies in PX4's own simulator, which has its own sensors" : "this model flies in the program, which has to give sensors"};
	}

	if (!sensors.empty()) {
		check_sensors(sensors[0], _time_us);
		std::vector<uint8_t> messages;

		for (size_t i = 0; i < sensors.size(); i++) {
			add_sensors(sensors[i], static_cast<uint8_t>(i), messages);
		}

		Writer message{_request};
		message.begin(Type::Simulator);
		message.add(messages.data(), messages.size());
		message.end();
	}

	send(true, sensors.empty() ? 0 : sensors[0].time_us);
	_is_in_step = true;
}

px4_sitl_outputs_t px4_sitl::end_step()
{
	check_running();

	if (!_is_in_step) {
		throw Failure{PX4_SITL_ERROR_ARGUMENT, "no step has begun"};
	}

	receive();
	_is_in_step = false;

	px4::actuator_armed_s armed;
	px4::actuator_outputs_s px4_outputs;
	px4::vehicle_command_ack_s answer;

	while (read(_armed_id, &armed, sizeof(armed))) {
		_is_armed = armed.armed;
	}

	while (read(_outputs_id, &px4_outputs, sizeof(px4_outputs))) {
		std::memcpy(_outputs, px4_outputs.output, sizeof(_outputs));
	}

	while (read(_answers_id, &answer, sizeof(answer))) {
		if (const auto next = _requests.handle_answer(answer)) {
			send_command(*next);
		}
	}

	px4_sitl_outputs_t outputs{};
	outputs.armed = _is_armed;
	outputs.time_us = _time_us;

	if (_is_armed) {
		std::copy(_outputs, _outputs + 16, outputs.actuator);
	}

	return outputs;
}

/*
 * Topics
 */

uint32_t px4_sitl::open_topic(const px4_topic_t &topic, Direction direction, uint32_t instance)
{
	const uint32_t id = _topics.add(topic, direction);
	Writer message{_request};
	message.begin(direction == Direction::FromPx4 ? Type::Subscribe : Type::Advertise);
	message.add(static_cast<uint8_t>(instance));
	message.add(static_cast<uint16_t>(id));
	message.add(topic.hash);
	message.add(topic.name, std::strlen(topic.name));
	message.end();
	ask();

	if (_answer.is_unknown_topic) {
		throw Failure{PX4_SITL_ERROR_NOT_FOUND, std::string{"this PX4 has no topic "} + topic.name
			      + (instance == 0 ? "" : ", or its instance " + std::to_string(instance) + " is not the next free one")};
	}

	if (!_answer.fields.empty()) { // another definition than ours
		_topics.set_px4_definition(id, _answer.fields);
	}

	return id;
}

void px4_sitl::publish(uint32_t id, const void *message, size_t size)
{
	check_no_step();
	const std::vector<uint8_t> converted = _topics.convert_for_px4(id, message, size);
	Writer data{_request};
	data.begin(Type::Data);
	data.add(static_cast<uint16_t>(id));
	data.add(converted.data(), converted.size());
	data.end();
}

const char *px4_sitl::topic_fields(const std::string &name)
{
	const px4_topic_t topic{name.c_str(), "", 0, 0}; // no hash, so PX4 answers with the fields
	const uint32_t id = _topics.add(topic, Direction::ToPx4);
	Writer message{_request};
	message.begin(Type::Subscribe);
	message.add(uint8_t{0});
	message.add(static_cast<uint16_t>(id));
	message.add(topic.hash);
	message.add(name.data(), name.size());
	message.end();
	ask();

	if (_answer.is_unknown_topic) {
		throw Failure{PX4_SITL_ERROR_NOT_FOUND, "this PX4 has no topic " + name};
	}

	return _answer.fields.c_str();
}

/*
 * Parameters
 */

px4_sitl_value_t px4_sitl::parameter(const std::string &name, const px4_sitl_value_t *new_value)
{
	const std::string key = std::string{new_value ? (new_value->is_float ? "float " : "int32_t ") : ""} + name;
	Writer message{_request};
	message.begin(Type::Parameter);
	message.add(static_cast<uint8_t>(key.size()));
	message.add(key.data(), key.size());

	if (new_value != nullptr) {
		message.add(new_value->value.as_int);
	}

	message.end();
	ask();

	const auto found = _answer.parameters.find(name);

	if (found == _answer.parameters.end()) {
		throw Failure{PX4_SITL_ERROR_NOT_FOUND, "this PX4 has no parameter " + name};
	}

	const px4_sitl_value_t value = found->second;

	if (new_value != nullptr && value.is_float != new_value->is_float) {
		throw Failure{PX4_SITL_ERROR_DEFINITION, name + " is a " + (value.is_float ? "float" : "int32_t") + " in this PX4"};
	}

	if (new_value != nullptr && value.value.as_int != new_value->value.as_int) {
		throw Failure{PX4_SITL_ERROR_ARGUMENT, "PX4 keeps the old value of " + name};
	}

	return value;
}

/*
 * Requests
 */

void px4_sitl::send_command(const px4::vehicle_command_s &command)
{
	publish(_commands_id, &command, sizeof(command));
}

uint32_t px4_sitl::command(uint32_t command, const double (&parameters)[7])
{
	send_command(make_command(_system_id, command, parameters));
	return _requests.add(command);
}

uint32_t px4_sitl::takeoff()
{
	using Command = px4::vehicle_command_s;
	send_command(make_command(_system_id, Command::VEHICLE_CMD_NAV_TAKEOFF, {NAN, NAN, NAN, NAN, NAN, NAN, NAN}));
	return _requests.add(Command::VEHICLE_CMD_NAV_TAKEOFF,
			     make_command(_system_id, Command::VEHICLE_CMD_COMPONENT_ARM_DISARM, {Command::ARMING_ACTION_ARM, 0., NAN, NAN, NAN, NAN, NAN}));
}

uint32_t px4_sitl::shell(const std::string &line)
{
	check_no_step();
	const uint32_t id = _requests.add(0);
	Writer message{_request};
	message.begin(Type::Command);
	message.add(static_cast<uint16_t>(id));
	message.add(line.data(), line.size());
	message.end();
	ask();
	return id;
}

const Requests::Request &px4_sitl::request(uint32_t id)
{
	const Requests::Request &asked = _requests.get(id);

	if (asked.command == 0 && asked.result == PX4_SITL_PENDING && !_is_in_step && _link) {
		ask(); // the shell answers whenever it is done
	}

	return asked;
}
