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
 * @file embed_test.cpp
 *
 * What px4_embed.h promises to a program. ../example/host.c tests whole flights.
 *
 *     embed_test ETC_FOLDER WORK_FOLDER
 */

#include <arpa/inet.h>
#include <atomic>
#include <cmath>
#include <deque>
#include <mutex>
#include <netinet/in.h>
#include <poll.h>
#include <stdio.h>
#include <string>
#include <string.h>
#include <sys/socket.h>
#include <thread>
#include <unistd.h>
#include <vector>

#include <mavlink.h>
#include <px4_embed.h>

#include "process_usage.h"

static const char *etc_dir;
static std::string work_dir;
static int failures;

static std::mutex log_mutex;
static std::deque<std::string> last_log_lines;
static int log_lines{0};

static const char *const SIH[] {"PX4_SIM_MODEL=sihsim_quadx", nullptr};
static const char *const EXTERNAL[] {"PX4_SIM_MODEL=none_iris", nullptr}; // the vehicle model is in the program

static void write_log(void *, const char *line)
{
	const std::lock_guard<std::mutex> lock{log_mutex};
	log_lines++;
	last_log_lines.push_back(line);

	if (last_log_lines.size() > 20) {
		last_log_lines.pop_front();
	}
}

static void check(bool is_true, const char *text)
{
	printf("  %s %s\n", is_true ? "ok   " : "WRONG", text);

	if (!is_true) {
		failures++;
		const std::lock_guard<std::mutex> lock{log_mutex};

		for (const std::string &line : last_log_lines) {
			printf("        | %s\n", line.c_str());
		}
	}
}

static px4_embed_config_t get_config(const char *const *environment)
{
	px4_embed_config_t config{};
	config.struct_size = sizeof(config);
	config.etc_dir = etc_dir;
	config.work_dir = work_dir.c_str();
	config.environment = environment;
	config.log = write_log;
	return config;
}

static px4_embed_t *start(const px4_embed_config_t &config)
{
	px4_embed_t *vehicle = nullptr;
	char error[200] = "";
	const int result = px4_embed_start(&config, &vehicle, error, sizeof(error));

	if (result != PX4_EMBED_OK) {
		printf("  start: %d, %s\n", result, error);
	}

	check(result == PX4_EMBED_OK, "start");
	return vehicle;
}

static int step(px4_embed_t *vehicle, const uint8_t *input = nullptr, size_t input_size = 0)
{
	uint8_t output[512];
	size_t output_size = sizeof(output);
	return px4_embed_step(vehicle, input, input_size, output, &output_size);
}

/** @return the first error */
static int run(px4_embed_t *vehicle, int steps)
{
	int result = PX4_EMBED_OK;

	for (int i = 0; i < steps && result == PX4_EMBED_OK; i++) {
		result = step(vehicle);
	}

	return result;
}

static size_t write_sensor(uint8_t *buffer, uint64_t time_us, uint8_t id = 0)
{
	mavlink_hil_sensor_t sensor{};
	sensor.time_usec = time_us;
	sensor.zacc = -9.81f;
	sensor.xmag = 0.2f;
	sensor.zmag = 0.4f;
	sensor.abs_pressure = 955.f;
	sensor.fields_updated = 0x1fff;
	sensor.id = id;
	mavlink_message_t message;
	mavlink_msg_hil_sensor_encode(1, 200, &message, &sensor);
	return mavlink_msg_to_send_buffer(buffer, &message);
}

static bool is_port_free(uint16_t port)
{
	const int fd = socket(AF_INET, SOCK_DGRAM, 0);
	sockaddr_in address{};
	address.sin_family = AF_INET;
	address.sin_port = htons(port);
	const bool is_free = bind(fd, reinterpret_cast<sockaddr *>(&address), sizeof(address)) == 0;
	close(fd);
	return is_free;
}

