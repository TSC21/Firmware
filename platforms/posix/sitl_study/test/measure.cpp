/**
 * Time for start, step and stop with the vehicle model in the program, in flight.
 *
 *     measure WORK_DIR process|library|copies [SUBSCRIPTIONS] [ADDRESS] [VEHICLES]
 */

#include "../programs/quadrotor.hpp"

#include <px4/topics/actuator_motors.h>
#include <px4/topics/battery_status.h>
#include <px4/topics/sensor_combined.h>
#include <px4/topics/vehicle_attitude.h>
#include <px4/topics/vehicle_attitude_setpoint.h>
#include <px4/topics/vehicle_angular_velocity.h>
#include <px4/topics/vehicle_global_position.h>
#include <px4/topics/vehicle_local_position.h>
#include <px4/topics/vehicle_local_position_setpoint.h>
#include <px4/topics/vehicle_status.h>

#include <cstring>

using namespace std::chrono_literals;
using Clock = std::chrono::steady_clock;

static double us(Clock::duration d) { return std::chrono::duration<double, std::micro>(d).count(); }

struct Vehicle {
	px4::Sitl sitl;
	Quadrotor quadrotor{};
	px4::Outputs outputs{};
	px4::Request takeoff{};
};

int main(int argc, char **argv)
{
	const std::string work_dir = argv[1], where = argv[2];
	const int subscriptions = argc > 3 ? std::stoi(argv[3]) : 0;
	const unsigned count = argc > 5 ? static_cast<unsigned>(std::stoi(argv[5])) : 1;
	std::vector<Vehicle> vehicles;
	double start_ms = 0.;

#if !defined(_WIN32)

	if (where == "copies") { setenv("PX4_SITL_COPIES", "1", 1); }

#endif

	for (unsigned i = 0; i < count; i++) {
		px4::Sitl::Options options;
		options.model = "none_iris";
		options.instance = i;
		options.work_dir = work_dir + std::to_string(i);
		options.where = where == "process" ? px4::Sitl::Where::Process : px4::Sitl::Where::ThisProcess;
		options.address = argc > 4 && std::strcmp(argv[4], "tcp") != 0 ? argv[4] : "";
		const auto before = Clock::now();
		vehicles.push_back({px4::Sitl::start(options).value()});
		start_ms += us(Clock::now() - before) / 1000. / count;
	}

	px4::Sitl &first = vehicles[0].sitl;
	uint64_t messages = 0;
	auto a = subscriptions > 0 ? first.subscribe(px4::topic::vehicle_attitude).value() : decltype(first.subscribe(
	px4::topic::vehicle_attitude).value()) {};
	auto b = subscriptions > 1 ? first.subscribe(px4::topic::vehicle_local_position).value() : decltype(first.subscribe(
	px4::topic::vehicle_local_position).value()) {};
	auto c = subscriptions > 2 ? first.subscribe(px4::topic::vehicle_angular_velocity).value() : decltype(first.subscribe(
	px4::topic::vehicle_angular_velocity).value()) {};
	auto d = subscriptions > 3 ? first.subscribe(px4::topic::sensor_combined).value() : decltype(first.subscribe(
	px4::topic::sensor_combined).value()) {};
	auto e = subscriptions > 4 ? first.subscribe(px4::topic::actuator_motors).value() : decltype(first.subscribe(
	px4::topic::actuator_motors).value()) {};
	auto f = subscriptions > 5 ? first.subscribe(px4::topic::vehicle_attitude_setpoint).value() : decltype(first.subscribe(
	px4::topic::vehicle_attitude_setpoint).value()) {};
	auto g = subscriptions > 6 ? first.subscribe(px4::topic::vehicle_global_position).value() : decltype(first.subscribe(
	px4::topic::vehicle_global_position).value()) {};
	auto h = subscriptions > 7 ? first.subscribe(px4::topic::vehicle_status).value() : decltype(first.subscribe(
	px4::topic::vehicle_status).value()) {};
	auto i = subscriptions > 8 ? first.subscribe(px4::topic::battery_status).value() : decltype(first.subscribe(
	px4::topic::battery_status).value()) {};
	auto j = subscriptions > 9 ? first.subscribe(px4::topic::vehicle_local_position_setpoint).value() : decltype(first.subscribe(
	px4::topic::vehicle_local_position_setpoint).value()) {};

	std::vector<double> step_us;
	const int steps = 10000, measured = 4000;
	Clock::time_point measure_start;

	for (int step = 0; step < steps; step++) {
		if (step == steps - measured) { measure_start = Clock::now(); }

		std::vector<px4::Sensors> sensors;

		for (Vehicle &v : vehicles) {
			v.quadrotor.move(v.outputs.actuator, 0.004f);
			sensors.push_back(v.quadrotor.measure(v.sitl.time() + 4ms));
		}

		const auto before = Clock::now();

		for (size_t n = 0; n < vehicles.size(); n++) { vehicles[n].sitl.begin_step(sensors[n]).value(); }

		for (Vehicle &v : vehicles) { v.outputs = v.sitl.end_step().value(); }

		messages += a.update() + b.update() + c.update() + d.update() + e.update() + f.update() + g.update() + h.update() + i.update() + j.update();

		if (step >= steps - measured) { step_us.push_back(us(Clock::now() - before)); }

		for (Vehicle &v : vehicles) {
			if (step > 1250 && !v.takeoff.is_accepted() && !v.takeoff.is_pending()) { v.takeoff = v.sitl.takeoff().value(); }
		}
	}

	const double seconds = us(Clock::now() - measure_start) / 1e6;
	bool is_flying = true;

	for (Vehicle &v : vehicles) { is_flying = is_flying && v.outputs.armed && v.quadrotor.height() > 1.5f; }

	const auto before = Clock::now();
	vehicles.clear();
	const double stop_ms = us(Clock::now() - before) / 1000. / count;
	std::sort(step_us.begin(), step_us.end());
	std::printf("%-8s %-5s vehicles %u topics %2d: start %4.0f ms, step median %5.1f us, 99 %% below %5.1f us, longest %6.0f us, %6.0f steps/s, stop %4.0f ms, %s, %.1f messages/step\n",
		    where.c_str(), argc > 4 ? std::string(argv[4]).substr(0, 4).c_str() : "tcp", count, subscriptions, start_ms, step_us[step_us.size() / 2],
		    step_us[step_us.size() * 99 / 100], step_us.back(), measured * count / seconds, stop_ms, is_flying ? "flying" : "NOT FLYING",
		    double(messages) / steps);
	return is_flying ? 0 : 1;
}
