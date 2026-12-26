/**
 * @file px4_sitl.cpp
 *
 * The same on every system: the messages, the order of things.
 */
#include "process.hpp"

#include <cstring>
#include <fstream>
#include <utility>

#if defined(__GNUC__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#endif
#include <mavlink.h>
#if defined(__GNUC__)
#pragma GCC diagnostic pop
#endif

namespace px4_sitl
{

namespace
{

constexpr int COMMAND_FAILED = -1;

mavlink_hil_sensor_t to_mavlink(const Sensors &sensors)
{
	mavlink_hil_sensor_t message{};
	message.time_usec = sensors.time_us;
	message.xacc = sensors.acceleration_frd_m_s2[0];
	message.yacc = sensors.acceleration_frd_m_s2[1];
	message.zacc = sensors.acceleration_frd_m_s2[2];
	message.xgyro = sensors.angular_velocity_frd_rad_s[0];
	message.ygyro = sensors.angular_velocity_frd_rad_s[1];
	message.zgyro = sensors.angular_velocity_frd_rad_s[2];
	message.temperature = sensors.temperature_c;
	message.fields_updated = HIL_SENSOR_UPDATED_XACC | HIL_SENSOR_UPDATED_YACC | HIL_SENSOR_UPDATED_ZACC
				 | HIL_SENSOR_UPDATED_XGYRO | HIL_SENSOR_UPDATED_YGYRO | HIL_SENSOR_UPDATED_ZGYRO;

	if (sensors.magnetic_field_frd_gauss) {
		message.xmag = (*sensors.magnetic_field_frd_gauss)[0];
		message.ymag = (*sensors.magnetic_field_frd_gauss)[1];
		message.zmag = (*sensors.magnetic_field_frd_gauss)[2];
		message.fields_updated |= HIL_SENSOR_UPDATED_XMAG | HIL_SENSOR_UPDATED_YMAG | HIL_SENSOR_UPDATED_ZMAG;
	}

	if (sensors.pressure_pa) {
		message.abs_pressure = *sensors.pressure_pa * 0.01f; // hPa
		message.fields_updated |= HIL_SENSOR_UPDATED_ABS_PRESSURE | HIL_SENSOR_UPDATED_PRESSURE_ALT | HIL_SENSOR_UPDATED_TEMPERATURE;
	}

	if (sensors.differential_pressure_pa) {
		message.diff_pressure = *sensors.differential_pressure_pa * 0.01f; // hPa
		message.fields_updated |= HIL_SENSOR_UPDATED_DIFF_PRESSURE;
	}

	return message;
}

mavlink_hil_gps_t to_mavlink(const Gnss &gnss, uint64_t time_us)
{
	mavlink_hil_gps_t message{};
	message.time_usec = time_us;
	message.fix_type = gnss.fix;
	message.lat = static_cast<int32_t>(gnss.latitude_deg * 1e7);
	message.lon = static_cast<int32_t>(gnss.longitude_deg * 1e7);
	message.alt = static_cast<int32_t>(gnss.altitude_m * 1e3); // mm
	message.eph = static_cast<uint16_t>(gnss.horizontal_accuracy_m * 100.f); // cm
	message.epv = static_cast<uint16_t>(gnss.vertical_accuracy_m * 100.f);
	message.vn = static_cast<int16_t>(gnss.velocity_ned_m_s[0] * 100.f); // cm/s
	message.ve = static_cast<int16_t>(gnss.velocity_ned_m_s[1] * 100.f);
	message.vd = static_cast<int16_t>(gnss.velocity_ned_m_s[2] * 100.f);
	message.vel = UINT16_MAX; // PX4 computes it
	message.cog = UINT16_MAX; // unknown
	message.satellites_visible = gnss.satellites;
	return message;
}

/** Between MAVLink messages: topics of uORB (simulator_mavlink/TopicLink.hpp) */
struct TopicHeader {
	uint8_t magic{0xB0};
	char kind{};         ///< S and A: a name follows, for a topic to subscribe to or to publish. D: its struct. U: unknown
	uint8_t number{};
	uint8_t instance{};
	uint32_t size{};     ///< of the struct
};

constexpr size_t TOPIC_NAME_SIZE = 64;

} // namespace

/*
 * Commands: the text and a byte 0, then the output and the bytes 0 and exit code (px4_daemon/server.cpp)
 */

struct Command::Connection {
	Stream stream{}; // not open: the command has ended
	std::string output{};
	int exit_code{COMMAND_FAILED};
	bool ended{false};
};

Command::Command() : _connection(new Connection) {}
Command::~Command() = default;
Command::Command(Command &&) noexcept = default;
Command &Command::operator=(Command &&) noexcept = default;

bool Command::ended()
{
	char buffer[1024];
	int size = 0;

	if (!_connection->stream.is_open()) {
		return true;
	}

	while (!_connection->ended && (size = _connection->stream.receive(buffer, sizeof(buffer), 0)) != 0) {
		if (size > 0) {
			_connection->output.append(buffer, static_cast<size_t>(size));
			continue;
		}

		_connection->ended = true;
		std::string &output = _connection->output;

		if (output.size() >= 2 && output[output.size() - 2] == '\0') {
			_connection->exit_code = static_cast<signed char>(output.back());
			output.resize(output.size() - 2);
		}
	}

	return _connection->ended;
}

int Command::exit_code() const { return _connection->exit_code; }
const std::string &Command::output() const { return _connection->output; }

/*
 * Vehicle
 */

struct Vehicle::Implementation {
	Config config{};
	std::string folder{};
	Process process{};
	Stream link{};
	mavlink_message_t message{}; ///< the last one from px4
	mavlink_message_t incomplete{};
	mavlink_status_t parser{};
	uint8_t input[4096];
	int input_size{0}, input_read{0};
	uint64_t time_us{0};
	bool step_open{false};

