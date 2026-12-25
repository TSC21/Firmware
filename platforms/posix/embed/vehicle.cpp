/****************************************************************************
 *
 *   Copyright (c) 2026 PX4 Development Team. All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 *
 * 1. Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 * 2. Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in
 *    the documentation and/or other materials provided with the
 *    distribution.
 * 3. Neither the name PX4 nor the names of its contributors may be
 *    used to endorse or promote products derived from this software
 *    without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS
 * "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT
 * LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS
 * FOR A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE
 * COPYRIGHT OWNER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT,
 * INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING,
 * BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS
 * OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED
 * AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT
 * LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN
 * ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE
 * POSSIBILITY OF SUCH DAMAGE.
 *
 ****************************************************************************/

/**
 * @file vehicle.cpp
 *
 * PX4 without the main program: boot, run in step with the host, shut down.
 */

#include "vehicle.h"
#include "border.h"
#include "host_session.h"
#include "alias_script.h" // generated

#include <atomic>
#include <chrono>
#include <condition_variable>
#include <memory>
#include <mutex>
#include <new>

#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

#include <drivers/drv_hrt.h>
#include <hrt_work.h>
#include <lib/parameters/param.h>
#include <lockstep_host.h>
#include <mavlink.h>
#include <px4_platform_common/defines.h>
#include <px4_platform_common/px4_work_queue/WorkQueueManager.hpp>
#include <px4_platform_common/tasks.h>
#include <px4_platform_common/time.h>
#include <px4_platform_common/workqueue.h>
#include <uORB/Subscription.hpp>
#include <uORB/topics/actuator_outputs.h>
#include <uORB/topics/vehicle_angular_velocity.h>
#include <uORB/topics/vehicle_attitude.h>
#include <uORB/topics/vehicle_global_position.h>
#include <uORB/topics/vehicle_local_position.h>
#include <uORB/topics/vehicle_status.h>
#include <uORB/uORBManager.hpp>

#include "../src/px4/common/px4_daemon/pxh.h"
#include "../src/px4/common/px4_daemon/server.h"
#include "../src/px4/common/startup_shell/shell.h"

namespace px4
{
void init_once();
}

using namespace std::chrono_literals;
using namespace time_literals;

namespace
{

class Vehicle final : public LockstepHost
{
public:
	int start(const px4_embed_config_t &config, char *error, size_t error_size);
	int step(const uint8_t *input, size_t input_size, uint8_t *output, size_t *output_size);
	int command(const char *line, uint32_t timeout_ms, int *result);
	int stop();

	int begin(const uint8_t *request, size_t size);
	int end(uint32_t timeout_ms, const uint8_t **reply, size_t *size);

	bool next_step() override;
	void time_moved() override;
	bool next_step(const uint8_t *&input, size_t &input_size) override;
	void send(const uint8_t *message, size_t size) override;

	void set_ended();
	void set_simulator_ended();

private:
	enum class State { Off, Booting, Failed, Running, Ended };
	enum class Simulator { None, BuiltIn, Host };

	using Lock = std::unique_lock<std::mutex>;

	void main();
	void run_startup_script();
	void run_shell();
	static bool run_script_command(const px4_shell::Words &words, int output, int &status);

	struct Command;
	static void *run_command(void *argument);

	bool read_input(const uint8_t *input, size_t input_size);
	bool request_step(Lock &lock, const uint8_t *input, size_t input_size);
	void send_state(uint64_t now);

	void shut_down();
	void run_clock();

	std::chrono::milliseconds _timeout{};
	std::string _etc_dir{};
	std::string _work_dir{};
	std::vector<std::string> _environment{};
	int _instance{0};
	bool _network{false};

	std::mutex _mutex{};
	std::condition_variable _changed{}; ///< for everything below
	State _state{State::Off};
	int _script_output{-1};
	bool _script_complete{false}; ///< with the commands that it has left in the background

	Simulator _simulator{Simulator::None};
	bool _simulator_waits{false}; ///< it has finished its step
	bool _step_requested{false};
	std::vector<uint8_t> _input{}; ///< a copy, because the simulator can still read it when the call of the host has ended
	mavlink_hil_sensor_t _sensor{}; ///< the last values from the host
	uint8_t _output[1024] {};
	size_t _output_size{0};