static void test_arguments()
{
	printf("wrong arguments\n");
	px4_embed_t *vehicle = nullptr;
	char error[200] = "";

	// GIVEN: configurations that miss something, or name a folder that cannot be used
	px4_embed_config_t too_small = get_config(SIH);
	too_small.struct_size = 4;
	px4_embed_config_t too_new = get_config(SIH);
	too_new.struct_size = 4000;
	px4_embed_config_t no_etc = get_config(SIH);
	no_etc.etc_dir = "/no/such/folder";
	px4_embed_config_t no_work = get_config(SIH);
	const std::string below_a_file = std::string{etc_dir} + "/init.d-posix/rcS/no";
	no_work.work_dir = below_a_file.c_str();
	const px4_embed_config_t good = get_config(SIH);

	// WHEN: the program starts a vehicle, or uses one that does not exist
	// THEN: it gets an error, a reason and no vehicle
	check(px4_embed_start(nullptr, &vehicle, error, sizeof(error)) == PX4_EMBED_ERROR_ARGUMENT, "no configuration");
	check(px4_embed_start(&good, nullptr, error, sizeof(error)) == PX4_EMBED_ERROR_ARGUMENT, "no place for the vehicle");
	check(px4_embed_start(&too_small, &vehicle, error, sizeof(error)) == PX4_EMBED_ERROR_ARGUMENT, "struct_size too small");
	check(px4_embed_start(&too_new, &vehicle, nullptr, 0) == PX4_EMBED_ERROR_ARGUMENT, "struct_size of a newer header");
	check(px4_embed_start(&no_etc, &vehicle, error, sizeof(error)) == PX4_EMBED_ERROR_ARGUMENT
	      && strstr(error, "/no/such/folder"), "no etc folder");
	check(px4_embed_start(&no_work, &vehicle, error, sizeof(error)) == PX4_EMBED_ERROR_SYSTEM
	      && strstr(error, no_work.work_dir), "no work folder");
	check(vehicle == nullptr, "no vehicle");
	check(px4_embed_step(nullptr, nullptr, 0, nullptr, nullptr) == PX4_EMBED_ERROR_ARGUMENT, "step without a vehicle");
	check(px4_embed_command(nullptr, "ver all", 0, nullptr) == PX4_EMBED_ERROR_ARGUMENT, "command without a vehicle");
	check(px4_embed_stop(nullptr) == PX4_EMBED_ERROR_ARGUMENT, "stop without a vehicle");
}

static void test_failing_script()
{
	printf("a startup script that fails\n");
	// GIVEN: a model that does not exist
	const char *const environment[] {"PX4_SIM_MODEL=no_such_model", nullptr};
	const px4_embed_config_t config = get_config(environment);
	px4_embed_t *vehicle = nullptr;

	// WHEN: the vehicle starts
	// THEN: it does not, and the next one does
	check(px4_embed_start(&config, &vehicle, nullptr, 0) == PX4_EMBED_ERROR_STARTUP && vehicle == nullptr, "no vehicle");
	vehicle = start(get_config(SIH));
	check(px4_embed_stop(vehicle) == PX4_EMBED_OK, "stop before the first step");
}

static void test_commands()
{
	printf("commands\n");
	// GIVEN: a running vehicle
	px4_embed_t *vehicle = start(get_config(SIH));
	check(run(vehicle, 500) == PX4_EMBED_OK, "500 steps");

	// WHEN: the program runs a command
	// THEN: it gets its result, or a timeout if the command needs more simulated time
	int result = 99;
	check(px4_embed_command(vehicle, "param set MPC_XY_VEL_MAX 7.5", 5000, &result) == PX4_EMBED_OK && result == 0, "param set");
	check(px4_embed_command(vehicle, "no_such_command", 5000, &result) == PX4_EMBED_OK && result != 0, "unknown command");
	check(px4_embed_command(vehicle, "sleep 1", 50, &result) == PX4_EMBED_ERROR_TIMEOUT, "sleep 1 needs simulated time");
	check(run(vehicle, 300) == PX4_EMBED_OK, "and gets it from the next steps");

	// WHEN: the output of a step does not fit, or a step of SIH has input
	// THEN: that is an error, and the vehicle goes on
	uint8_t buffer[300];
	size_t size = 10;
	check(px4_embed_step(vehicle, nullptr, 0, buffer, &size) == PX4_EMBED_ERROR_BUFFER, "10 bytes are not enough");
	check(step(vehicle, buffer, write_sensor(buffer, 9000000)) == PX4_EMBED_ERROR_ARGUMENT, "SIH takes no input");
	check(px4_embed_step(vehicle, nullptr, 0, nullptr, nullptr) == PX4_EMBED_OK, "a step without output");

	// WHEN: the vehicle stops while a command still waits
	// THEN: the command gets the time that it needs
	check(px4_embed_command(vehicle, "sleep 60", 0, nullptr) == PX4_EMBED_ERROR_TIMEOUT, "sleep 60");
	check(px4_embed_stop(vehicle) == PX4_EMBED_OK, "stop");

	// WHEN: a command shuts PX4 down
	// THEN: the program goes on
	vehicle = start(get_config(SIH));
	check(run(vehicle, 100) == PX4_EMBED_OK, "100 steps");
	check(px4_embed_command(vehicle, "shutdown", 5000, nullptr) == PX4_EMBED_ERROR_ENDED, "shutdown");
	check(step(vehicle) == PX4_EMBED_ERROR_ENDED, "no more steps");
	check(px4_embed_stop(vehicle) == PX4_EMBED_OK, "stop");

	// WHEN: a command stops the simulator
	// THEN: nobody else can move time, but the program does not wait for that
	vehicle = start(get_config(SIH));
	check(run(vehicle, 100) == PX4_EMBED_OK, "100 steps");
	check(px4_embed_command(vehicle, "simulator_sih stop", 50, nullptr) == PX4_EMBED_ERROR_TIMEOUT, "simulator_sih stop");
	check(run(vehicle, 2) == PX4_EMBED_ERROR_ENDED, "no more steps");
	check(px4_embed_stop(vehicle) == PX4_EMBED_OK, "stop");
}