	struct Topic {
		std::string name;
		std::shared_ptr<void> value; ///< null if it is published
		size_t size;
	};
	std::vector<Topic> topics{};    ///< the index is the number on the connection
	std::vector<uint8_t> output{};  ///< for the next step
	std::vector<uint8_t> frame{};   ///< of a topic, as far as it has come
	std::string unknown_topic{};

	void append(const void *data, size_t size)
	{
		output.insert(output.end(), static_cast<const uint8_t *>(data), static_cast<const uint8_t *>(data) + size);
	}

	uint8_t add_topic(char kind, const std::string &name, int instance, std::shared_ptr<void> value, size_t size)
	{
		char text[TOPIC_NAME_SIZE] {};
		name.copy(text, sizeof(text) - 1);
		TopicHeader header;
		header.kind = kind;
		header.number = static_cast<uint8_t>(topics.size());
		header.instance = static_cast<uint8_t>(instance);
		header.size = static_cast<uint32_t>(size);
		append(&header, sizeof(header));
		append(text, sizeof(text));
		topics.push_back({name, std::move(value), size});
		return header.number;
	}

	/** @return false if the byte does not belong to a topic */
	bool parse_topic(uint8_t byte)
	{
		if (frame.empty() && (byte != TopicHeader{}.magic || parser.parse_state > MAVLINK_PARSE_STATE_IDLE)) {
			return false;
		}

		frame.push_back(byte);
		TopicHeader header;

		if (frame.size() < sizeof(header)) {
			return true;
		}

		memcpy(&header, frame.data(), sizeof(header));

		if (frame.size() == sizeof(header) + (header.kind == 'D' ? header.size : 0)) {
			if (header.kind == 'D' && header.number < topics.size() && header.size == topics[header.number].size) {
				memcpy(topics[header.number].value.get(), frame.data() + sizeof(header), header.size);

			} else if (header.kind == 'U' && header.number < topics.size()) {
				unknown_topic = topics[header.number].name;
			}

			frame.clear();
		}

		return true;
	}

