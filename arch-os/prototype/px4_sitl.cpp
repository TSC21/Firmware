/**
 * @file px4_sitl.cpp
 *
 * The same on every system: the messages, the order of things.
 */
#include "process.hpp"

#include <cstring>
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
	uint8_t input[2048];
	int input_size{0}, input_read{0};
	uint64_t time_us{0};
	bool step_open{false};

	/** The next message from px4 */
	Result receive()
	{
		for (;;) {
			while (input_read < input_size) {
				mavlink_status_t status;

				if (mavlink_frame_char_buffer(&incomplete, &parser, input[input_read++], &message, &status) == MAVLINK_FRAMING_OK) {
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
				return {Error::Ended, "px4 has ended, see " + folder + "/px4.log"};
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

	if (vehicle->folder.empty()) {
		return {Error::Argument, "cannot create the folder " + config.folder};
	}

	if (!Stream::create_pair(vehicle->link, for_px4)) {
		return {Error::System, "cannot create a connection"};
	}

	std::vector<std::string> environment{config.environment};
	environment.push_back("PX4_SIM_MODEL=" + config.model);
	environment.push_back("PX4_SIM_FD=0");                          // the connection is px4's standard input
	environment.push_back("PX4_RUNTIME_DIR=" + vehicle->folder);    // and not /tmp, which all instances of this computer share

	if (!config.network) {
		environment.push_back("PX4_ROS2_MIDDLEWARE=none");
	}

	const Result started = vehicle->process.start(config.px4, {"-d", "-i", std::to_string(config.instance), "-w", vehicle->folder, config.etc},
			       environment, for_px4, vehicle->folder + "/px4.log");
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

	uint8_t buffer[2 * MAVLINK_MAX_PACKET_LEN];
	mavlink_message_t message;
	size_t size = 0;

	// First what belongs to this step, last the message that moves time
	if (sensors.gnss) {
		const mavlink_hil_gps_t gnss = to_mavlink(*sensors.gnss, sensors.time_us);
		mavlink_msg_hil_gps_encode(1, 200, &message, &gnss);
		size += mavlink_msg_to_send_buffer(buffer + size, &message);
	}

	const mavlink_hil_sensor_t values = to_mavlink(sensors);
	mavlink_msg_hil_sensor_encode(1, 200, &message, &values);
	size += mavlink_msg_to_send_buffer(buffer + size, &message);

	if (!vehicle.link.send(buffer, size)) {
		return {Error::Ended, "px4 has ended, see " + vehicle.folder + "/px4.log"};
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
	return {};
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
		if (_implementation->process.is_ours()) {
			_implementation->link.end(); // px4 ends when its simulator goes. If it cannot, it is ended after a second
		}

		_implementation->process.end(1000);
		_implementation.reset();
	}
}

} // namespace px4_sitl