static void test_network()
{
	printf("network\n");
	// GIVEN: a vehicle without network
	px4_embed_config_t config = get_config(SIH);
	config.instance = 9;
	px4_embed_t *vehicle = start(config);
	check(run(vehicle, 100) == PX4_EMBED_OK, "100 steps");

	// THEN: it has no ports
	check(is_port_free(14589) && is_port_free(18579), "ports closed");
	check(px4_embed_stop(vehicle) == PX4_EMBED_OK, "stop");

	// GIVEN: the same with network
	config.network = 1;
	vehicle = start(config);
	check(run(vehicle, 2000) == PX4_EMBED_OK, "2000 steps");
	check(!is_port_free(14589) && !is_port_free(18579), "ports open");

	// WHEN: somebody sends the shutdown command
	uint8_t buffer[MAVLINK_MAX_PACKET_LEN];
	mavlink_message_t message;
	const int fd = socket(AF_INET, SOCK_DGRAM, 0);
	sockaddr_in address{};
	address.sin_family = AF_INET;
	address.sin_port = htons(14589);
	address.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
	mavlink_msg_command_long_pack(255, 190, &message, 10, 1, MAV_CMD_PREFLIGHT_REBOOT_SHUTDOWN, 0, 2.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f);
	const size_t size = mavlink_msg_to_send_buffer(buffer, &message);
	check(sendto(fd, buffer, size, 0, reinterpret_cast<sockaddr *>(&address), sizeof(address)) == static_cast<ssize_t>(size), "shutdown sent");

	// THEN: PX4 refuses, because only the program can end the vehicle
	int result = PX4_EMBED_OK;
	pollfd reply{fd, POLLIN, 0};

	for (int i = 0; i < 5000 && result == PX4_EMBED_OK && poll(&reply, 1, 0) == 0; i++) {
		result = step(vehicle);
		usleep(200); // the message needs wall time
	}

	uint8_t ack = 255;
	mavlink_status_t status{};
	ssize_t received;

	while (ack == 255 && poll(&reply, 1, 1000) > 0 && (received = recv(fd, buffer, sizeof(buffer), 0)) > 0) {
		for (ssize_t i = 0; i < received; i++) {
			if (mavlink_parse_char(MAVLINK_COMM_2, buffer[i], &message, &status) && message.msgid == MAVLINK_MSG_ID_COMMAND_ACK) {
				ack = mavlink_msg_command_ack_get_result(&message);
			}
		}

		result = (result == PX4_EMBED_OK) ? run(vehicle, 20) : result;
	}

	close(fd);
	check(ack == MAV_RESULT_DENIED, "denied");
	check(result == PX4_EMBED_OK && run(vehicle, 100) == PX4_EMBED_OK, "the vehicle goes on");
	check(px4_embed_stop(vehicle) == PX4_EMBED_OK, "stop");
}

