#include <px4_sitl/autopilot.hpp>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <limits>
#include <map>

#include "connection.hpp"
#include "launcher.hpp"
#include "sensor_messages.hpp"
#include "step_protocol.h"
#include "topic_messages.hpp"

namespace px4::sitl
{

using namespace std::chrono_literals;
using Clock = std::chrono::steady_clock;

namespace
{

constexpr double UNSET = std::numeric_limits<double>::quiet_NaN();

// MAV_CMD, MAV_MODE_FLAG_CUSTOM_MODE_ENABLED and PX4's main and sub modes (src/modules/commander/px4_custom_mode.h)
enum : std::uint16_t {
	RETURN_TO_LAUNCH = 20, LAND = 21, TAKEOFF = 22, SET_MODE = 176, REPOSITION = 192, ARM_DISARM = 400, INJECT_FAILURE = 420
};

struct ModeNumbers { Mode mode; int main; int sub; };
constexpr ModeNumbers MODES[] = {
	{Mode::manual, 1, 0}, {Mode::altitude, 2, 0}, {Mode::position, 3, 0}, {Mode::mission, 4, 4}, {Mode::hold, 4, 3},
	{Mode::return_to_launch, 4, 5}, {Mode::acro, 5, 0}, {Mode::offboard, 6, 0}, {Mode::stabilized, 7, 0},
	{Mode::takeoff, 4, 2}, {Mode::land, 4, 6}
};

Command make(std::uint16_t id, std::array<double, 7> params = {UNSET, UNSET, UNSET, UNSET, UNSET, UNSET, UNSET})
{
	return {id, params};
}

} // namespace

Command arm() { return make(ARM_DISARM, {1., 0., UNSET, UNSET, UNSET, UNSET, UNSET}); }
Command disarm() { return make(ARM_DISARM, {0., 0., UNSET, UNSET, UNSET, UNSET, UNSET}); }
Command takeoff() { return make(TAKEOFF); }
Command land() { return make(LAND); }
Command return_to_launch() { return make(RETURN_TO_LAUNCH); }

Command go_to(const GeoPoint &point)
{
	return make(REPOSITION, {-1., 1., 0., UNSET, point.latitude, point.longitude, point.altitude});
}

Command set_mode(Mode mode)
{
	for (const ModeNumbers &numbers : MODES) {
		if (numbers.mode == mode) {
			return make(SET_MODE, {1., static_cast<double>(numbers.main), static_cast<double>(numbers.sub), UNSET, UNSET, UNSET, UNSET});
		}
	}

	return make(0);
}

Command fail_motor(int motor) { return make(INJECT_FAILURE, {101., 1., static_cast<double>(motor), UNSET, UNSET, UNSET, UNSET}); }
Command restore_motor(int motor) { return make(INJECT_FAILURE, {101., 0., static_cast<double>(motor), UNSET, UNSET, UNSET, UNSET}); }

// ------------------------------------------------------------------ one start

class Autopilot::Implementation
{
public:
	~Implementation() { (void)stop(); }

	Status start(const Config &config);
	Status stop();
	Status begin_step(Time time, const Sensors *sensors);
	Status finish_step();
	void send(const Command &command) { write_command(command, _topics); }
	Status shell(const std::string &line, ShellResult &result);
	void publish(const Topic &topic, const void *data, int instance) { write_topic(topic, instance, data, _topics); }
	void subscribe(const Topic &topic, int instance);
	unsigned copy(const Topic &topic, void *data, int instance) const;

	const Actuators &actuators() const { return _actuators; }
	const State &state() const { return _state; }
	const std::vector<Answer> &answers() const { return _answers; }

private:
	Status launch();
	Status wait_for_boot();
	bool send_frame(step_protocol::Kind kind, Time time, const std::vector<std::uint8_t> &topics, const std::vector<std::uint8_t> &messages);
	Status receive_frame(step_protocol::Kind kind, step_protocol::Frame &frame, std::chrono::milliseconds timeout);
	Status ended();
	void read_log();
	std::string last_lines() const;

