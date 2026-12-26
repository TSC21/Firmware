/**
 * @file faults.cpp
 *
 * What a simulation program meets when things go wrong.
 *
 *     faults PX4
 */

#include <cmath>
#include <csignal>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <dirent.h>
#include <fstream>
#include <limits>
#include <sys/wait.h>
#include <unistd.h>

#include <px4_sitl/topics.hpp>

#include "../examples/quadrotor.hpp"

using namespace px4::sitl;
using namespace std::chrono_literals;

static int failures = 0;

static void expect(bool good, const char *what, const std::string &detail = "")
{
	failures += !good;
	std::printf("%s %s%s%s\n", good ? "  ok  " : " WRONG", what, detail.empty() ? "" : ": ", detail.substr(0, 150).c_str());
	std::fflush(stdout);
}

/** Processes with this name whose parent is the given one, 0: any */
static std::vector<int> processes(const char *name, int parent = 0)
{
	std::vector<int> result;
	DIR *proc = opendir("/proc");

	while (const dirent *entry = readdir(proc)) {
		std::ifstream file{std::string{"/proc/"} + entry->d_name + "/stat"};
		std::string text;

		if (atoi(entry->d_name) > 0 && std::getline(file, text) && text.find(std::string{"("} + name + ")") != std::string::npos) {
			char state;
			int its_parent = 0;
			std::sscanf(strrchr(text.c_str(), ')') + 2, "%c %d", &state, &its_parent);

			if (state != 'Z' && (parent == 0 || its_parent == parent)) { result.push_back(atoi(entry->d_name)); }
		}
	}

	closedir(proc);
	return result;
}

static int open_files()
{
	int count = 0;
	DIR *folder = opendir("/proc/self/fd");

	while (readdir(folder)) { count++; }

	closedir(folder);
	return count;
}

struct Flight {
	explicit Flight(Config config_) : config(std::move(config_)) {}
	Status start() { time = 0ms; vehicle = Quadrotor{}; return autopilot.start(config); }
	Status run(Time duration)
	{
		Status status;

		for (const Time end = time + duration; status && time < end;) {
			time += 4ms;
			status = autopilot.step(time, vehicle.sensors());
			vehicle.advance(4ms, autopilot.actuators());

			for (const Answer &answer : autopilot.answers()) { answers.push_back(answer); }
		}

		return status;
	}

	/** @return true if the vehicle has reached its height */
	bool take_off()
	{
		for (int i = 0; i < 100 && !autopilot.state().ready_to_arm; i++) { (void)run(100ms); }

		autopilot.send(takeoff());
		autopilot.send(arm());
		(void)run(8s);
		return std::abs(vehicle.height() - 3.f) < 0.5f;
	}

	Config config;
	Autopilot autopilot;
	Quadrotor vehicle;
	Time time{0};
	std::vector<Answer> answers;
};

