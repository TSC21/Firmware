/**
 * @file px4_sitl.hpp
 *
 * PX4 SITL as an object of a simulation program.
 *
 *     px4_sitl::Vehicle vehicle;
 *     vehicle.start(config);                    // PX4 boots, simulated time stands still
 *     vehicle.step(sensors, actuators);         // one step of the simulation, as often as needed
 *     vehicle.run("commander takeoff");         // everything that can be typed at PX4's prompt
 *     vehicle.stop();                           // or the destructor
 *
 * Each Vehicle owns one px4, the normal program, in a process of its own. Start as many as you like, as often as
 * you like. When this program ends, for whatever reason, its vehicles end too. When a px4 crashes, step() says so
 * and this program goes on.
 *
 * Time: only step() moves simulated time. Between two steps px4 stands still, for as long as you like.
 * Threads: one thread at a time for each vehicle, any thread. No function of yours is called from another thread.
 * Units: SI, in the name if there is a doubt. Frames: FRD is the body (x forward, y right, z down), NED the world
 * (x north, y east, z down).
 *
 * C++17, no exceptions, no headers of PX4 or of the operating system.
 */
#pragma once

#include <array>
#include <cstdint>
#include <memory>
#include <optional>
#include <string>
#include <vector>

namespace px4_sitl
{

enum class Error {
	None,
	Argument, ///< a value that cannot be, for example time that goes back
	System,   ///< the operating system refuses something: a file, a process
	Startup,  ///< px4's startup script failed, the log says why
	Timeout,  ///< not ready in time. The vehicle stays valid
	Ended     ///< px4 has ended. exit_status() says how
};

struct [[nodiscard]] Result {
	Error error{Error::None};
	std::string text{}; ///< for people

	explicit operator bool() const { return error == Error::None; }
};

struct Config {
	std::string px4;    ///< the program: .../bin/px4, px4.exe, or libpx4.so of an Android app
	std::string etc;    ///< PX4's folder with startup scripts and airframes, next to bin
	std::string folder; ///< parameters, logs and missions of this vehicle. Created if missing. One vehicle at a time
	std::string model{"none_iris"}; ///< the airframe, as PX4_SIM_MODEL

	int instance{0};    ///< as px4 -i: MAVLink system ID and UDP ports count up from it
	bool network{true}; ///< MAVLink and uXRCE-DDS on the usual ports, for QGroundControl, MAVSDK and ROS 2

	std::vector<std::string> environment{}; ///< more for the startup script, such as "PX4_PARAM_MIS_TAKEOFF_ALT=10"

	/**
	 * Only for systems without processes, such as iOS: px4 is a library (libpx4_main) and runs on threads of this program.
	 * There can be one, once. It changes the folder, the signals and the output of this program, and its crash is that of
	 * this program.
	 */
	bool in_this_process{false};

	int timeout_ms{30000}; ///< for start() and step(), on the clock of the wall. -1: none, for a debugger in px4
};

using Vector3 = std::array<float, 3>;

struct Gnss {
	double latitude_deg{};
	double longitude_deg{};
	double altitude_m{};   ///< above mean sea level
	Vector3 velocity_ned_m_s{};
	float horizontal_accuracy_m{0.3f};
	float vertical_accuracy_m{0.4f};
	uint8_t satellites{12};
	uint8_t fix{3};        ///< 3: position in three dimensions
};

/** What the vehicle measures in one step. PX4 takes a sensor whose values never change for a broken one: add noise. */
struct Sensors {
	uint64_t time_us{};    ///< simulated time, not 0, larger than in the step before. PX4 expects 250 steps per second
	Vector3 acceleration_frd_m_s2{};      ///< specific force: (0, 0, -9.81) on level ground
	Vector3 angular_velocity_frd_rad_s{};
	std::optional<Vector3> magnetic_field_frd_gauss{};
	std::optional<float> pressure_pa{};
	std::optional<float> differential_pressure_pa{};
	float temperature_c{20.f};
	std::optional<Gnss> gnss{};           ///< usually 5 to 10 times per second
};

/** What the vehicle has to do. It belongs to the step whose sensors went in: every controller has run. */
struct Actuators {
	uint64_t time_us{};
	bool armed{false};
	std::array<float, 16> controls{}; ///< in the order of the airframe's outputs. Motors 0 to 1, servos -1 to 1
};

/** A command that runs in px4. Most need simulated time, so go on with the steps until it has ended. */
class Command
{
public:
	Command();
	~Command(); ///< px4 cancels a command that nobody waits for
	Command(Command &&) noexcept;
	Command &operator=(Command &&) noexcept;

	bool ended();               ///< does not wait
	int exit_code() const;      ///< 0: success. -1: not ended, or lost
	const std::string &output() const;

private:
	friend class Vehicle;
	struct Connection;
	std::unique_ptr<Connection> _connection;
};

struct ExitStatus {
	bool running{false};
	int code{0};     ///< of a px4 that has ended by itself
	int signal{0};   ///< that has ended it (11: invalid memory), or the exception code on Windows
};

class Vehicle
{
public:
	Vehicle();
	~Vehicle(); ///< stop()
	Vehicle(Vehicle &&) noexcept;
	Vehicle &operator=(Vehicle &&) noexcept;

	/** Boot PX4. Returns when its startup script has ended. Simulated time stands still until the first step. */
	Result start(const Config &config);

	/** One step: returns when PX4 has finished it. */
	Result step(const Sensors &sensors, Actuators &actuators);

	/** The two halves of step(). Several vehicles compute at the same time if all begin before the first one finishes. */
	Result begin_step(const Sensors &sensors);
	Result finish_step(Actuators &actuators);

	/**
	 * Any topic inside of PX4, with PX4's own struct, for example from <uORB/topics/vehicle_local_position.h>. step() brings
	 * the value up to date: it is that of the end of the step. All zero until PX4 has published the topic.
	 *
	 *     auto position = vehicle.subscribe<vehicle_local_position_s>("vehicle_local_position");
	 *     vehicle.step(sensors, actuators);
	 *     printf("%.1f m\n", -position->z);
	 *
	 * The struct has to be that of the same version of PX4: step() fails if the topic is unknown or has another size.
	 */
	template<typename Topic>
	std::shared_ptr<const Topic> subscribe(const std::string &name, int topic_instance = 0)
	{
		const std::shared_ptr<Topic> value = std::make_shared<Topic>();
		subscribe(name, topic_instance, value, sizeof(Topic));
		return value;
	}

	/** Publish a topic at the beginning of the next step. A timestamp of 0 stands for the time of that. */
	template<typename Topic>
	void publish(const std::string &name, const Topic &value) { publish(name, &value, sizeof(Topic)); }

	/** Run a command as at PX4's prompt: "commander takeoff", "param set MPC_XY_VEL_MAX 5", "listener vehicle_status". */
	Command run(const std::string &line);
	/** The same for a px4 that somebody else has started: folder is its PX4_RUNTIME_DIR, or /tmp */
	static Command run_at(const std::string &folder, int instance, const std::string &line);

	ExitStatus exit_status();
	int process_id() const; ///< for a debugger or a profiler

	/** End px4: a crash, a hang and a normal end leave nothing behind. */
	void stop();

private:
	void subscribe(const std::string &name, int topic_instance, std::shared_ptr<void> value, size_t size);
	void publish(const std::string &name, const void *value, size_t size);

	struct Implementation;
	std::unique_ptr<Implementation> _implementation;
};

} // namespace px4_sitl