	HostSession _session{};
	bool _is_exchange{false}; ///< the current step came with begin()
	std::vector<uint8_t> _reply{};

	std::atomic<bool> _stop{false};
	bool _end_simulator{false};
	bool _stop_clock{false};
	const char *_stopping{nullptr}; ///< the stop command that runs
	hrt_abstime _stopping_since{0}; ///< in simulated time
	const char *_late{nullptr}; ///< the last one that took long
	pthread_t _clock_thread{};
};

// Never destroyed: a program can end while the threads of a vehicle still run, and the destructor would wait for them
alignas(Vehicle) unsigned char vehicle_storage[sizeof(Vehicle)];
Vehicle &vehicle = *new (vehicle_storage) Vehicle{};

template<void (Vehicle::*function)()>
void *run(void *)
{
	(vehicle.*function)();
	return nullptr;
}

void name_this_thread(const char *name)
{
	px4_prctl(PR_SET_NAME, name, px4_getpid());
}

void write_file(const char *path, const char *text)
{
	FILE *file = fopen(path, "w");

	if (file != nullptr) {
		fputs(text, file);
		fclose(file);
	}
}

/*
 * Boot
 */

int Vehicle::start(const px4_embed_config_t &config, char *error, size_t error_size)
{
	border::Settings settings{};
	settings.work_dir = config.work_dir;
	settings.log = config.log;
	settings.log_user = config.log_user;
	settings.ended = [] { vehicle.set_ended(); };

	for (const char *const *variable = config.environment; variable && *variable; variable++) {
		settings.environment.push_back(*variable);
	}

	_environment = settings.environment;
	_etc_dir = config.etc_dir;
	_work_dir = config.work_dir;
	_instance = static_cast<int>(config.instance);
	_network = config.network != 0;
	_timeout = std::chrono::milliseconds(config.timeout_ms);

	const int ret = border::open(settings);

	if (ret != 0) {
		snprintf(error, error_size, "cannot use %s: %s", config.work_dir, strerror(ret));
		return PX4_EMBED_ERROR_SYSTEM;
	}

	LockstepHost::instance = this;

	Lock lock{_mutex};
	_state = State::Booting;
	pthread_t thread;

	if (pthread_create(&thread, nullptr, run<&Vehicle::main>, nullptr) != 0) {
		_state = State::Off;
		snprintf(error, error_size, "cannot create a thread");
		return PX4_EMBED_ERROR_SYSTEM;
	}

	if (!_changed.wait_for(lock, _timeout, [this] { return _state != State::Booting; })) {
		snprintf(error, error_size, "the startup script has not ended after %u ms", static_cast<unsigned>(config.timeout_ms));
		return PX4_EMBED_ERROR_TIMEOUT;
	}

	if (_state != State::Running) {
		snprintf(error, error_size, "the startup script has failed, the log says why");
		return PX4_EMBED_ERROR_STARTUP;
	}

	// The script starts ekf2 in the background. That ends in milliseconds or waits for sensor data, so for the first steps.
	_changed.wait_for(lock, 1s, [this] { return _script_complete; });
	return PX4_EMBED_OK;
}

void Vehicle::main()
{
	name_this_thread("px4");

	for (const char *folder : {PX4_STORAGEDIR, PX4_STORAGEDIR "/log", PX4_STORAGEDIR "/eeprom"}) {
		mkdir(folder, 0777);
	}

	unlink("etc");

	if (symlink(_etc_dir.c_str(), "etc") != 0) {
		perror("etc");
	}

	px4::init_once();

	// Not started: no socket and no thread. It owns the key for the output of a command.
	px4_daemon::Server commands{_instance};

	run_startup_script();
	{
		Lock lock{_mutex};
		_changed.wait(lock, [this] { return _stop.load(); });
	}
	shut_down();
}

/** The script that also starts px4. Its output goes to the log. */
void Vehicle::run_startup_script()
{
	int output[2];
	pthread_t thread;

	if (pipe(output) == 0) {
		_script_output = output[1];

		if (pthread_create(&thread, nullptr, run<&Vehicle::run_shell>, nullptr) != 0) {
			::close(output[1]);
		}

		FILE *lines = fdopen(output[0], "r");
		char line[512];

		while (fgets(line, sizeof(line), lines) != nullptr) {
			line[strcspn(line, "\n")] = '\0';
			border::log(line);
		}

		fclose(lines);
	}

	const Lock lock{_mutex};
	_script_complete = true;

	if (_state == State::Booting) {
		_state = State::Failed; // it could not start, or it has ended PX4
	}

	_changed.notify_all();
}

void Vehicle::run_shell()
{
	name_this_thread("startup");

	// rcS finds some of its scripts through PATH and takes the first of a name
	mkdir("startup", 0777);
	write_file("startup/px4-alias.sh", alias_script);
	unlink("startup/px4-rc.mavlink");
	px4_shell::Words environment = _environment;
	environment.push_back("PATH=" + _work_dir + "/startup");
	environment.push_back("PWD=" + _work_dir);

	if (!_network) {
		write_file("startup/px4-rc.mavlink", ""); // in place of the script that opens the MAVLink ports
		environment.push_back("PX4_ROS2_MIDDLEWARE=none");
	}

	const int input = ::open("/dev/null", O_RDONLY);
	{
		px4_shell::Shell shell{{run_script_command, [this] { return _stop.load(); }}};
		const px4_shell::Streams streams{input, _script_output, _script_output};
		const int status = shell.run_script("etc/init.d-posix/rcS", {std::to_string(_instance)}, environment, streams);
		Lock lock{_mutex};

		if (_state == State::Booting) {
			_state = (status == 0) ? State::Running : State::Failed;
			_changed.notify_all();
		}

		lock.unlock();
		// The end of the shell waits for the commands in the background
	}
	::close(input);
	::close(_script_output);
}

/** px4-<command> --instance N ..., which runs here and not in a client of px4 */
bool Vehicle::run_script_command(const px4_shell::Words &words, int output, int &status)
{
	static const apps_map_type apps = [] { apps_map_type map; init_app_map(map); return map; }();
	static const std::string prefix{PX4_SHELL_COMMAND_PREFIX};

	if (words[0].compare(0, prefix.size(), prefix) != 0 || apps.count(words[0].substr(prefix.size())) == 0) {
		return false;
	}

	std::string line = words[0].substr(prefix.size());

	for (size_t i = (words.size() > 2 && words[1] == "--instance") ? 3 : 1; i < words.size(); i++) {
		line += ' ' + words[i];
	}

	// A command prints to the stream of its thread, as for a client of px4
	FILE *stream = fdopen(fcntl(output, F_DUPFD_CLOEXEC, 0), "w");

	if (stream == nullptr) {
		return false;
	}

	setvbuf(stream, nullptr, _IOLBF, BUFSIZ);
	auto *data = new px4_daemon::Server::CmdThreadSpecificData{stream, false}; // the key deletes it if the thread ends here
	pthread_setspecific(px4_daemon::Server::get_pthread_key(), data);
	status = px4_daemon::Pxh::process_line(line, true) & 0xff;
	pthread_setspecific(px4_daemon::Server::get_pthread_key(), nullptr);
	delete data;
	fclose(stream);
	return true;
}

/*
 * Steps
 */

int Vehicle::step(const uint8_t *input, size_t input_size, uint8_t *output, size_t *output_size)
{
	Lock lock{_mutex};

	if (_state != State::Running) {
		return PX4_EMBED_ERROR_ENDED;
	}

	// The simulator module waits for the first step when the startup script ends. A script can come without one.
	if (_simulator == Simulator::None || !read_input(input, input_size)) {
		return PX4_EMBED_ERROR_ARGUMENT;
	}

	if (!request_step(lock, input, input_size)) {
		return PX4_EMBED_ERROR_TIMEOUT;
	}

	if (_state != State::Running) {
		return PX4_EMBED_ERROR_ENDED;
	}

	if (output_size != nullptr) {
		if (output == nullptr || *output_size < _output_size) {
			return PX4_EMBED_ERROR_BUFFER;
		}

		memcpy(output, _output, _output_size);
		*output_size = _output_size;
	}

	return PX4_EMBED_OK;
}

/** @return true if the input is one step: nothing for SIH, a HIL_SENSOR that is later than the last one otherwise */
bool Vehicle::read_input(const uint8_t *input, size_t input_size)
{
	if (_simulator == Simulator::BuiltIn) {
		return input_size == 0;
	}

	mavlink_message_t message;
	mavlink_status_t status{};
	bool is_step = false;

	for (size_t i = 0; i < input_size; i++) {
		if (mavlink_parse_char(MAVLINK_COMM_1, input[i], &message, &status) && message.msgid == MAVLINK_MSG_ID_HIL_SENSOR
		    && mavlink_msg_hil_sensor_get_id(&message) == 0) {

			const uint64_t time = mavlink_msg_hil_sensor_get_time_usec(&message);
			const uint32_t fields = mavlink_msg_hil_sensor_get_fields_updated(&message);

			if (is_step || time <= _sensor.time_usec) {
				return false;
			}

			// Needed again in run_clock(), with all sensors
			if ((fields & _sensor.fields_updated) == _sensor.fields_updated) {
				mavlink_msg_hil_sensor_decode(&message, &_sensor);
			}

			_sensor.time_usec = time;
			is_step = true;
		}
	}

	return is_step;
}

/** @return false if the step has not ended in time */
bool Vehicle::request_step(Lock &lock, const uint8_t *input, size_t input_size)
{
	const auto is_free = [this] { return _simulator_waits && !_step_requested; };
	const auto is_complete = [this, is_free] { return is_free() || _state == State::Ended || _end_simulator; };

	// The step before this one may have run into the timeout
	if (!_changed.wait_for(lock, _timeout, is_complete)) {
		return false;
	}

	// At the end of PX4 the simulator can still be busy with the last step
	if (is_free()) {
		_input.assign(input, input + input_size);
		_output_size = 0;
		_step_requested = true;
		_changed.notify_all();
	}

	return _changed.wait_for(lock, _timeout, is_complete);
}

/** Tells when the thread of the simulator ends, whatever the reason is */
struct SimulatorThread {
	SimulatorThread()
	{
		int previous;
		pthread_setcancelstate(PTHREAD_CANCEL_DISABLE, &previous); // for simulator_mavlink stop: it waits for the program here
	}

