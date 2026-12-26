/**
 * @file px4/sitl.hpp
 *
 * PX4 SITL as a C++ object. Header only, on top of the C functions in px4/sitl.h: the
 * program can have another compiler, C++ runtime and settings than PX4. Needs C++17,
 * works without exceptions and without RTTI.
 *
 *     px4::Sitl::Options options;
 *     options.model = "none_iris";
 *     options.work_dir = "flight";
 *     px4::Sitl sitl = px4::Sitl::start(options).value();
 *     auto position = sitl.subscribe(px4::topic::vehicle_local_position).value();
 *     px4::Request takeoff = sitl.takeoff().value();
 *
 *     while (px4::Result<px4::Outputs> outputs = sitl.step(sensors())) {
 *             move(outputs->actuator);
 *             position.update();
 *     }
 *
 * Units, frames and time can only be mixed up on purpose: vectors have the name of their
 * frame as type, numbers the unit in the name, and simulated time has a clock of its own,
 * which does not convert to the clocks of the computer.
 */

#pragma once

#include <px4/parameter.h>
#include <px4/sitl.h>
#include <px4/topics/vehicle_command.h>
#include <px4/topics/vehicle_status.h>

#include <algorithm>
#include <array>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <iterator>
#include <memory>
#include <optional>
#include <string>
#include <utility>
#include <vector>

#if defined(__cpp_exceptions) || defined(_CPPUNWIND)
#include <stdexcept>
#endif

namespace px4
{

/** Simulated time. No now(): every PX4 has a time of its own, see Sitl::time(). */
struct SimClock {
	using duration = std::chrono::duration<int64_t, std::micro>;
	using rep = duration::rep;
	using period = duration::period;
	using time_point = std::chrono::time_point<SimClock>;
	static constexpr bool is_steady = false;
};

/** Counted from the start of the PX4 that it belongs to */
using Time = SimClock::time_point;

/** The fields named timestamp have the same time as a number of microseconds */
constexpr Time from_timestamp(uint64_t timestamp) { return Time{SimClock::duration{static_cast<int64_t>(timestamp)}}; }

/** A vector of the vehicle */
struct Frd {
	float forward, right, down;
};

/** A vector of the world */
struct Ned {
	float north, east, down;
};

/** From x forward, y left, z up, as in Gazebo and ROS */
constexpr Frd from_flu(float x, float y, float z) { return {x, -y, -z}; }

/** From x east, y north, z up, as in Gazebo and ROS */
constexpr Ned from_enu(float x, float y, float z) { return {y, x, -z}; }

enum class Status : px4_sitl_status_t {
	Ok = PX4_SITL_OK,
	Argument = PX4_SITL_ERROR_ARGUMENT,
	System = PX4_SITL_ERROR_SYSTEM,
	Startup = PX4_SITL_ERROR_STARTUP,
	Timeout = PX4_SITL_ERROR_TIMEOUT,
	Ended = PX4_SITL_ERROR_ENDED,
	NotFound = PX4_SITL_ERROR_NOT_FOUND,
	Definition = PX4_SITL_ERROR_DEFINITION,
	Busy = PX4_SITL_ERROR_BUSY,
};

struct Error {
	Status status{Status::Ok};
	std::string text{}; ///< the reason, for people
};

/** A value or the reason why there is none. As std::expected of C++23 */
template<typename T>
class [[nodiscard]] Result
{
public:
	Result(T value) : _value(std::move(value)) {}
	Result(Error error) : _error(std::move(error)) {}

	explicit operator bool() const { return _value.has_value(); }
	bool has_value() const { return _value.has_value(); }
	const Error &error() const { return _error; }

	T &operator*()& { return *_value; }
	T &&operator*()&& { return *std::move(_value); }
	T *operator->() { return &*_value; }
	const T *operator->() const { return &*_value; }

