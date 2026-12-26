/**
 * What px4/sitl.hpp promises, tested through the header alone and the same way wherever PX4 runs.
 *
 *     interface_test WORK_DIR process|library|copies
 */

#include "../programs/quadrotor.hpp"

#include <px4/parameters.hpp>
#include <px4/topics/debug_value.h>
#include <px4/topics/vehicle_attitude.h>
#include <px4/topics/vehicle_local_position.h>
#include <px4/topics/vehicle_status.h>

#include <atomic>
#include <cstring>
#include <thread>

using namespace std::chrono_literals;
using px4::Sitl;
using px4::Status;

#if defined(_WIN32)
static void set(const char *name, const char *value) { _putenv_s(name, value); }
static const char *const KILL_PX4 = "taskkill /F /IM px4.exe > NUL";
#else
static void set(const char *name, const char *value) { if (*value) { setenv(name, value, 1); } else { unsetenv(name); } }
static const char *const KILL_PX4 = "pkill -SEGV -x px4 || kill -SEGV $(pidof px4)";
#endif

static int failures = 0;
#define CHECK(condition) do { if (!(condition)) { std::printf("%s:%d: %s\n", __FILE__, __LINE__, #condition); failures++; } } while (0)

/** Failed with this status, and the text says something */
template<typename T>
static bool failed(const px4::Result<T> &result, Status status)
{
	if (!result) { std::printf("    %s\n", result.error().text.c_str()); }

	return !result && result.error().status == status && !result.error().text.empty();
}

/** A program that was built with another definition of vehicle_attitude */
struct changed_attitude_s {
	uint64_t timestamp;
	float q[4];
};