static void test_exchange()
{
	printf("the exchange with a vehicle model\n");
	uint8_t input[300];
	px4_embed_t *vehicle = start(get_config(EXTERNAL));

	// WHEN: the input is not one step
	// THEN: that is an error, and time stands still
	check(step(vehicle) == PX4_EMBED_ERROR_ARGUMENT, "no message");
	check(step(vehicle, input, write_sensor(input, 5000000, 1)) == PX4_EMBED_ERROR_ARGUMENT, "only sensor 1");
	check(step(vehicle, input, write_sensor(input, 5000000)) == PX4_EMBED_OK, "the first step, at 5 s");
	check(step(vehicle, input, write_sensor(input, 5000000)) == PX4_EMBED_ERROR_ARGUMENT, "5 s again");
	check(step(vehicle, input, write_sensor(input, 4000000)) == PX4_EMBED_ERROR_ARGUMENT, "back to 4 s");
	size_t size = write_sensor(input, 5004000);
	size += write_sensor(input + size, 5008000);
	check(step(vehicle, input, size) == PX4_EMBED_ERROR_ARGUMENT, "two steps in one call");
	memset(input, 0xfd, sizeof(input));
	check(step(vehicle, input, sizeof(input)) == PX4_EMBED_ERROR_ARGUMENT, "no MAVLink");

	// WHEN: steps follow
	// THEN: the vehicle goes on
	int result = PX4_EMBED_OK;

	for (int i = 1; i <= 500 && result == PX4_EMBED_OK; i++) {
		result = step(vehicle, input, write_sensor(input, 6000000 + i * 4000));
	}

	check(result == PX4_EMBED_OK, "500 steps");

	// WHEN: a command stops the simulator, which is the program here
	// THEN: it has to wait until the program does so
	check(px4_embed_command(vehicle, "simulator_mavlink stop", 50, nullptr) == PX4_EMBED_ERROR_TIMEOUT, "simulator_mavlink stop");
	check(step(vehicle, input, write_sensor(input, 9000000)) == PX4_EMBED_OK, "one more step");
	check(px4_embed_stop(vehicle) == PX4_EMBED_OK, "stop");
}

static void test_log_file()
{
	printf("the log\n");
	// GIVEN: the vehicles so far had a log function
	check(log_lines > 100, "lines came to the log function");

	// WHEN: there is none, and the work folder does not exist yet, nor the one above it
#if defined(_WIN32)
	const std::string folder = work_dir + "\\new folder\\vehicle 1";
#else
	const std::string folder = work_dir + "/new folder/vehicle 1";
#endif
	px4_embed_config_t config = get_config(SIH);
	config.log = nullptr;
	config.work_dir = folder.c_str();
	const std::string file = work_dir + "/new folder/vehicle 1/px4.log";
	unlink(file.c_str());
	px4_embed_t *vehicle = start(config);

	// THEN: the lines are in a file there
	check(px4_embed_stop(vehicle) == PX4_EMBED_OK, "stop");
	check(access(file.c_str(), R_OK) == 0, "px4.log");
}

struct Flight {
	std::atomic<bool> is_ready{false};
	bool is_good{false};
};

