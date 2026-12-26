/**
 * @file autopilot.hpp
 *
 * PX4 SITL as an object of a simulation program.
 *
 *     px4::sitl::Autopilot autopilot;
 *     autopilot.start(config);                 // boots PX4, simulated time stands at 0
 *     autopilot.step(time, sensors);           // PX4 works up to `time` and stops again
 *     vehicle.apply(autopilot.actuators());    // the answer to these sensors
 *
 * The program owns the world: vehicle, sensors, environment, time. PX4 is the
 * autopilot in it and sees nothing but what the program hands over.
 *
 * Units: SI. Angles in rad, only latitude and longitude in deg.
 * Frames: body FRD (x forward, y right, z down), world NED (x north, y east, z down).
 * Time: `Time` is simulated time, microseconds since the start of the autopilot,
 * the same number as hrt_absolute_time() in PX4 and in its log. Timeouts are
 * wall time and have the type std::chrono::milliseconds.
 *
 * Threads: one thread at a time for each object. Different objects are
 * independent. The library has no threads and no global state, and it calls
 * back only from inside of the calls in this header.
 *
 * Errors: a function that can fail returns a Status. No exceptions.
 */

#pragma once

#include <array>
#include <chrono>
#include <cstdint>
#include <filesystem>
#include <functional>
#include <memory>
#include <optional>
#include <string>
#include <string_view>
#include <utility>
#include <variant>
#include <vector>

namespace px4::sitl
{

using Time = std::chrono::duration<std::int64_t, std::micro>;

struct Vector3 {
	float x{0.f};
	float y{0.f};
	float z{0.f};
};

/** Turns a vector from the body frame into the world frame */
struct Quaternion {
	float w{1.f};
	float x{0.f};
	float y{0.f};
	float z{0.f};
};

struct GeoPoint {
	double latitude{0.};  ///< [deg] WGS84
	double longitude{0.}; ///< [deg] WGS84
	double altitude{0.};  ///< [m] above mean sea level
};

// ---------------------------------------------------------------- what goes in

struct Imu {
	Vector3 acceleration;     ///< [m/s^2] body. What an accelerometer measures: {0, 0, -9.81} at rest
	Vector3 angular_velocity; ///< [rad/s] body
};

struct Magnetometer {
	Vector3 field; ///< [T] body. About 5e-5 on Earth
};

struct Barometer {
	float pressure{101325.f};  ///< [Pa]
	float temperature{15.f};   ///< [deg C]
};

struct Airspeed {
	float differential_pressure{0.f}; ///< [Pa]
};

struct Gnss {
	GeoPoint position;
	Vector3 velocity;                  ///< [m/s] world
	float horizontal_accuracy{0.5f};   ///< [m]
	float vertical_accuracy{0.8f};     ///< [m]
	int satellites{12};                ///< below 6 PX4 does not fly with it
};

struct DistanceSensor {
	float distance{0.f};      ///< [m] along the axis of the sensor, which looks down
	float min_distance{0.1f}; ///< [m]
	float max_distance{50.f}; ///< [m]
};

/** The sticks of a pilot, -1 to 1. Throttle is -1 at the bottom */
struct Sticks {
	float roll{0.f};
	float pitch{0.f}; ///< positive: nose down, fly forward
	float yaw{0.f};
	float throttle{0.f};
};

/**
 * The samples that arrive at PX4 in one step. The IMU has one in every step,
 * the others only when they have a new one: this is how sensors with different
 * rates are mixed. A sensor with a delay hands its sample over later; for GNSS
 * the parameter SENS_GNSS0_DELAY [ms] tells PX4 how much later.
 *
 * Add noise. PX4 takes a sensor that never changes for a broken one.
 */
struct Sensors {
	Imu imu;
	std::optional<Magnetometer> magnetometer; ///< 10 Hz or more
	std::optional<Barometer> barometer;       ///< 10 Hz or more
	std::optional<Airspeed> airspeed;
	std::optional<Gnss> gnss;                 ///< 5 Hz or more
	std::optional<DistanceSensor> distance;
	std::optional<Sticks> sticks;
};

// --------------------------------------------------------------- what comes out

struct Actuators {
	Time time{0};                   ///< the step that they answer
	bool armed{false};
	std::array<float, 16> output{}; ///< motors 0 to 1, servos -1 to 1, as the airframe numbers them. 0 when disarmed
};

enum class Mode {
	manual, altitude, position, mission, hold, return_to_launch, acro, offboard, stabilized, takeoff, land, other
};

/** What PX4 believes. The truth about the vehicle is in the simulation program */
struct State {
	Time time{0};
	bool ready_to_arm{false};  ///< PX4 accepts arm() and takeoff()
	bool armed{false};
	bool landed{true};
	bool failsafe{false};
	Mode mode{Mode::other};
	Quaternion attitude;
	Vector3 position;          ///< [m] world, from the place where the estimator started
	Vector3 velocity;          ///< [m/s] world
	float battery{1.f};        ///< 0 to 1
};

// -------------------------------------------------------------------- commands

/** A command of MAVLink (MAV_CMD). The functions below make the usual ones */
struct Command {
	std::uint16_t id{0};
	std::array<double, 7> params{}; ///< NaN: PX4 decides
};

Command arm();
Command disarm();
Command takeoff();                         ///< arms as well, climbs to MIS_TAKEOFF_ALT above the ground
Command land();
Command return_to_launch();
Command go_to(const GeoPoint &point);
Command set_mode(Mode mode);
Command fail_motor(int motor);             ///< the motor stops, counted from 1
Command restore_motor(int motor);

/** What PX4 says to a command, some steps after it */
struct Answer {
	std::uint16_t command{0}; ///< Command::id
	bool accepted{false};
};

// ---------------------------------------------------------------------- errors

enum class Error {
	none,
	invalid_argument, ///< the call makes no sense, nothing has happened
	not_running,      ///< not started, or stopped
	start_failed,     ///< PX4 did not boot. The text has the last lines of its output
	timeout,          ///< PX4 has not answered in time. The step can be finished later
	ended,            ///< PX4 is gone: it crashed or shut itself down. The text says which. start() is possible
};

class [[nodiscard]] Status
{
public:
	Status() = default;
	Status(Error error, std::string text) : _error(error), _text(std::move(text)) {}