	/** What px4 has printed last is the best explanation */
	Result ended() const
	{
		std::ifstream log(folder + "/px4.log", std::ios::binary);
		std::string line, last;

		while (std::getline(log, line)) { last = line.empty() ? last : line; }

		return {Error::Ended, "px4 has ended. The last line of " + folder + "/px4.log: " + last};
	}

	/** The next message from px4 */
	Result receive()
	{
		for (;;) {
			while (input_read < input_size) {
				mavlink_status_t status;
				const uint8_t byte = input[input_read++];

				if (!parse_topic(byte) && mavlink_frame_char_buffer(&incomplete, &parser, byte, &message, &status) == MAVLINK_FRAMING_OK) {
					return {};
				}
			}

			input_read = 0;
			input_size = link.receive(input, sizeof(input), config.timeout_ms);

			if (input_size == 0) {
				return {Error::Timeout, "px4 has not answered after " + std::to_string(config.timeout_ms) + " ms"};
			}

			if (input_size < 0) {
				input_size = 0;
				return ended();
			}
		}
	}
};

Vehicle::Vehicle() = default;
Vehicle::~Vehicle() { stop(); }
Vehicle::Vehicle(Vehicle &&) noexcept = default;
Vehicle &Vehicle::operator=(Vehicle &&other) noexcept
{
	stop();
	_implementation = std::move(other._implementation);
	return *this;
}

Result Vehicle::start(const Config &config)
{
	stop();
	std::unique_ptr<Implementation> vehicle(new Implementation);
	vehicle->config = config;
	vehicle->folder = make_folder(config.folder);
	Stream for_px4;

	const std::string px4 = absolute_path(config.px4), etc = absolute_path(config.etc);

	if (vehicle->folder.empty() || px4.empty() || etc.empty()) {
		return {Error::Argument, vehicle->folder.empty() ? "cannot create the folder " + config.folder : "no such file or folder: " + (px4.empty() ? config.px4 : config.etc)};
	}

	if (!Stream::create_pair(vehicle->link, for_px4)) {
		return {Error::System, "cannot create a connection"};
	}

	std::vector<std::string> environment{config.environment};
	environment.push_back("PX4_SIM_MODEL=" + config.model);
	environment.push_back("PX4_SIM_FD=0");                          // the connection is px4's standard input, except in this process
	environment.push_back("PX4_RUNTIME_DIR=" + vehicle->folder);    // and not /tmp, which all instances of this computer share

	if (!config.network) {
		environment.push_back("PX4_SIM_NETWORK=none");
		environment.push_back("PX4_ROS2_MIDDLEWARE=none");
	}

	const std::vector<std::string> arguments{"-d", "-i", std::to_string(config.instance), "-w", vehicle->folder, etc};
	const Result started = config.in_this_process ? Process::run_here(px4, arguments, environment, std::move(for_px4))
			       : vehicle->process.start(px4, arguments, environment, for_px4, vehicle->folder + "/px4.log");
	for_px4.close(); // or we would not see the end of px4

	if (!started) {
		return started;
	}

	// PX4 asks for the first step with a heartbeat, when its startup script has ended
	Result received;

	do {
		received = vehicle->receive();
	} while (received && vehicle->message.msgid != MAVLINK_MSG_ID_HEARTBEAT);

	if (!received) {
		vehicle->process.end(1000);
		return {received.error == Error::Ended ? Error::Startup : received.error, received.text};
	}

	_implementation = std::move(vehicle);
	return {};
}

Result Vehicle::step(const Sensors &sensors, Actuators &actuators)
{
	const Result begun = begin_step(sensors);
	return begun ? finish_step(actuators) : begun;
}

Result Vehicle::begin_step(const Sensors &sensors)
{
	if (!_implementation) {
		return {Error::Ended, "not started"};
	}

	Implementation &vehicle = *_implementation;

	if (vehicle.step_open || sensors.time_us <= vehicle.time_us) {
		return {Error::Argument, vehicle.step_open ? "the step before is not finished" : "time must grow"};
	}

	uint8_t buffer[MAVLINK_MAX_PACKET_LEN];
	mavlink_message_t message;

	// First what belongs to this step (also the topics that are in the output already), last the message that moves time
	if (sensors.gnss) {
		const mavlink_hil_gps_t gnss = to_mavlink(*sensors.gnss, sensors.time_us);
		mavlink_msg_hil_gps_encode(1, 200, &message, &gnss);
		vehicle.append(buffer, mavlink_msg_to_send_buffer(buffer, &message));
	}

	const mavlink_hil_sensor_t values = to_mavlink(sensors);
	mavlink_msg_hil_sensor_encode(1, 200, &message, &values);
	vehicle.append(buffer, mavlink_msg_to_send_buffer(buffer, &message));
	const bool sent = vehicle.link.send(vehicle.output.data(), vehicle.output.size());
	vehicle.output.clear();

	if (!sent) {
		return vehicle.ended();
	}

	vehicle.time_us = sensors.time_us;
	vehicle.step_open = true;
	return {};
}

Result Vehicle::finish_step(Actuators &actuators)
{
	if (!_implementation || !_implementation->step_open) {
		return {Error::Argument, "no step has begun"};
	}

	Implementation &vehicle = *_implementation;
	mavlink_hil_actuator_controls_t controls{};

	do {
		const Result received = vehicle.receive();

		if (!received) {
			return received;
		}

		if (vehicle.message.msgid == MAVLINK_MSG_ID_HIL_ACTUATOR_CONTROLS) {
			mavlink_msg_hil_actuator_controls_decode(&vehicle.message, &controls);
		}
	} while (controls.time_usec < vehicle.time_us);

	vehicle.step_open = false;
	actuators.time_us = controls.time_usec;
	actuators.armed = (controls.mode & MAV_MODE_FLAG_SAFETY_ARMED) != 0;
	memcpy(actuators.controls.data(), controls.controls, sizeof(controls.controls));

	if (!vehicle.unknown_topic.empty()) {
		return {Error::Argument, "this px4 has no topic " + std::exchange(vehicle.unknown_topic, {}) + ", or its struct has another size"};
	}

	return {};
}

void Vehicle::subscribe(const std::string &name, int topic_instance, std::shared_ptr<void> value, size_t size)
{
	if (_implementation) {
		_implementation->add_topic('S', name, topic_instance, std::move(value), size);
	}
}

void Vehicle::publish(const std::string &name, const void *value, size_t size)
{
	if (!_implementation) {
		return;
	}

	Implementation &vehicle = *_implementation;
	TopicHeader header;
	header.kind = 'D';
	header.size = static_cast<uint32_t>(size);

	while (header.number < vehicle.topics.size() && (vehicle.topics[header.number].value || vehicle.topics[header.number].name != name)) {
		header.number++;
	}

	if (header.number == vehicle.topics.size()) {
		vehicle.add_topic('A', name, 0, nullptr, size);
	}

	vehicle.append(&header, sizeof(header));
	vehicle.append(value, size);
}

Command Vehicle::run(const std::string &line)
{
	return _implementation ? run_at(_implementation->folder, _implementation->config.instance, line) : Command{};
}

Command Vehicle::run_at(const std::string &folder, int instance, const std::string &line)
{
	Command command;
	command._connection->stream = Stream::connect_to_commands(folder, instance);

	if (!command._connection->stream.is_open() || !command._connection->stream.send(line.c_str(), line.size() + 1)) {
		command._connection->ended = true;
	}

	return command;
}

ExitStatus Vehicle::exit_status() { return _implementation ? _implementation->process.status() : ExitStatus{}; }
int Vehicle::process_id() const { return _implementation ? _implementation->process.id() : 0; }

void Vehicle::stop()
{
	if (_implementation) {
		if (_implementation->process.is_ours() && !_implementation->config.in_this_process) {
			_implementation->link.end(); // px4 ends when its simulator goes. If it cannot, it is ended after a second
		}

		_implementation->process.end(1000);
		_implementation.reset();
	}
}

} // namespace px4_sitl