	/** The value. Without one the program ends with the reason: as an exception, or as abort() where those are switched off */
	T value() && {
		if (!_value)
		{
#if defined(__cpp_exceptions) || defined(_CPPUNWIND)
			throw std::runtime_error("PX4 SITL: " + _error.text);
#else
			std::fprintf(stderr, "PX4 SITL: %s\n", _error.text.c_str());
			std::abort();
#endif
		}

		return *std::move(_value);
	}

private:
	std::optional<T> _value{};
	Error _error{};
};

/** Success or the reason of a failure */
template<>
class [[nodiscard]] Result<void>
{
public:
	Result() = default;
	Result(Error error) : _error(std::move(error)) {}

	explicit operator bool() const { return _error.status == Status::Ok; }
	const Error &error() const { return _error; }
	void value() const { if (!*this) { (void)Result<int> {_error}.value(); } }

private:
	Error _error{};
};

/** What the sensors measure at one moment. The IMU is needed in every step, the others when they have a new value */
struct Sensors {
	struct Imu {
		Frd accel_m_s2; ///< without gravity as an accelerometer: 0, 0, -9.81 when the vehicle stands level
		Frd gyro_rad_s;
	};

	struct Baro {
		float pressure_pa; ///< 101325 at sea level
		float temperature_celsius;
	};

	struct Gnss {
		double latitude_deg;
		double longitude_deg;
		double altitude_msl_m;
		Ned velocity_m_s;
		float eph_m{0.3f}; ///< expected error, horizontal
		float epv_m{0.4f}; ///< expected error, vertical
		unsigned satellites{12};
	};

	Sensors(Time step_time, const Imu &step_imu) : time(step_time), imu(step_imu) {}

	Time time; ///< simulated time after the step
	Imu imu;
	std::optional<Frd> mag_gauss{};
	std::optional<Baro> baro{};
	std::optional<float> differential_pressure_pa{};
	std::optional<Gnss> gnss{};
};

/** What PX4 wants from the actuators after a step */
struct Outputs {
	Time time{};
	bool armed{false};
	std::array<float, 16> actuator{}; ///< in the order of PWM_MAIN_FUNC1 to 16. Motors 0 to 1, servos and reversible motors -1 to 1
};

namespace detail
{
/** Shared by Sitl and everything that comes from it, so that they can go in any order. PX4 itself ends with Sitl. */
using Handle = std::shared_ptr<px4_sitl_t>;

inline Error last_error(const Handle &sitl, px4_sitl_status_t status)
{
	// The text in the object belongs to the thread that uses it at this moment
	return {static_cast<Status>(status), status == PX4_SITL_ERROR_BUSY ? "another thread uses this PX4" : px4_sitl_error(sitl.get())};
}
}

/** A topic that comes out of PX4. The same members as uORB::SubscriptionData in PX4 */
template<typename Message>
class Subscription
{
public:
	Subscription() = default;

	/** Take the next message that has arrived with a step, the oldest first. @return false if there is none */
	bool update() { return _sitl && px4_sitl_read(_sitl.get(), _id, &_message, sizeof(_message)) == PX4_SITL_OK; }

	/** The last message, all zero if none has arrived. timestamp tells how old it is */
	const Message &get() const { return _message; }
	const Message *operator->() const { return &_message; }

private:
	friend class Sitl;
	Subscription(detail::Handle sitl, uint32_t id) : _sitl(std::move(sitl)), _id(id) {}

	detail::Handle _sitl{};
	uint32_t _id{0};
	Message _message{};
};

/** A topic that goes into PX4. As uORB::Publication in PX4 */
template<typename Message>
class Publication
{
public:
	Publication() = default;

	/** PX4 gets the message at the beginning of the next step. A timestamp of 0 means the time of that step */
	Result<void> publish(const Message &message)
	{
		const px4_sitl_status_t status = px4_sitl_publish(_sitl.get(), _id, &message, sizeof(message));
		return status == PX4_SITL_OK ? Result<void> {} : detail::last_error(_sitl, status);
	}

private:
	friend class Sitl;
	Publication(detail::Handle sitl, uint32_t id) : _sitl(std::move(sitl)), _id(id) {}

	detail::Handle _sitl{};
	uint32_t _id{0};
};

/** Something that PX4 was asked for. The answer comes with one of the next steps */
class Request
{
public:
	Request() = default;