	explicit operator bool() const { return _error == Error::none; }
	Error error() const { return _error; }
	const std::string &text() const { return _text; }

private:
	Error _error{Error::none};
	std::string _text;
};

// --------------------------------------------------------------------- the rest

using ParameterValue = std::variant<std::int32_t, float>;

/** How the program gets its PX4. Everything else in this header is the same for all of them */
enum class Run {
	process, ///< a px4 of its own for each autopilot. A crash of PX4 is an Error, not the end of the program
	library, ///< in this process, once in its life: for systems where a program cannot start another one
	attach,  ///< somebody else starts px4 and connects it: a debugger, a container, an Android service
};

struct Config {
	Run run{Run::process};
	std::filesystem::path px4;         ///< the px4 program
	std::filesystem::path etc;         ///< PX4's etc folder. Empty: next to the program, as the build makes it
	std::filesystem::path work_folder; ///< parameters, logs, missions. Empty: a temporary one for this start
	std::string airframe{"none_iris"}; ///< as PX4_SIM_MODEL: a name in etc/init.d-posix/airframes
	std::vector<std::pair<std::string, ParameterValue>> parameters; ///< on top of the airframe's

	int port{0};                       ///< Run::attach: px4 comes to this TCP port of this computer (PX4_SIM_STEP_PORT)
	int descriptor{-1};                ///< Run::attach: or it has the other end of this socket (PX4_SIM_STEP_FD)

	/**
	 * PX4's threads run one at a time, in an order that this number selects.
	 * The same number and the same input give the same flight, to the last bit
	 * on the same type of processor. Another number finds out whether something
	 * depends on the order.
	 */
	int thread_order{0};

	bool network{false};               ///< open the MAVLink and ROS 2 ports, for QGroundControl and others
	int instance{0};                   ///< as px4 -i, for these ports and the MAVLink system id

	std::chrono::milliseconds timeout{30'000}; ///< for each call, in wall time
	std::function<void(std::string_view line)> log; ///< what PX4 prints. Called from inside of the calls below
};

struct ShellResult {
	int code{-1};
	std::string output;
};

/** A uORB topic: its number, hash and size in the PX4 that the program was built with */
struct Topic {
	std::uint16_t id;
	std::uint32_t hash;
	std::uint16_t size;
};

/** One PX4 */
class Autopilot
{
public:
	Autopilot();
	~Autopilot(); ///< stops PX4
	Autopilot(Autopilot &&) noexcept;
	Autopilot &operator=(Autopilot &&) noexcept;

	/** Boot PX4. Returns when it is ready for the first step. As often as you like: it starts from scratch */
	Status start(const Config &config);

	/** Save the parameters, close the log, end PX4. Does nothing if it is not running */
	Status stop();

	/**
	 * Move simulated time to `time` and hand over the samples taken then. PX4
	 * does all the work that is due and stands still again: call it at any
	 * speed, and pause as long as you like.
	 *
	 * @param time later than in the last step, but not more than a second.
	 *             PX4 expects 4 ms from step to step; for another rate set
	 *             IMU_INTEG_RATE
	 */
	Status step(Time time, const Sensors &sensors);

	/** For an airframe that brings its own vehicle, PX4's simulator SIH (sihsim_quadx and others) */
	Status step(Time time);

	/**
	 * step() in two halves, for many autopilots on one thread: begin all of
	 * them, then finish all of them, and they work at the same time.
	 */
	Status begin_step(Time time, const Sensors &sensors);
	Status finish_step();

	/** Goes along with the next step. The answer comes with a later one, the reason of a refusal is in the log */
	void send(const Command &command);

	const Actuators &actuators() const;         ///< of the last step
	const State &state() const;                 ///< after the last step
	const std::vector<Answer> &answers() const; ///< that came with the last step

	Status set_parameter(const std::string &name, ParameterValue value);
	std::optional<ParameterValue> parameter(const std::string &name);

	/** Run a line in PX4's shell while time stands still, such as "ekf2 status". For people and tests */
	Status shell(const std::string &line, ShellResult &result);

	/**
	 * Any uORB topic, for programs that are built with the messages of the same
	 * PX4: topics.hpp has the typed form. Topics travel with the steps too.
	 */
	void publish(const Topic &topic, const void *data, int instance = 0);
	void subscribe(const Topic &topic, int instance = 0);

	/** @return the number of updates so far. Copies the last one to `data` if there is one */
	unsigned copy(const Topic &topic, void *data, int instance = 0) const;

private:
	class Implementation;
	std::unique_ptr<Implementation> _implementation;
};

} // namespace px4::sitl