int main(int argc, char **argv)
{
	Config config;
	config.px4 = argc > 1 ? argv[1] : "px4";
	config.parameters = {{"MIS_TAKEOFF_ALT", 3.f}, {"SDLOG_BACKEND", 0}};
	Status status;

	{ // GIVEN a program that uses the library in a wrong way
		Flight flight{config};
		status = flight.autopilot.step(4ms, flight.vehicle.sensors());
		expect(status.error() == Error::not_running, "a step before the start", status.text());

		flight.config.px4 = "/nowhere/px4";
		status = flight.start();
		expect(status.error() == Error::start_failed, "px4 is not there", status.text());

		flight.config.px4 = config.px4;
		flight.config.airframe = "flying_carpet";
		status = flight.start();
		expect(status.error() == Error::start_failed && status.text().find("Unknown model") != std::string::npos, "an airframe that does not exist", status.text());

		flight.config.airframe = config.airframe;
		expect(static_cast<bool>(flight.start()), "the same object starts with a good one");
		expect(static_cast<bool>(flight.run(1s)), "and steps");
		status = flight.autopilot.step(flight.time, flight.vehicle.sensors());
		expect(status.error() == Error::invalid_argument, "time stands still", status.text());

		status = flight.autopilot.step(std::chrono::duration_cast<Time>(std::chrono::system_clock::now().time_since_epoch()), flight.vehicle.sensors());
		expect(status.error() == Error::invalid_argument, "the time of the day in place of simulated time", status.text());

		Sensors sensors = flight.vehicle.sensors();
		sensors.imu.acceleration.x = std::numeric_limits<float>::quiet_NaN();
		status = flight.autopilot.step(flight.time + 4ms, sensors);
		expect(status.error() == Error::invalid_argument, "an IMU sample that is not a number", status.text());
		sensors = flight.vehicle.sensors();
		sensors.magnetometer = {{0.21f, 0.f, 0.42f}};
		status = flight.autopilot.step(flight.time + 4ms, sensors);
		expect(status.error() == Error::invalid_argument, "a magnetic field in gauss", status.text());
		sensors.magnetometer.reset();
		sensors.barometer = {955.f, 15.f};
		status = flight.autopilot.step(flight.time + 4ms, sensors);
		expect(status.error() == Error::invalid_argument, "an air pressure in hPa", status.text());

		// WHEN it goes on THEN nothing has happened to the flight
		flight.autopilot.send(arm());
		(void)flight.run(200ms);
		expect(!flight.answers.empty() && !flight.answers.front().accepted, "PX4 refuses to arm after one second, and says so");
		const bool flies = flight.take_off();
		expect(flies, "it takes off later", std::to_string(flight.vehicle.height()) + " m");

		// Parameters, shell and topics while time stands still
		expect(static_cast<bool>(flight.autopilot.set_parameter("MPC_XY_VEL_MAX", 7.5f)) && flight.autopilot.parameter("MPC_XY_VEL_MAX") == ParameterValue{7.5f}, "a parameter is set and read");
		expect(!flight.autopilot.parameter("NO_SUCH_PARAM"), "one that does not exist is not there");
		ShellResult shell;
		status = flight.autopilot.shell("commander status", shell);
		expect(status && shell.code == 0 && shell.output.find("Arm") != std::string::npos, "a line in PX4's shell", shell.output);

		Subscription<vehicle_local_position_s> position{flight.autopilot};
		(void)flight.run(100ms);
		const bool updated = position.update();
		expect(updated && std::abs(position->z + 3.f) < 0.5f, "a uORB topic", std::to_string(position->z) + " m, NED");

		// WHEN PX4 crashes in the air
		const std::vector<int> px4 = processes("px4", getpid());
		expect(px4.size() == 1, "one px4 belongs to this program");
		kill(px4.at(0), SIGSEGV);
		status = flight.run(1s);
		expect(status.error() == Error::ended && status.text().find("signal 11") != std::string::npos, "PX4 crashes, the program goes on", status.text());
		expect(static_cast<bool>(flight.start()) && flight.take_off(), "and starts it again and flies");

		// WHEN it does not answer
		flight.config.timeout = 300ms;
		expect(static_cast<bool>(flight.start()), "a start with a limit of 0.3 s");
		(void)flight.run(100ms);
		const int id = processes("px4", getpid()).at(0);
		kill(id, SIGSTOP);
		status = flight.run(4ms);
		expect(status.error() == Error::timeout, "PX4 does not answer", status.text());
		kill(id, SIGCONT);
		expect(static_cast<bool>(flight.autopilot.finish_step()) && flight.run(1s), "the step is finished later and the flight goes on");
	}
	expect(processes("px4", getpid()).empty(), "nothing is left when the object is gone");

	{ // GIVEN an editor in which somebody presses Play and Stop
		Flight flight{config};
		(void)flight.start();
		(void)flight.autopilot.stop();
		const int files = open_files();
		const auto begin = std::chrono::steady_clock::now();
		int good = 0;

		for (int i = 0; i < 50; i++) { good += flight.start() && flight.run(i % 2 ? 0s : 200ms) && flight.autopilot.stop(); }

		const double ms = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - begin).count() / 50;
		expect(good == 50, "50 times start, some steps, stop", std::to_string(ms) + " ms each");
		expect(open_files() == files && processes("px4", getpid()).empty(), "no file and no process is left");
	}

	{ // GIVEN a program that is killed in the middle of a flight
		const int child = fork();

		if (child == 0) {
			Flight flight{config};
			(void)flight.start();

			while (flight.run(1s)) {}

			_exit(0);
		}

		usleep(1000000);
		const std::vector<int> px4 = processes("px4", child);
		kill(child, SIGKILL);
		waitpid(child, nullptr, 0);
		int waited = 0;

		while (waited < 3000 && !px4.empty() && kill(px4[0], 0) == 0) { usleep(10000); waited += 10; }

		expect(px4.size() == 1 && waited < 3000, "the program is killed, and its px4 ends too", "after " + std::to_string(waited) + " ms");
	}

	std::printf("%d failures\n", failures);
	return failures != 0;
}