	/** PX4_SITL_PENDING until there is an answer. Then vehicle_command_ack.result, or the return value of a shell command */
	int result() const
	{
		int32_t result = PX4_SITL_PENDING;
		return px4_sitl_result(_sitl.get(), _id, &result, nullptr) == PX4_SITL_OK ? result : int{PX4_SITL_FAILED};
	}

	bool is_pending() const { const int now = result(); return now == PX4_SITL_PENDING || now == PX4_SITL_IN_PROGRESS; }
	bool is_accepted() const { return result() == PX4_SITL_ACCEPTED; }

	/** What a shell command has printed, when it has ended */
	std::string text() const
	{
		const char *text = "";
		(void)px4_sitl_result(_sitl.get(), _id, nullptr, &text);
		return text;
	}

private:
	friend class Sitl;
	Request(detail::Handle sitl, uint32_t id) : _sitl(std::move(sitl)), _id(id) {}

	detail::Handle _sitl{};
	uint32_t _id{0};
};

/**
 * One PX4. The object owns it: PX4 starts with start() and ends with the destructor. It
 * can be moved, not copied. One thread at a time uses it, others get Status::Busy.
 */
class Sitl
{
public:
	enum class Where : uint32_t {
		Process = PX4_SITL_PROCESS, ///< a process of its own, which this object starts and ends
		ThisProcess = PX4_SITL_THIS_PROCESS, ///< a library in this process
		Attach = PX4_SITL_ATTACH, ///< somebody else starts it
	};

	struct Options {
		std::string model{}; ///< as PX4_SIM_MODEL: "none_iris" flies in the program, "sihsim_quadx" in PX4's own simulator
		std::string work_dir{}; ///< for parameters, missions and logs of this vehicle
		unsigned instance{0}; ///< as px4 -i, another one for each vehicle that runs at the same time
		std::string px4_dir{}; ///< the build folder of PX4. Empty: where the library is
		std::vector<std::string> environment{}; ///< more variables for the startup script, NAME=value
		Where where{Where::Process};
		bool network{false}; ///< open the usual ports of px4 for QGroundControl, MAVSDK and ROS 2
		std::chrono::milliseconds timeout{30000}; ///< for the start and for each step, on the clock of the computer
		std::string address{}; ///< of the connection, for Where::Attach
	};

	/** Boot PX4. Its time stands still until the first step */
	static Result<Sitl> start(const Options &options)
	{
		std::vector<const char *> environment;

		for (const std::string &variable : options.environment) {
			environment.push_back(variable.c_str());
		}

		environment.push_back(nullptr);

		px4_sitl_options_t c{};
		c.struct_size = sizeof(c);
		c.instance = options.instance;
		c.model = options.model.c_str();
		c.work_dir = options.work_dir.c_str();
		c.px4_dir = options.px4_dir.empty() ? nullptr : options.px4_dir.c_str();
		c.environment = environment.data();
		c.where = static_cast<uint32_t>(options.where);
		c.network = options.network ? 1 : 0;
		c.timeout_ms = static_cast<uint32_t>(options.timeout.count());
		c.address = options.address.empty() ? nullptr : options.address.c_str();

		px4_sitl_t *created = nullptr;
		const px4_sitl_status_t status = px4_sitl_start(&c, &created);
		detail::Handle sitl{created, px4_sitl_free};

		if (status != PX4_SITL_OK) {
			return detail::last_error(sitl, status);
		}

		return Sitl{std::move(sitl)};
	}

	Sitl(Sitl &&) noexcept = default;
	Sitl &operator=(Sitl &&other) noexcept
	{
		if (this != &other) {
			end();
			_sitl = std::move(other._sitl);
			_time = other._time;
		}

		return *this;
	}

	~Sitl() { end(); }

	/** End PX4 and learn whether it ended well. The destructor does the same without an answer */
	Result<void> stop() { return check(px4_sitl_stop(_sitl.get())); }

	/** One step with the physics in the program */
	Result<Outputs> step(const Sensors &sensors)
	{
		Result<void> begun = begin_step(sensors);
		return begun ? end_step() : Result<Outputs> {begun.error()};
	}

	/** One step of PX4's own simulator */
	Result<Outputs> step()
	{
		Result<void> begun = begin_step();
		return begun ? end_step() : Result<Outputs> {begun.error()};
	}