	~SimulatorThread() { vehicle.set_simulator_ended(); }
};

bool Vehicle::next_step(const uint8_t *&input, size_t &input_size)
{
	static thread_local const SimulatorThread this_thread{};
	static bool time_runs = false;

	if (!time_runs && hrt_absolute_time() > 0) {
		time_runs = true;
		border::wake_sleepers();
	}

	Lock lock{_mutex};

	if (_simulator == Simulator::None) {
		_simulator = Simulator::Host;
	}

	if (_is_exchange) {
		_reply = _session.end();
		_is_exchange = false;
	}

	_simulator_waits = true;
	_changed.notify_all();
	_changed.wait(lock, [this] { return _step_requested || _end_simulator; });
	_simulator_waits = false;

	if (_end_simulator) {
		return false;
	}

	_step_requested = false;
	input = _is_exchange ? _session.simulator_messages().data() : _input.data();
	input_size = _is_exchange ? _session.simulator_messages().size() : _input.size();
	return true;
}

void Vehicle::time_moved()
{
	if (_is_exchange) {
		_session.publish();
	}
}

int Vehicle::begin(const uint8_t *request, size_t size)
{
	Lock lock{_mutex};

	if (_state != State::Running || _simulator == Simulator::None) {
		return PX4_EMBED_ERROR_ENDED;
	}

	if (!_simulator_waits || _step_requested || !_session.begin(request, size)) {
		return PX4_EMBED_ERROR_ARGUMENT;
	}

	if (!_session.is_step()) { // PX4 stands still, this thread can do it
		_reply = _session.end();
		return PX4_EMBED_OK;
	}

	const std::vector<uint8_t> &messages = _session.simulator_messages();

	if (!read_input(messages.data(), messages.size())) {
		return PX4_EMBED_ERROR_ARGUMENT;
	}

	_is_exchange = true;
	_step_requested = true;
	_changed.notify_all();
	return PX4_EMBED_OK;
}

int Vehicle::end(uint32_t timeout_ms, const uint8_t **reply, size_t *size)
{
	Lock lock{_mutex};

	if (!_changed.wait_for(lock, std::chrono::milliseconds(timeout_ms), [this] { return (_simulator_waits && !_step_requested) || _state != State::Running; })) {
		return PX4_EMBED_ERROR_TIMEOUT;
	}

	if (_state != State::Running) {
		return PX4_EMBED_ERROR_ENDED;
	}

	*reply = _reply.data();
	*size = _reply.size();
	return PX4_EMBED_OK;
}

void Vehicle::send(const uint8_t *message, size_t size)
{
	const Lock lock{_mutex};

	if (_output_size + size <= sizeof(_output)) {
		memcpy(_output + _output_size, message, size);
		_output_size += size;
	}
}

bool Vehicle::next_step()
{
	{
		const Lock lock{_mutex};
		_simulator = Simulator::BuiltIn;
	}

	const uint64_t now = hrt_absolute_time();

	if (now > 0) {
		send_state(now);
	}

	const uint8_t *input;
	size_t input_size;
	return next_step(input, input_size);
}

/** SIH does not speak MAVLink: send what its viewers get, the actuators and the state of the vehicle */
void Vehicle::send_state(uint64_t now)
{
	static uORB::Subscription outputs_sub{ORB_ID(actuator_outputs_sim)};
	static uORB::Subscription status_sub{ORB_ID(vehicle_status)};
	static uORB::Subscription attitude_sub{ORB_ID(vehicle_attitude_groundtruth)};
	static uORB::Subscription angular_velocity_sub{ORB_ID(vehicle_angular_velocity_groundtruth)};
	static uORB::Subscription global_position_sub{ORB_ID(vehicle_global_position_groundtruth)};
	static uORB::Subscription local_position_sub{ORB_ID(vehicle_local_position_groundtruth)};

	actuator_outputs_s outputs{};
	vehicle_status_s status{};
	vehicle_attitude_s attitude{};
	vehicle_angular_velocity_s angular_velocity{};
	vehicle_global_position_s global_position{};
	vehicle_local_position_s local_position{};
	outputs_sub.copy(&outputs);
	status_sub.copy(&status);
	attitude_sub.copy(&attitude);
	angular_velocity_sub.copy(&angular_velocity);
	global_position_sub.copy(&global_position);
	local_position_sub.copy(&local_position);

	const bool armed = status.arming_state == vehicle_status_s::ARMING_STATE_ARMED;
	mavlink_hil_actuator_controls_t controls{};
	controls.time_usec = now;
	controls.mode = MAV_MODE_FLAG_CUSTOM_MODE_ENABLED | (armed ? MAV_MODE_FLAG_SAFETY_ARMED : 0);
	controls.flags = 1; // lockstep

	for (int i = 0; armed && i < actuator_outputs_s::NUM_ACTUATOR_OUTPUTS; i++) {
		controls.controls[i] = outputs.output[i];
	}

	mavlink_hil_state_quaternion_t state{};
	state.time_usec = now;
	memcpy(state.attitude_quaternion, attitude.q, sizeof(state.attitude_quaternion));
	state.rollspeed = angular_velocity.xyz[0];
	state.pitchspeed = angular_velocity.xyz[1];
	state.yawspeed = angular_velocity.xyz[2];
	state.lat = static_cast<int32_t>(global_position.lat * 1e7); // degE7
	state.lon = static_cast<int32_t>(global_position.lon * 1e7);
	state.alt = static_cast<int32_t>(global_position.alt * 1e3f); // mm
	state.vx = static_cast<int16_t>(local_position.vx * 100.f); // cm/s
	state.vy = static_cast<int16_t>(local_position.vy * 100.f);
	state.vz = static_cast<int16_t>(local_position.vz * 100.f);

	uint8_t buffer[MAVLINK_MAX_PACKET_LEN];
	mavlink_message_t message;
	mavlink_msg_hil_actuator_controls_encode(1, 1, &message, &controls);
	send(buffer, mavlink_msg_to_send_buffer(buffer, &message));
	mavlink_msg_hil_state_quaternion_encode(1, 1, &message, &state);
	send(buffer, mavlink_msg_to_send_buffer(buffer, &message));
}

/*
 * Commands
 */

struct Vehicle::Command {
	std::string line;
	int result{0};
	bool done{false};
};

int Vehicle::command(const char *line, uint32_t timeout_ms, int *result)
{
	// Shared with a thread, because the command can need simulated time and outlive this call
	const std::shared_ptr<Command> command{new Command{line}};
	auto *argument = new std::shared_ptr<Command> {command};
	pthread_t thread;

	if (pthread_create(&thread, nullptr, run_command, argument) != 0) {
		delete argument;
		return PX4_EMBED_ERROR_SYSTEM;
	}

	pthread_detach(thread);

	Lock lock{_mutex};
	const auto is_complete = [this, &command] { return command->done || _state != State::Running; };

	if (!_changed.wait_for(lock, std::chrono::milliseconds(timeout_ms), is_complete)) {
		return PX4_EMBED_ERROR_TIMEOUT;
	}

	if (!command->done) {
		return PX4_EMBED_ERROR_ENDED;
	}

	if (result != nullptr) {
		*result = command->result;
	}

	return PX4_EMBED_OK;
}

void *Vehicle::run_command(void *argument)
{
	const std::unique_ptr<std::shared_ptr<Command>> owner{static_cast<std::shared_ptr<Command> *>(argument)};
	Command &command = **owner;
	name_this_thread("command");
	const int result = px4_daemon::Pxh::process_line(command.line, false);

	const Lock lock{vehicle._mutex};
	command.result = result;
	command.done = true;
	vehicle._changed.notify_all();
	return nullptr;
}

/*
 * The end
 */

void Vehicle::set_ended()
{
	const Lock lock{_mutex};
	_state = State::Ended;
	_changed.notify_all();
}

/** Nobody else moves time, so there are no more steps. stop() can do without a simulator. */
void Vehicle::set_simulator_ended()
{
	const Lock lock{_mutex};
	_simulator = Simulator::None;
	_state = (_state == State::Running) ? State::Ended : _state;
	_changed.notify_all();
}

void end_this_thread(void *)
{
	px4_task_exit(0);
}

void Vehicle::shut_down()
{
	// Modules that own what the library cannot take back by itself: a thread or an open file. If a new one is missing
	// here, stop() names its thread in the log. dataman is last because others wait for its answers.
	static constexpr const char *stop_commands[] {
		"logger stop", "mavlink stop-all", "commander stop", "navigator stop", "gimbal stop", "gps stop", "replay stop",
		"uxrce_dds_client stop", "zenoh stop", "load_mon stop", "dataman stop"
	};

	for (const char *stop : stop_commands) {
		{
			const Lock lock{_mutex};
			_stopping = stop;
			_stopping_since = hrt_absolute_time();
		}
		px4_daemon::Pxh::process_line(stop, true);
	}

	{
		const Lock lock{_mutex};
		_stopping = nullptr;
		_end_simulator = true;
		_changed.notify_all();
	}

	// These three threads have no other end
	static work_s end_high_priority{};
	static work_s end_low_priority{};
	static work_s end_timer{};
	work_queue(HPWORK, &end_high_priority, end_this_thread, nullptr, 0);
	work_queue(LPWORK, &end_low_priority, end_this_thread, nullptr, 0);
	hrt_work_queue(&end_timer, end_this_thread, nullptr, 0);

	while (border::running_threads("wq:") > 1) { // the clock
		::usleep(1000);
	}

	// Now nobody gives the work queues anything to do. They end as a whole, and the modules on them do not notice, as at
	// the end of px4. Their objects go with the memory of the library.
	px4_lockstep_wait_for_components();
	param_save_default(true);
	px4::WorkQueueManagerStop();
}

/** Takes the place of the host until all threads have ended: they need simulated time and data to stop */
void Vehicle::run_clock()
{
	name_this_thread("clock");
	static constexpr hrt_abstime interval = 4_ms;
	int wakeups = 250; // for threads that go to sleep in wall time at the moment when simulated time starts
	Lock lock{_mutex};

	while (!_stop_clock) {
		if (_simulator != Simulator::None && !_end_simulator) {
			uint8_t input[MAVLINK_MAX_PACKET_LEN];
			size_t input_size = 0;

			if (_simulator == Simulator::Host) {
				_sensor.time_usec += interval;
				_sensor.xacc += (_sensor.time_usec % (2 * interval)) ? 0.01f : -0.01f; // constant values count as a failure
				mavlink_message_t message;
				mavlink_msg_hil_sensor_encode(1, 1, &message, &_sensor);
				input_size = mavlink_msg_to_send_buffer(input, &message);
			}

			request_step(lock, input, input_size);

		} else {
			// Without the simulator only timers and commands are left, which do not mind how far time jumps
			const hrt_abstime step = _end_simulator ? 25 * interval : interval;
			lock.unlock();
			struct timespec ts;
			abstime_to_ts(&ts, hrt_absolute_time() + step);
			px4_clock_settime(CLOCK_MONOTONIC, &ts);

			if (wakeups > 0) {
				wakeups--;
				border::wake_sleepers();
			}

			lock.lock();
		}

		// ModuleBase gives a module 5 s of simulated time. Most need 20 ms, or 1 s until a poll() ends, so that passes
		// fast. A module that is late waits for something real: then time runs as on the wall, and at last it nearly stops.
		const hrt_abstime waiting = (_stopping != nullptr) ? hrt_absolute_time() - _stopping_since : 0;
		const bool is_late = waiting > 1200_ms;

		if (is_late && _late != _stopping) {
			_late = _stopping;
			border::log((std::string{"PX4 waits for: "} + _stopping).c_str());
		}

		lock.unlock();
		// Such short waits are not exact with every std::condition_variable
		::usleep(waiting > 4_s ? 10 * interval : (is_late ? interval : 250));
		lock.lock();
	}
}

int Vehicle::stop()
{
	{
		const Lock lock{_mutex};

		if (_state == State::Off) {
			border::close();
			return PX4_EMBED_OK;
		}

		_stop = true;
		_changed.notify_all();
	}

	// From here on nothing waits for the host any more, not even a command that the script has left in the background
	if (pthread_create(&_clock_thread, nullptr, run<&Vehicle::run_clock>, nullptr) != 0) {
		border::log("cannot create a thread");
		return PX4_EMBED_ERROR_TIMEOUT;
	}

	border::wake_sleepers();
	const auto deadline = std::chrono::steady_clock::now() + _timeout;

	// All but the clock
	while (border::running_threads() > 1) {
		if (std::chrono::steady_clock::now() > deadline) {
			border::log(("still running: " + border::running_thread_names()).c_str());
			return PX4_EMBED_ERROR_TIMEOUT;
		}

		::usleep(1000);
	}

	// A thread that has slept in simulated time leaves only when time moves on (LockstepScheduler::TimedWait)
	border::join_threads(&_clock_thread);
	{
		const Lock lock{_mutex};
		_stop_clock = true;
		_changed.notify_all();
	}
	border::join_threads(nullptr);
	uORB::Manager::terminate();
	border::close();
	return PX4_EMBED_OK;
}

} // namespace

const VehicleApi px4_embed_vehicle {
	[](const px4_embed_config_t &config, char *error, size_t error_size) { return vehicle.start(config, error, error_size); },
	[](const uint8_t *input, size_t input_size, uint8_t *output, size_t *output_size) { return vehicle.step(input, input_size, output, output_size); },
	[](const char *line, uint32_t timeout_ms, int *result) { return vehicle.command(line, timeout_ms, result); },
	[](const uint8_t *request, size_t size) { return vehicle.begin(request, size); },
	[](uint32_t timeout_ms, const uint8_t **reply, size_t *size) { return vehicle.end(timeout_ms, reply, size); },
	[]() { return vehicle.stop(); },
#if defined(_WIN32)
	get_heap,
#endif
};
