/**
 * @file px4/sitl.h
 *
 * PX4 SITL as an object in a simulation program: the program starts it, gives it
 * sensor values and time, and gets motors, state and answers back. Programs in C++
 * use px4/sitl.hpp, which is made of this file. This file is for all other
 * languages, and it is the binary interface: it may grow, but what a program was
 * built with keeps working.
 *
 * Where PX4 runs is one line in the options. Nothing else in here depends on it.
 *
 *     px4_sitl_start()                          PX4 boots, its time stands still
 *     px4_sitl_step_begin(), px4_sitl_step_end()   one step of the simulation
 *     px4_sitl_subscribe(), px4_sitl_read()     any uORB topic out of PX4
 *     px4_sitl_advertise(), px4_sitl_publish()  any uORB topic into PX4
 *     px4_sitl_get_parameter(), px4_sitl_set_parameter()
 *     px4_sitl_command(), px4_sitl_takeoff(), px4_sitl_shell()   requests with a result
 *     px4_sitl_stop(), px4_sitl_free()
 *
 * Rules for all functions:
 *  - Time moves only in a step. Everything that the program reads is from the end of
 *    the last step, so all of it belongs together.
 *  - PX4 never calls the program. There is no callback and no thread to think of.
 *  - A px4_sitl_t is used by one thread at a time, whichever it is. A second one at the
 *    same moment gets PX4_SITL_ERROR_BUSY. Different ones are independent.
 *  - A struct begins with its size, so a program and a library of different age work
 *    together. What only one of them knows is zero for the other. New members come at the end.
 *  - Units are in the names. Vectors of the vehicle are FRD (forward, right, down),
 *    vectors of the world NED (north, east, down). Text is UTF-8.
 */

#ifndef PX4_SITL_H
#define PX4_SITL_H

#include <px4/topic.h>

#if defined(_WIN32)
#  if defined(PX4_SITL_BUILD)
#    define PX4_SITL_API __declspec(dllexport)
#  else
#    define PX4_SITL_API __declspec(dllimport)
#  endif
#  define PX4_SITL_CALL __cdecl
#else
#  define PX4_SITL_API __attribute__((visibility("default")))
#  define PX4_SITL_CALL
#endif