	/** The first half of step(). Several vehicles compute at the same time if all begin before the first one ends */
	Result<void> begin_step(const Sensors &sensors)
	{
		px4_sitl_sensors_t c{};
		c.struct_size = sizeof(c);
		c.updated = PX4_SITL_IMU;
		c.time_us = static_cast<uint64_t>(sensors.time.time_since_epoch().count());
		copy(sensors.imu.accel_m_s2, c.accel_m_s2);
		copy(sensors.imu.gyro_rad_s, c.gyro_rad_s);

		if (sensors.mag_gauss) {
			c.updated |= PX4_SITL_MAG;
			copy(*sensors.mag_gauss, c.mag_gauss);
		}

		if (sensors.baro) {
			c.updated |= PX4_SITL_BARO;
			c.baro_pressure_pa = sensors.baro->pressure_pa;
			c.baro_temperature_celsius = sensors.baro->temperature_celsius;
		}

		if (sensors.differential_pressure_pa) {
			c.updated |= PX4_SITL_AIRSPEED;
			c.differential_pressure_pa = *sensors.differential_pressure_pa;
		}

		if (sensors.gnss) {
			c.updated |= PX4_SITL_GNSS;
			c.latitude_deg = sensors.gnss->latitude_deg;
			c.longitude_deg = sensors.gnss->longitude_deg;
			c.altitude_msl_m = sensors.gnss->altitude_msl_m;
			c.velocity_ned_m_s[0] = sensors.gnss->velocity_m_s.north;
			c.velocity_ned_m_s[1] = sensors.gnss->velocity_m_s.east;
			c.velocity_ned_m_s[2] = sensors.gnss->velocity_m_s.down;
			c.eph_m = sensors.gnss->eph_m;
			c.epv_m = sensors.gnss->epv_m;
			c.satellites = sensors.gnss->satellites;
		}

		return check(px4_sitl_step_begin(_sitl.get(), &c, 1));
	}

	Result<void> begin_step() { return check(px4_sitl_step_begin(_sitl.get(), nullptr, 0)); }

	/** The second half of step(). After Status::Timeout call it again */
	Result<Outputs> end_step()
	{
		px4_sitl_outputs_t c{};
		c.struct_size = sizeof(c);
		const px4_sitl_status_t status = px4_sitl_step_end(_sitl.get(), &c);

		if (status != PX4_SITL_OK) {
			return detail::last_error(_sitl, status);
		}

		Outputs outputs;
		outputs.time = from_timestamp(c.time_us);
		outputs.armed = c.armed != 0;
		std::copy(std::begin(c.actuator), std::end(c.actuator), outputs.actuator.begin());
		_time = outputs.time;
		return outputs;
	}

	/** Simulated time after the last step */
	Time time() const { return _time; }

	template<typename Message>
	Result<Subscription<Message>> subscribe(const Topic<Message> &topic, unsigned instance = 0)
	{
		uint32_t id = 0;
		const px4_sitl_status_t status = px4_sitl_subscribe(_sitl.get(), &topic, instance, &id);

		if (status != PX4_SITL_OK) {
			return detail::last_error(_sitl, status);
		}

		return Subscription<Message> {_sitl, id};
	}

	template<typename Message>
	Result<Publication<Message>> advertise(const Topic<Message> &topic, unsigned instance = 0)
	{
		uint32_t id = 0;
		const px4_sitl_status_t status = px4_sitl_advertise(_sitl.get(), &topic, instance, &id);

		if (status != PX4_SITL_OK) {
			return detail::last_error(_sitl, status);
		}

		return Publication<Message> {_sitl, id};
	}

	/** The parameters of PX4 are in px4/parameters.hpp, with type, unit and range */
	Result<float> get(const Parameter<float> &parameter)
	{
		px4_sitl_value_t value{};
		Result<void> done = get(parameter.name, 1, value);
		return done ? Result<float> {value.value.as_float} : Result<float> {done.error()};
	}

	Result<int32_t> get(const Parameter<int32_t> &parameter)
	{
		px4_sitl_value_t value{};
		Result<void> done = get(parameter.name, 0, value);
		return done ? Result<int32_t> {value.value.as_int} : Result<int32_t> {done.error()};
	}