int main(int argc, char **argv)
{
	std::setvbuf(stdout, nullptr, _IOLBF, BUFSIZ);
	const std::string work_dir = argc > 1 ? argv[1] : "interface_test";
	const std::string where = argc > 2 ? argv[2] : "process";
	Sitl::Options options;
	options.where = where == "process" ? Sitl::Where::Process : Sitl::Where::ThisProcess;
	const bool is_only_one = where == "library"; // PX4 as a library works once in a process
	set("PX4_SITL_COPIES", where == "copies" ? "1" : "");
	options.work_dir = work_dir;
	options.instance = 7;

	std::printf("start\n");
	{
		if (!is_only_one) {
			options.model = "no_such_model";
			CHECK(failed(Sitl::start(options), Status::Startup));
		}

		options.model = "none_iris";
		Sitl::Options bad = options;
		bad.work_dir = "";
		CHECK(failed(Sitl::start(bad), Status::Argument));
		bad = options;
		bad.px4_dir = "/no/such/folder";
		CHECK(is_only_one || failed(Sitl::start(bad), Status::System));
	}

	auto started = Sitl::start(options);
	CHECK(started);

	if (!started) { std::printf("%s\n", started.error().text.c_str()); return 1; }

	Sitl sitl = *std::move(started);
	Quadrotor quadrotor;
	px4::Outputs outputs;
	const auto step = [&] {
		quadrotor.move(outputs.actuator, 0.004f);
		auto result = sitl.step(quadrotor.measure(sitl.time() + 4ms));
		CHECK(result);

		if (result) { outputs = *result; }

		return bool{result};
	};

	std::printf("time, units and frames\n");
	{
		// GIVEN a vehicle whose time stands at zero, THEN mistakes with clocks and units are refused, and the vehicle is as before
		CHECK(failed(sitl.step(), Status::Argument)); // none_iris needs sensors
		const auto unix_time = std::chrono::duration_cast<px4::SimClock::duration>(std::chrono::system_clock::now().time_since_epoch());
		CHECK(failed(sitl.step(quadrotor.measure(px4::Time{unix_time})), Status::Argument));
		CHECK(failed(sitl.step(quadrotor.measure(px4::Time{4us})), Status::Argument)); // milliseconds given as microseconds
		px4::Sensors sensors{px4::Time{4ms}, {{0.f, 0.f, -9.81f}, {0.f, 0.f, 0.f}}};
		sensors.baro = px4::Sensors::Baro{1013.25f, 20.f}; // hPa
		CHECK(failed(sitl.step(sensors), Status::Argument));
		CHECK(failed(sitl.step({px4::Time{4ms}, {{0.f, 0.f, 9.81f}, {0.f, 0.f, 0.f}}}), Status::Argument)); // gravity instead of what an accelerometer measures
		CHECK(sitl.time() == px4::Time{});
		CHECK(step() && outputs.time == px4::Time{4ms} && !outputs.armed);
		CHECK(failed(sitl.step(quadrotor.measure(px4::Time{4ms})), Status::Argument)); // time does not move
	}

	std::printf("topics\n");
	{
		auto attitude = sitl.subscribe(px4::topic::vehicle_attitude);
		CHECK(attitude);

		// GIVEN a program that knows fewer fields than PX4, THEN it reads those
		constexpr px4::Topic<changed_attitude_s> fewer{{"vehicle_attitude", "vehicle_attitude:uint64_t timestamp;float[4] q;", 1, sizeof(changed_attitude_s)}};
		auto old_program = sitl.subscribe(fewer);
		CHECK(old_program);

		// GIVEN a program with a field that PX4 does not have or has in another type, THEN it learns which one
		constexpr px4::Topic<changed_attitude_s> renamed{{"vehicle_attitude", "vehicle_attitude:uint64_t timestamp;float[4] quaternion;", 1, sizeof(changed_attitude_s)}};
		CHECK(failed(sitl.subscribe(renamed), Status::Definition));
		constexpr px4::Topic<changed_attitude_s> unknown{{"no_such_topic", "x:uint64_t timestamp;float[4] q;", 1, sizeof(changed_attitude_s)}};
		CHECK(failed(sitl.subscribe(unknown), Status::NotFound));

		// AND it cannot publish what PX4 would read as zero
		CHECK(failed(sitl.advertise(fewer), Status::Definition));

		// WHEN the program publishes, THEN PX4 has the message in the next step, with the time of that step
		auto sent = sitl.advertise(px4::topic::debug_value);
		auto received = sitl.subscribe(px4::topic::debug_value);
		CHECK(sent && received);
		px4::debug_value_s message{};
		message.value = 42.f;
		CHECK(sent->publish(message));
		CHECK(!received->update());
		CHECK(step() && received->update() && received->get().value == 42.f);
		CHECK(received->get().timestamp == static_cast<uint64_t>(outputs.time.time_since_epoch().count()));
		CHECK(!received->update());

		for (int i = 0; i < 1000; i++) { step(); }

		while (attitude->update()) {}

		while (old_program->update()) {}

		CHECK(attitude->get().q[0] != 0.f && std::memcmp(attitude->get().q, old_program->get().q, sizeof(attitude->get().q)) == 0);
		CHECK(outputs.time - px4::Time{std::chrono::microseconds{attitude->get().timestamp}} < 20ms);
	}

	std::printf("parameters\n");
	{
		CHECK(sitl.set(px4::param::MIS_TAKEOFF_ALT, 3.5f));
		auto altitude = sitl.get(px4::param::MIS_TAKEOFF_ALT);
		CHECK(altitude && *altitude == 3.5f);
		CHECK(sitl.get(px4::param::MAV_SYS_ID) && *sitl.get(px4::param::MAV_SYS_ID) == 8);
		CHECK(failed(sitl.get(px4::Parameter<float> {"NO_SUCH_PARAM"}), Status::NotFound));
		CHECK(failed(sitl.get(px4::Parameter<int32_t> {"MIS_TAKEOFF_ALT"}), Status::Definition));
		CHECK(failed(sitl.set(px4::Parameter<int32_t> {"MIS_TAKEOFF_ALT"}, 3), Status::Definition));
	}

	std::printf("requests\n");
	{
		auto status = sitl.subscribe(px4::topic::vehicle_status);
		CHECK(status);

		// WHEN a command is sent that does not exist, THEN the answer says so
		auto wrong = sitl.command(60001);
		CHECK(wrong && wrong->is_pending());

		for (int i = 0; i < 2500 && wrong->is_pending(); i++) { step(); } // commander does not run in lockstep

		CHECK(wrong->result() == PX4_SITL_UNSUPPORTED);

		// WHEN the vehicle is asked to arm before it is ready, THEN the answer is a refusal and the vehicle stays disarmed
		auto early = sitl.arm();

		for (int i = 0; i < 2500 && early->is_pending(); i++) { step(); }

		std::printf("    arming after %.1f s: result %d\n", std::chrono::duration<double>(sitl.time().time_since_epoch()).count(), early->result());
		CHECK(!early->is_pending() && early->is_accepted() == outputs.armed);

		// The shell: a text and a return value
		auto show = sitl.shell("param show -q MIS_TAKEOFF_ALT");
		auto fails = sitl.shell("param show");
		auto unknown = sitl.shell("no_such_command");
		CHECK(show && fails && unknown);

		for (int i = 0; i < 1000 && (show->is_pending() || unknown->is_pending()); i++) { std::this_thread::sleep_for(1ms); }

		std::printf("    \"%s\" result %d, unknown command: %d\n", show->text().c_str(), show->result(), unknown->result());
		CHECK(show->result() == 0 && show->text().find("3.5") != std::string::npos);
		CHECK(unknown->result() != 0);

		// Taking off: asked until PX4 is ready
		px4::Request takeoff;
		int asked = 0;

		for (int i = 0; i < 5000 && !takeoff.is_accepted(); i++) {
			if (!takeoff.is_pending()) { takeoff = sitl.takeoff().value(); asked++; }

			step();
		}

		std::printf("    takeoff accepted after %.1f s, asked %d times\n", std::chrono::duration<double>(sitl.time().time_since_epoch()).count(), asked);

		for (int i = 0; i < 2500; i++) { step(); }

		while (status->update()) {}

		CHECK(outputs.armed && std::abs(quadrotor.height() - 3.5f) < 0.4f);
		CHECK(status->get().arming_state == px4::vehicle_status_s::ARMING_STATE_ARMED);
	}

	std::printf("log\n");
	{
		const std::string log = sitl.log();
		CHECK(log.find("Armed by") != std::string::npos || log.find("Takeoff detected") != std::string::npos);
		CHECK(sitl.log().empty());
	}

	std::printf("two threads at once\n");
	{
		std::atomic<int> busy{0};
		std::atomic<bool> stop{false};
		std::thread other{[&] { while (!stop) { auto r = sitl.get(px4::param::MIS_TAKEOFF_ALT); busy += !r && r.error().status == Status::Busy; } }};

		for (int i = 0; i < 500; i++) {
			quadrotor.move(outputs.actuator, 0.004f);

			auto r = sitl.step(quadrotor.measure(sitl.time() + 4ms));

			while (!r && r.error().status == Status::Busy) { r = sitl.end_step(); } // the first half was done or not

			if (r) { outputs = *r; }
		}

		stop = true;
		other.join();
		std::printf("    refused %d times\n", busy.load());
		CHECK(busy > 0);
	}

	std::printf("owners\n");
	{
		// GIVEN a subscription that outlives its vehicle, THEN it has nothing new, and nothing breaks
		auto position = sitl.subscribe(px4::topic::vehicle_local_position).value();
		Sitl moved = std::move(sitl);
		CHECK(moved.step(quadrotor.measure(moved.time() + 4ms)));
		CHECK(moved.stop());
		CHECK(failed(moved.step(quadrotor.measure(moved.time() + 4ms)), Status::Ended));
		CHECK(failed(moved.stop(), Status::Ended));

		while (position.update()) {}

		CHECK(position->timestamp > 0);
	}

	std::printf("start again\n");
	{
		auto again = Sitl::start(options);
		CHECK(!is_only_one || failed(again, Status::System));
		CHECK(is_only_one || (again && again->time() == px4::Time{}));
		CHECK(is_only_one || (again && again->get(px4::param::MIS_TAKEOFF_ALT) && *again->get(px4::param::MIS_TAKEOFF_ALT) == 3.5f)); // was saved
	}

	if (options.where == Sitl::Where::Process) {
		std::printf("a crash of PX4\n");
		auto victim = Sitl::start(options).value();
		CHECK(victim.step(Quadrotor{} .measure(px4::Time{4ms})));
		(void)!std::system(KILL_PX4);
		CHECK(failed(victim.step(Quadrotor{} .measure(px4::Time{8ms})), Status::Ended));
		CHECK(failed(victim.get(px4::param::MIS_TAKEOFF_ALT), Status::Ended));
	}

	std::printf("%s: %d failures\n", where.c_str(), failures);
	return failures != 0;
}