static void fly(int id, Flight &flight)
{
	// GIVEN: a vehicle that climbs to a height of its own, and says when it can
	const double wanted = 3. + id;
	const std::string height = "PX4_PARAM_MIS_TAKEOFF_ALT=" + std::to_string(wanted);
	const char *const environment[] {SIH[0], height.c_str(), nullptr};
	const std::string folder = work_dir + "/" + std::to_string(id);
	px4_embed_config_t config = get_config(environment);
	config.instance = static_cast<uint32_t>(id);
	config.work_dir = folder.c_str();
	config.log_user = &flight;
	config.log = [](void *user, const char *line) {
		write_log(nullptr, line);

		if (strstr(line, "Ready for takeoff!") != nullptr) {
			static_cast<Flight *>(user)->is_ready = true;
		}
	};
	px4_embed_t *vehicle = nullptr;
	int result = px4_embed_start(&config, &vehicle, nullptr, 0);

	mavlink_message_t buffer{};
	mavlink_status_t status{};
	double ground = NAN;
	double top = 0.;

	// WHEN: it takes off
	bool has_asked = false;

	for (int i = 0, steps_there = 0; i < 30000 && steps_there < 1000 && result == PX4_EMBED_OK; i++) {
		uint8_t output[512];
		size_t size = sizeof(output);
		result = px4_embed_step(vehicle, nullptr, 0, output, &size);

		for (size_t k = 0; k < size && result == PX4_EMBED_OK; k++) {
			mavlink_message_t message;
			mavlink_status_t unused;

			if (mavlink_frame_char_buffer(&buffer, &status, output[k], &message, &unused) == MAVLINK_FRAMING_OK
			    && message.msgid == MAVLINK_MSG_ID_HIL_STATE_QUATERNION) {
				const double altitude = mavlink_msg_hil_state_quaternion_get_alt(&message) * 1e-3;
				ground = std::isnan(ground) ? altitude : ground;
				top = std::fmax(top, altitude - ground);
			}
		}

		// Once: a second takeoff would add its height to the first. How many steps it takes until the command has an
		// effect depends on the load of the computer, because a step does not wait for commander and navigator
		if (!has_asked && flight.is_ready) {
			px4_embed_command(vehicle, "commander takeoff", 0, nullptr);
			has_asked = true;
		}

		steps_there += top > wanted - 0.2;
	}

	const int stopped = px4_embed_stop(vehicle);

	// THEN: it reaches its height and stays there
	flight.is_good = result == PX4_EMBED_OK && stopped == PX4_EMBED_OK && std::fabs(top - wanted) < 0.3;
	printf("        vehicle %d climbed to %.2f m, step %d, stop %d\n", id, top, result, stopped);
}

static void test_several_vehicles()
{
	printf("three vehicles side by side\n");
	Flight flights[3];
	std::vector<std::thread> threads;

	for (int i = 0; i < 3; i++) {
		threads.emplace_back(fly, i, std::ref(flights[i]));
	}

	for (std::thread &thread : threads) {
		thread.join();
	}

	check(flights[0].is_good && flights[1].is_good && flights[2].is_good, "each one flies to its own height");
}

static void test_nothing_is_left()
{
	printf("start and stop, ten times\n");
	// GIVEN: a program that has started and stopped vehicles before
	const ProcessUsage before = get_process_usage();
	bool is_good = true;

	// WHEN: it does so ten times more
	for (int i = 0; i < 10; i++) {
		px4_embed_t *vehicle = nullptr;
		const px4_embed_config_t config = get_config(i % 2 ? SIH : EXTERNAL);
		is_good &= px4_embed_start(&config, &vehicle, nullptr, 0) == PX4_EMBED_OK;
		is_good &= i % 2 == 0 || run(vehicle, 40 * i) == PX4_EMBED_OK;
		is_good &= px4_embed_stop(vehicle) == PX4_EMBED_OK;
	}

	// THEN: nothing is left of them. The system can take a moment to forget a thread that has ended
	ProcessUsage after = get_process_usage();

	for (int i = 0; i < 100 && after.threads > before.threads; i++) {
		usleep(10000);
		after = get_process_usage();
	}

	printf("        threads %d, now %d; open files %d, now %d; memory %zu, now %zu bytes\n", before.threads, after.threads,
	       before.files, after.files, before.memory, after.memory);
	check(is_good, "all of them");
	check(after.threads <= before.threads, "no thread");
	check(after.files <= before.files, "no open file");
	check(after.memory < before.memory + 64 * 1024, "no memory");
}

int main(int argc, char **argv)
{
	setvbuf(stdout, nullptr, _IOLBF, BUFSIZ);

	if (argc < 3 || px4_embed_abi() != PX4_EMBED_ABI) {
		return 1;
	}

	etc_dir = argv[1];
	work_dir = argv[2];
	test_arguments();
	test_failing_script();
	test_commands();
	test_network();
	test_exchange();
	test_log_file();
	test_several_vehicles();
	test_nothing_is_left();

	// GIVEN: a running vehicle
	printf("the program ends without px4_embed_stop()\n");
	check(run(start(get_config(SIH)), 100) == PX4_EMBED_OK, "100 steps");
	printf("%d failures\n", failures);

	// WHEN: the program ends without px4_embed_stop()
	// THEN: it has its own exit code and does not wait for PX4, or the time limit of the test finds it
	return failures != 0;
}