#ifdef __cplusplus
extern "C" {
#endif

/** Counts up when functions or members are added. px4_sitl_api_version() tells what the library has. */
#define PX4_SITL_API_VERSION 1

/** One PX4 */
typedef struct px4_sitl px4_sitl_t;

/** Errors are negative. px4_sitl_error() has the reason as text. */
typedef int32_t px4_sitl_status_t;

enum {
	PX4_SITL_OK = 0,
	PX4_SITL_NOTHING_NEW = 1, /**< there is no message that has not been read */
	PX4_SITL_ERROR_ARGUMENT = -1, /**< missing, out of range, or not allowed at this moment */
	PX4_SITL_ERROR_SYSTEM = -2, /**< the operating system refused a file, a process or memory */
	PX4_SITL_ERROR_STARTUP = -3, /**< PX4 did not get through its startup script */
	PX4_SITL_ERROR_TIMEOUT = -4, /**< not finished in time, but still running: call px4_sitl_step_end() again */
	PX4_SITL_ERROR_ENDED = -5, /**< PX4 has ended or crashed. Final */
	PX4_SITL_ERROR_NOT_FOUND = -6, /**< this PX4 has no topic or parameter with that name */
	PX4_SITL_ERROR_DEFINITION = -7, /**< PX4 knows the topic or parameter in another form than the program */
	PX4_SITL_ERROR_BUSY = -8 /**< another thread uses the same px4_sitl_t */
};

/*
 * Life
 */

/** Where PX4 runs */
enum {
	PX4_SITL_PROCESS = 0, /**< in a process of its own that this library starts and ends: any number, and a crash of PX4 is not one of the program */
	PX4_SITL_THIS_PROCESS = 1, /**< as a library in this process, where a program may not start another one */
	PX4_SITL_ATTACH = 2 /**< somebody else starts it, with the address in options.address: a debugger, a container, an Android service */
};

/** Set all of it to zero first, then struct_size, model and work_dir. The rest has defaults. */
typedef struct px4_sitl_options {
	uint32_t struct_size; /**< sizeof(px4_sitl_options_t) */
	uint32_t instance; /**< as px4 -i: vehicles that run at the same time need different numbers */
	const char *model; /**< as PX4_SIM_MODEL: "none_iris" flies in the program, "sihsim_quadx" in PX4's own simulator */
	const char *work_dir; /**< for parameters, missions and logs of this vehicle, created if missing */

	const char *px4_dir; /**< the build folder of PX4 with bin and etc. NULL: where this library is */
	const char *const *environment; /**< more variables for the startup script, NAME=value, the last one is NULL */
	uint32_t where; /**< PX4_SITL_PROCESS and so on */
	uint32_t network; /**< 1: open the usual ports of px4 for QGroundControl, MAVSDK and ROS 2 */
	uint32_t timeout_ms; /**< for the start and for each step, on the clock of the computer. 0: 30 s */
	const char *address; /**< of the connection: "tcp:127.0.0.1:4560", "unix:/path", or "fd:5" for one that is open already. NULL: a free one */
} px4_sitl_options_t;

PX4_SITL_API uint32_t PX4_SITL_CALL px4_sitl_api_version(void);

/**
 * Start PX4 and return when its startup script has ended. Its time stands still until
 * the first step, so every flight begins in the same state.
 *
 * @param sitl gets the object, also after an error, so that px4_sitl_error() can tell the reason. Free it in any case
 */
PX4_SITL_API px4_sitl_status_t PX4_SITL_CALL px4_sitl_start(const px4_sitl_options_t *options, px4_sitl_t **sitl);

/**
 * End PX4: parameters are saved and the log is closed. The object stays, and every
 * function returns PX4_SITL_ERROR_ENDED from here on, so that what refers to it can go in any order.
 */
PX4_SITL_API px4_sitl_status_t PX4_SITL_CALL px4_sitl_stop(px4_sitl_t *sitl);

/** Forget the object, and stop PX4 if it still runs. NULL is allowed. */
PX4_SITL_API void PX4_SITL_CALL px4_sitl_free(px4_sitl_t *sitl);

/** @return why the last function failed, empty if none has. Valid until the next call for this object. Not after PX4_SITL_ERROR_BUSY: then it belongs to the other thread */
PX4_SITL_API const char *PX4_SITL_CALL px4_sitl_error(const px4_sitl_t *sitl);

/*
 * Steps
 */

/** Members of px4_sitl_sensors_t that have a new value */
enum {
	PX4_SITL_IMU = 1, /**< needed in every step */
	PX4_SITL_MAG = 2,
	PX4_SITL_BARO = 4,
	PX4_SITL_AIRSPEED = 8,
	PX4_SITL_GNSS = 16
};

/** What the sensors of the vehicle measure at one moment */
typedef struct px4_sitl_sensors {
	uint32_t struct_size; /**< sizeof(px4_sitl_sensors_t) */
	uint32_t updated; /**< PX4_SITL_IMU | ... */

	uint64_t time_us; /**< simulated time after this step, counted from the start of this PX4. A step has 0.1 to 100 ms */

	float accel_m_s2[3]; /**< FRD, without gravity as an accelerometer: 0, 0, -9.81 when the vehicle stands level */
	float gyro_rad_s[3]; /**< FRD */

	float mag_gauss[3]; /**< FRD */
	float baro_pressure_pa; /**< static pressure: 101325 at sea level */
	float baro_temperature_celsius;
	float differential_pressure_pa; /**< of the airspeed sensor */

	double latitude_deg;
	double longitude_deg;
	double altitude_msl_m;
	float velocity_ned_m_s[3];
	float eph_m; /**< expected error, horizontal */
	float epv_m; /**< expected error, vertical */
	uint32_t satellites; /**< less than 4: no fix */
} px4_sitl_sensors_t;

/** What PX4 wants from the actuators after a step */
typedef struct px4_sitl_outputs {
	uint32_t struct_size; /**< sizeof(px4_sitl_outputs_t) */
	uint32_t armed;
	uint64_t time_us; /**< simulated time of these values */
	float actuator[16]; /**< in the order of PWM_MAIN_FUNC1 to 16. Motors 0 to 1, servos and reversible motors -1 to 1, all 0 while disarmed */
} px4_sitl_outputs_t;

/**
 * Begin a step: hand over the sensors and everything that was published or requested
 * since the last one. Returns at once, so that several vehicles can compute at the same time.
 *
 * @param sensors one for each IMU of the vehicle, the first one leads the time.
 *        NULL and 0 for PX4's own simulator, whose time moves by one interval (4 ms by default)
 */
PX4_SITL_API px4_sitl_status_t PX4_SITL_CALL px4_sitl_step_begin(px4_sitl_t *sitl, const px4_sitl_sensors_t *sensors, uint32_t count);

/**
 * Wait for the end of the step: estimator, controllers and mixer have handled these
 * sensors, and the outputs belong to them.
 *
 * @param outputs struct_size is set, the rest is filled in. NULL if not needed
 */
PX4_SITL_API px4_sitl_status_t PX4_SITL_CALL px4_sitl_step_end(px4_sitl_t *sitl, px4_sitl_outputs_t *outputs);

/*
 * Topics
 *
 * PX4 adds and removes fields of its messages from release to release. A program gets
 * its own fields as long as PX4 still has all of them, and may publish as long as it
 * knows all of PX4's. Otherwise subscribe and advertise fail and say which field it is.
 */

/** @param instance 0, or 1 and more for topics that several sensors publish */
PX4_SITL_API px4_sitl_status_t PX4_SITL_CALL px4_sitl_subscribe(px4_sitl_t *sitl, const px4_topic_t *topic, uint32_t instance,
		uint32_t *subscription);

/** The next message that has arrived with a step, the oldest first, or PX4_SITL_NOTHING_NEW */
PX4_SITL_API px4_sitl_status_t PX4_SITL_CALL px4_sitl_read(px4_sitl_t *sitl, uint32_t subscription, void *message, size_t size);

/** @param instance 0, also next to a publisher in PX4, or the next number that is free */
PX4_SITL_API px4_sitl_status_t PX4_SITL_CALL px4_sitl_advertise(px4_sitl_t *sitl, const px4_topic_t *topic, uint32_t instance,
		uint32_t *publication);

/** PX4 gets the message at the beginning of the next step. timestamp 0 means the time of that step */
PX4_SITL_API px4_sitl_status_t PX4_SITL_CALL px4_sitl_publish(px4_sitl_t *sitl, uint32_t publication, const void *message, size_t size);

/**
 * The fields of a topic in this PX4, in the form of px4_topic.fields. A language that
 * makes its types at run time, such as Python, needs no generated files.
 */
PX4_SITL_API px4_sitl_status_t PX4_SITL_CALL px4_sitl_topic_fields(px4_sitl_t *sitl, const char *name, const char **fields);

/*
 * Parameters. They change at once, also between two steps.
 */

typedef struct px4_sitl_value {
	uint32_t is_float; /**< 1: as_float, 0: as_int */
	union {
		int32_t as_int;
		float as_float;
	} value;
} px4_sitl_value_t;

PX4_SITL_API px4_sitl_status_t PX4_SITL_CALL px4_sitl_get_parameter(px4_sitl_t *sitl, const char *name, px4_sitl_value_t *value);
PX4_SITL_API px4_sitl_status_t PX4_SITL_CALL px4_sitl_set_parameter(px4_sitl_t *sitl, const char *name, const px4_sitl_value_t *value);

/*
 * Requests: PX4 gets them with the next step and answers in one of the following.
 */

/** 0 to 9 is what PX4 has answered, vehicle_command_ack.result */
enum {
	PX4_SITL_ACCEPTED = 0,
	PX4_SITL_TEMPORARILY_REJECTED = 1, /**< not now, such as arming before the estimator is ready */
	PX4_SITL_DENIED = 2,
	PX4_SITL_UNSUPPORTED = 3,
	PX4_SITL_FAILED = 4,
	PX4_SITL_IN_PROGRESS = 5,
	PX4_SITL_CANCELLED = 6,
	PX4_SITL_PENDING = 100 /**< no answer yet */
};

/**
 * Send a vehicle_command, such as VEHICLE_CMD_COMPONENT_ARM_DISARM.
 *
 * @param parameters param1 to param7 of vehicle_command, NAN for what is not set
 */
PX4_SITL_API px4_sitl_status_t PX4_SITL_CALL px4_sitl_command(px4_sitl_t *sitl, uint32_t command, const double parameters[7],
		uint32_t *request);

/** Take off to MIS_TAKEOFF_ALT: change to the takeoff mode, and arm when that is accepted. One request, one result */
PX4_SITL_API px4_sitl_status_t PX4_SITL_CALL px4_sitl_takeoff(px4_sitl_t *sitl, uint32_t *request);

/** Run a line in the shell of PX4, such as "ekf2 status". The result is the return value of the command */
PX4_SITL_API px4_sitl_status_t PX4_SITL_CALL px4_sitl_shell(px4_sitl_t *sitl, const char *line, uint32_t *request);

/**
 * @param result PX4_SITL_PENDING until PX4 has answered. It can change only in a step, for a shell command at any time
 * @param text what a shell command has printed, when it has ended. NULL if not needed. Valid until the next call for this object
 */
PX4_SITL_API px4_sitl_status_t PX4_SITL_CALL px4_sitl_result(px4_sitl_t *sitl, uint32_t request, int32_t *result, const char **text);

/** What PX4 has printed since the last call, whole lines. Valid until the next call for this object. It is also in px4.log in work_dir */
PX4_SITL_API px4_sitl_status_t PX4_SITL_CALL px4_sitl_log(px4_sitl_t *sitl, const char **text);

#ifdef __cplusplus
}
#endif

#endif /* PX4_SITL_H */