	Result<void> set(const Parameter<float> &parameter, float new_value)
	{
		px4_sitl_value_t value{1, {}};
		value.value.as_float = new_value;
		return check(px4_sitl_set_parameter(_sitl.get(), parameter.name, &value));
	}

	Result<void> set(const Parameter<int32_t> &parameter, int32_t new_value)
	{
		px4_sitl_value_t value{0, {}};
		value.value.as_int = new_value;
		return check(px4_sitl_set_parameter(_sitl.get(), parameter.name, &value));
	}

	/** This would lose what is behind the point */
	Result<void> set(const Parameter<int32_t> &parameter, float new_value) = delete;
	Result<void> set(const Parameter<int32_t> &parameter, double new_value) = delete;

	/** A vehicle_command. The constants vehicle_command_s::VEHICLE_CMD_* say what the parameters mean */
	Result<Request> command(uint32_t command, double param1 = NAN, double param2 = NAN, double param3 = NAN,
				double param4 = NAN, double param5 = NAN, double param6 = NAN, double param7 = NAN)
	{
		const double parameters[7] {param1, param2, param3, param4, param5, param6, param7};
		uint32_t id = 0;
		const px4_sitl_status_t status = px4_sitl_command(_sitl.get(), command, parameters, &id);
		return request(status, id);
	}

	Result<Request> arm() { return command(vehicle_command_s::VEHICLE_CMD_COMPONENT_ARM_DISARM, vehicle_command_s::ARMING_ACTION_ARM, 0.); }
	Result<Request> disarm() { return command(vehicle_command_s::VEHICLE_CMD_COMPONENT_ARM_DISARM, vehicle_command_s::ARMING_ACTION_DISARM, 0.); }
	Result<Request> land() { return command(vehicle_command_s::VEHICLE_CMD_NAV_LAND); }

	/** @param state such as vehicle_status_s::NAVIGATION_STATE_AUTO_LOITER */
	Result<Request> set_mode(uint8_t state) { return command(vehicle_command_s::VEHICLE_CMD_SET_NAV_STATE, state); }

	/** Change to the takeoff mode and arm. The vehicle climbs to MIS_TAKEOFF_ALT above the ground */
	Result<Request> takeoff()
	{
		uint32_t id = 0;
		const px4_sitl_status_t status = px4_sitl_takeoff(_sitl.get(), &id);
		return request(status, id);
	}

	/** A line for the shell of PX4, such as "ekf2 status" */
	Result<Request> shell(const std::string &line)
	{
		uint32_t id = 0;
		const px4_sitl_status_t status = px4_sitl_shell(_sitl.get(), line.c_str(), &id);
		return request(status, id);
	}

	/** What PX4 has printed since the last call, whole lines */
	std::string log()
	{
		const char *text = "";
		(void)px4_sitl_log(_sitl.get(), &text);
		return text;
	}

private:
	explicit Sitl(detail::Handle sitl) : _sitl(std::move(sitl)) {}

	void end() { if (_sitl) { (void)px4_sitl_stop(_sitl.get()); } }

	static void copy(const Frd &from, float (&to)[3]) { to[0] = from.forward; to[1] = from.right; to[2] = from.down; }

	Result<void> check(px4_sitl_status_t status) const
	{
		return status == PX4_SITL_OK ? Result<void> {} : detail::last_error(_sitl, status);
	}

	Result<Request> request(px4_sitl_status_t status, uint32_t id) const
	{
		return status == PX4_SITL_OK ? Result<Request> {Request{_sitl, id}} : Result<Request> {detail::last_error(_sitl, status)};
	}

	Result<void> get(const char *name, uint32_t is_float, px4_sitl_value_t &value) const
	{
		Result<void> done = check(px4_sitl_get_parameter(_sitl.get(), name, &value));

		if (done && value.is_float != is_float) {
			return Error{Status::Definition, std::string{name} + " has another type in this PX4"};
		}

		return done;
	}

	detail::Handle _sitl{};
	Time _time{};
};

} // namespace px4