	Config _config;
	bool _temporary_folder{false};
	std::unique_ptr<Launcher> _px4{launch_nothing()};
	Connection _connection;
	std::ifstream _log;
	std::string _log_line;

	struct Update {
		unsigned count{0};
		std::vector<std::uint8_t> data;
	};

	bool _running{false};
	bool _in_step{false};
	Time _time{0};
	std::vector<std::uint8_t> _topics;
	std::vector<std::uint8_t> _messages;
	std::vector<std::uint8_t> _bytes;
	Actuators _actuators;
	State _state;
	std::vector<Answer> _answers;
	std::map<std::pair<std::uint16_t, int>, Update> _updates; ///< of the topics that the program has asked for
};

Status Autopilot::Implementation::start(const Config &config)
{
	(void)stop();
	_config = config;
	_actuators = {};
	_state = {};
	_time = Time{0};
	_in_step = false;
	_answers.clear();
	_updates.clear();
	_topics.clear();

	for (const Topic &topic : state_topics()) {
		write_topic(topic, 0, nullptr, _topics);
	}

	std::error_code error;

	if (_config.etc.empty()) {
		_config.etc = std::filesystem::absolute(_config.px4, error).parent_path().parent_path() / "etc";
	}

	_temporary_folder = _config.work_folder.empty();

	if (_temporary_folder) {
		static std::atomic<unsigned> counter{0};
		_config.work_folder = std::filesystem::temp_directory_path(error)
				      / ("px4_sitl_" + std::to_string(Clock::now().time_since_epoch().count()) + '_' + std::to_string(counter++));
	}

	std::filesystem::create_directories(_config.work_folder, error);

	if (error) {
		return {Error::invalid_argument, _config.work_folder.string() + ": " + error.message()};
	}

	Status status = launch();

	if (status) {
		status = wait_for_boot();
	}

	if (!status) {
		_px4->kill();
		_connection.close();
		return status;
	}

	_running = true;
	return status;
}

Status Autopilot::Implementation::launch()
{
#if !defined(_WIN32)

	if (_config.run == Run::attach && _config.descriptor >= 0) {
		_connection = Connection{Socket{_config.descriptor}};
		return {};
	}

#endif

	Listener listener;
	Socket ours, theirs;
	ProcessConfig process;
	process.program = std::filesystem::absolute(_config.px4);
	process.output = _config.work_folder / "px4.log";
	process.environment = {{"PX4_SIM_MODEL", _config.airframe}};

#if !defined(_WIN32)

	if (_config.run != Run::attach && std::getenv("PX4_SITL_TCP") == nullptr) { // the variable is for the comparison only
		if (!make_pair(ours, theirs)) {
			return {Error::start_failed, "cannot make a pair of sockets"};
		}

		process.descriptor = theirs.handle();
		process.environment.emplace_back("PX4_SIM_STEP_FD", "3");
	}

#endif

	if (!ours.is_open()) {
		if (!listener.open(static_cast<std::uint16_t>(_config.port))) {
			return {Error::start_failed, "cannot listen on a port of this computer"};
		}

		process.environment.emplace_back("PX4_SIM_STEP_PORT", std::to_string(listener.port()));
	}

	// PX4 runs its startup script itself, and its threads one at a time. The variables are for comparisons
	process.environment.emplace_back("PX4_SIM_SHELL", "1");

	if (std::getenv("PX4_SITL_ALL_AT_ONCE") == nullptr) {
		const char *order = std::getenv("PX4_SITL_THREAD_ORDER"); // an experiment: 1 is the usual one
		process.environment.emplace_back("PX4_SIM_TURNS", order ? order : "1");
	}

	// One IMU, so one estimator. Then the start of ekf2 does not look for more of them during the flight
	process.environment.emplace_back("PX4_PARAM_SENS_IMU_MODE", "1");
	process.environment.emplace_back("PX4_PARAM_EKF2_MULTI_IMU", "1");

	for (const auto &[name, value] : _config.parameters) {
		process.environment.emplace_back("PX4_PARAM_" + name, std::visit([](auto number) { return std::to_string(number); }, value));
	}

	if (!_config.network) {
		process.environment.emplace_back("PX4_SIM_NETWORK", "0");
		process.environment.emplace_back("PX4_ROS2_MIDDLEWARE", "none");
	}

	process.arguments = {"-d", "-i", std::to_string(_config.instance), "-w", _config.work_folder.generic_string(), _config.etc.generic_string()};

	std::string error;

	_px4 = _config.run == Run::process ? launch_process() : _config.run == Run::library ? launch_library() : launch_nothing();

	if (_config.run == Run::library) {
		process.descriptor = theirs.release(); // PX4 keeps it
	}

	if (!_px4->start(process, error)) {
		return {Error::start_failed, error};
	}

	_log = std::ifstream{process.output};

	if (ours.is_open()) {
		_connection = Connection{std::move(ours)};
		return {};
	}

	const auto end = Clock::now() + _config.timeout;

	while (Clock::now() < end) {
		Socket socket = listener.accept(20ms);

		if (socket.is_open()) {
			_connection = Connection{std::move(socket)};
			return {};
		}

		if (const auto how = _px4->wait(0ms)) {
			return {Error::start_failed, "px4 has ended with " + *how + "\n" + last_lines()};
		}
	}

	return {Error::start_failed, "px4 has not connected\n" + last_lines()};
}

Status Autopilot::Implementation::wait_for_boot()
{
	step_protocol::Frame frame{};
	const Status status = receive_frame(step_protocol::READY, frame, _config.timeout);
	read_log();

	if (!status || frame.kind != step_protocol::READY) {
		return {Error::start_failed, (status ? "the startup script has failed" : status.text()) + "\n" + last_lines()};
	}

	return {};
}

bool Autopilot::Implementation::send_frame(step_protocol::Kind kind, Time time, const std::vector<std::uint8_t> &topics,
		const std::vector<std::uint8_t> &messages)
{
	const step_protocol::Frame frame{step_protocol::MAGIC, kind, static_cast<std::uint64_t>(time.count()),
					 static_cast<std::uint32_t>(topics.size()), static_cast<std::uint32_t>(messages.size())};
	const auto *header = reinterpret_cast<const std::uint8_t *>(&frame);
	_bytes.assign(header, header + sizeof(frame));
	_bytes.insert(_bytes.end(), topics.begin(), topics.end());
	_bytes.insert(_bytes.end(), messages.begin(), messages.end());
	return _connection.send(_bytes.data(), _bytes.size());
}

/** The next frame of that kind, or the end of the boot. The body is in _bytes */
Status Autopilot::Implementation::receive_frame(step_protocol::Kind kind, step_protocol::Frame &frame, std::chrono::milliseconds timeout)
{
	const auto deadline = Clock::now() + timeout;

	while (true) {
		Connection::Result result = _connection.receive(&frame, sizeof(frame), deadline);

		if (result == Connection::Result::ok) {
			_bytes.resize(frame.topics_size + frame.messages_size);
			result = _connection.receive(_bytes.data(), _bytes.size(), deadline);
		}

		if (result == Connection::Result::timeout) {
			return {Error::timeout, "no answer after " + std::to_string(timeout.count()) + " ms"};
		}

		if (result == Connection::Result::closed) {
			return ended();
		}

		if (frame.kind == kind || frame.kind == step_protocol::FAILED) {
			return {};
		} // else the late answer to a shell line that nobody waits for any more
	}
}

Status Autopilot::Implementation::ended()
{
	const auto how = _px4->wait(2s);
	read_log();
	_px4->kill();
	_connection.close();
	_running = false;
	return {Error::ended, "px4 has ended with " + how.value_or("a closed connection") + "\n" + last_lines()};
}

Status Autopilot::Implementation::begin_step(Time time, const Sensors *sensors)
{
	if (!_running) {
		return {Error::not_running, "start() comes first"};
	}

	if (_in_step) {
		return {Error::invalid_argument, "the last step is not finished"};
	}

	if (time <= _time) {
		return {Error::invalid_argument, "time has to move forward: " + std::to_string(time.count()) + " us after " + std::to_string(_time.count()) + " us"};
	}

	if (time - _time > 1s) {
		return {Error::invalid_argument, "a step of " + std::to_string(std::chrono::duration_cast<std::chrono::seconds>(time - _time).count())
			+ " s. Simulated time begins at 0"};
	}

	_messages.clear();

	if (sensors) {
		if (const auto problem = check(*sensors)) {
			return {Error::invalid_argument, *problem};
		}

		write_messages(time, *sensors, _messages);

		if (sensors->sticks) {
			write_sticks(*sensors->sticks, _topics);
		}
	}

	const bool sent = send_frame(step_protocol::STEP, time, _topics, _messages);
	_topics.clear();

	if (!sent) {
		return ended();
	}

	_time = time;
	_in_step = true;
	return {};
}

Status Autopilot::Implementation::finish_step()
{
	if (!_in_step) {
		return {_running ? Error::invalid_argument : Error::not_running, "begin_step() comes first"};
	}

	step_protocol::Frame frame{};
	const Status status = receive_frame(step_protocol::STEP, frame, _config.timeout);

	if (_config.log) {
		read_log();
	}

	if (!status) {
		_in_step = status.error() == Error::timeout;
		return status;
	}

	_in_step = false;
	_state.time = _time;
	_answers.clear();

	for (TopicReader reader{_bytes.data(), frame.topics_size}; reader.next();) {
		update_state(reader, _state, _answers);
		const auto wanted = _updates.find({reader.topic().id, reader.instance()});

		if (wanted != _updates.end()) {
			wanted->second.data.assign(reader.data(), reader.data() + reader.topic().size);
			wanted->second.count++;
		}
	}

	if (const auto actuators = read_actuators(_bytes.data() + frame.topics_size, frame.messages_size)) {
		_actuators = *actuators;
	}

	_actuators.time = _time;
	return status;
}

void Autopilot::Implementation::subscribe(const Topic &topic, int instance)
{
	write_topic(topic, instance, nullptr, _topics);
	_updates[ {topic.id, instance}];
}

unsigned Autopilot::Implementation::copy(const Topic &topic, void *data, int instance) const
{
	const auto update = _updates.find({topic.id, instance});

	if (update == _updates.end() || update->second.count == 0) {
		return 0;
	}

	std::copy(update->second.data.begin(), update->second.data.end(), static_cast<std::uint8_t *>(data));
	return update->second.count;
}

Status Autopilot::Implementation::shell(const std::string &line, ShellResult &result)
{
	if (!_running) {
		return {Error::not_running, "start() comes first"};
	}

	if (_in_step) {
		return {Error::invalid_argument, "the last step is not finished"};
	}

	if (!send_frame(step_protocol::SHELL, _time, {}, {line.begin(), line.end()})) {
		return ended();
	}

	step_protocol::Frame frame{};
	const Status status = receive_frame(step_protocol::SHELL, frame, _config.timeout);

	if (status.error() == Error::timeout) {
		return {Error::timeout, "\"" + line + "\" has not ended. Does it wait for simulated time?"};
	}

	result.code = static_cast<std::int8_t>(frame.time);
	result.output.assign(_bytes.begin(), _bytes.end());
	return status;
}

Status Autopilot::Implementation::stop()
{
	Status status;

	if (_running) {
		(void)send_frame(step_protocol::END, _time, {}, {});

		if (!_px4->wait(std::min<std::chrono::milliseconds>(_config.timeout, 5s))) {
			status = {Error::timeout, "px4 has not ended by itself"};
		}

		read_log();
	}

	_running = false;
	_px4->kill();
	_connection.close();
	_log.close();

	if (_temporary_folder) {
		// The link to PX4's etc folder goes first. On Windows it is a junction, and GCC's remove_all() would empty the folder behind it
		const std::filesystem::path link = _config.work_folder / "etc";
		std::error_code error;
		std::filesystem::remove(link, error);

		if (!std::filesystem::exists(std::filesystem::symlink_status(link, error))) {
			std::filesystem::remove_all(_config.work_folder, error);
		}

		_temporary_folder = false;
	}

	return status;
}

void Autopilot::Implementation::read_log()
{
	if (!_config.log) {
		return;
	}

	for (std::string part; std::getline(_log, part);) {
		_log_line += part;

		if (_log.eof()) {
			break; // the rest of the line comes later
		}

		_config.log(_log_line);
		_log_line.clear();
	}

	_log.clear();
}

std::string Autopilot::Implementation::last_lines() const
{
	std::ifstream file{_config.work_folder / "px4.log"};
	std::vector<std::string> lines;

	for (std::string line; std::getline(file, line);) {
		lines.push_back(line);
	}

	std::string text;

	for (std::size_t i = lines.size() > 5 ? lines.size() - 5 : 0; i < lines.size(); i++) {
		text += lines[i] + '\n';
	}

	return text;
}

// ------------------------------------------------------------- the public class

Autopilot::Autopilot() : _implementation(new Implementation) {}
Autopilot::~Autopilot() = default;
Autopilot::Autopilot(Autopilot &&) noexcept = default;
Autopilot &Autopilot::operator=(Autopilot &&) noexcept = default;

Status Autopilot::start(const Config &config) { return _implementation->start(config); }
Status Autopilot::stop() { return _implementation->stop(); }
Status Autopilot::begin_step(Time time, const Sensors &sensors) { return _implementation->begin_step(time, &sensors); }
Status Autopilot::finish_step() { return _implementation->finish_step(); }
void Autopilot::send(const Command &command) { _implementation->send(command); }
const Actuators &Autopilot::actuators() const { return _implementation->actuators(); }
const State &Autopilot::state() const { return _implementation->state(); }
const std::vector<Answer> &Autopilot::answers() const { return _implementation->answers(); }
Status Autopilot::shell(const std::string &line, ShellResult &result) { return _implementation->shell(line, result); }
void Autopilot::publish(const Topic &topic, const void *data, int instance) { _implementation->publish(topic, data, instance); }
void Autopilot::subscribe(const Topic &topic, int instance) { _implementation->subscribe(topic, instance); }
unsigned Autopilot::copy(const Topic &topic, void *data, int instance) const { return _implementation->copy(topic, data, instance); }

Status Autopilot::step(Time time, const Sensors &sensors)
{
	const Status status = _implementation->begin_step(time, &sensors);
	return status ? _implementation->finish_step() : status;
}

Status Autopilot::step(Time time)
{
	const Status status = _implementation->begin_step(time, nullptr);
	return status ? _implementation->finish_step() : status;
}

Status Autopilot::set_parameter(const std::string &name, ParameterValue value)
{
	ShellResult result;
	const std::string text = std::visit([](auto number) { return std::to_string(number); }, value);
	const Status status = shell("param set " + name + " " + text, result);

	if (status && result.code != 0) {
		return {Error::invalid_argument, result.output};
	}

	return status;
}

std::optional<ParameterValue> Autopilot::parameter(const std::string &name)
{
	ShellResult result;

	if (!shell("param show -q " + name, result) || result.code != 0 || result.output.empty()) {
		return std::nullopt;
	}

	if (result.output.find('.') != std::string::npos) {
		return ParameterValue{std::strtof(result.output.c_str(), nullptr)};
	}

	return ParameterValue{static_cast<std::int32_t>(std::strtol(result.output.c_str(), nullptr, 10))};
}

} // namespace px4::sitl
