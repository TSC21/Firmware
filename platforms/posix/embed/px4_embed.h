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
 * @file px4_embed.h
 *
 * PX4 SITL as a library: a simulator, a game engine or a script runs PX4 in
 * its own process and decides when simulated time moves.
 *
 *     px4_embed_start()       boot a vehicle, simulated time stands still
 *     px4_embed_step()        one simulation step, as often as needed
 *     px4_embed_command()     a PX4 shell command, such as "commander takeoff"
 *     px4_embed_stop()        shut the vehicle down
 *
 * Vehicles can be started and stopped as often as needed, and several can run
 * side by side. All functions are plain C and take UTF-8 strings. They may be
 * called from any thread, one at a time for each vehicle.
 *
 * PX4 shares the memory of the program: a crash in PX4 is a crash of the
 * program. Where that is not acceptable, run px4 as a process of its own. It
 * takes the same messages over TCP.
 */

#ifndef PX4_EMBED_H
#define PX4_EMBED_H

#include <stddef.h>
#include <stdint.h>

#if defined(_WIN32)
#  if defined(PX4_EMBED_BUILD)
#    define PX4_EMBED_API __declspec(dllexport)
#  else
#    define PX4_EMBED_API __declspec(dllimport)
#  endif
#  define PX4_EMBED_CALL __cdecl
#else
#  define PX4_EMBED_API __attribute__((visibility("default")))
#  define PX4_EMBED_CALL
#endif

#ifdef __cplusplus
extern "C" {
#endif

/** Changes only when a program that was built against an older header stops working. */
#define PX4_EMBED_ABI 1

/** Results. Every function returns one of them, errors are negative. */
#define PX4_EMBED_OK 0
#define PX4_EMBED_ERROR_ARGUMENT -1 /**< an argument is missing or out of range */
#define PX4_EMBED_ERROR_SYSTEM -2 /**< a file, a thread or memory could not be had */
#define PX4_EMBED_ERROR_STARTUP -3 /**< the startup script failed, the log says why */
#define PX4_EMBED_ERROR_TIMEOUT -4 /**< not finished in time */
#define PX4_EMBED_ERROR_ENDED -5 /**< PX4 or its simulator has ended, for example after the shutdown command */
#define PX4_EMBED_ERROR_BUFFER -6 /**< the output buffer is too small */

/** One vehicle */
typedef struct px4_embed px4_embed_t;

/**
 * Everything PX4 prints, one line at a time, without the newline.
 * Called on PX4's threads: return quickly and do not call px4_embed functions.
 */
typedef void (PX4_EMBED_CALL *px4_embed_log_t)(void *user, const char *line);

/** Set the whole struct to zero, then struct_size, then what you need. */
typedef struct px4_embed_config {
	uint32_t struct_size; /**< sizeof(px4_embed_config_t) */
	uint32_t instance; /**< as px4 -i: vehicles that run side by side need different numbers */

	/** PX4's etc folder: startup scripts and airframes */
	const char *etc_dir;

	/** Folder for parameters, logs and missions of this vehicle. Created if missing. */
	const char *work_dir;

	/**
	 * Variables for the startup script as NAME=value, the last entry is NULL.
	 * The same that px4 reads from the environment: PX4_SIM_MODEL selects the
	 * vehicle, PX4_PARAM_<name> sets a parameter, PX4_HOME_LAT the position.
	 * The environment of the process is not used.
	 *
	 * PX4_EMBED_KEEP_COPY=1 is for debuggers and profilers: every vehicle runs
	 * in a copy of the library, which then stays in work_dir as a file, on
	 * Windows until the next start there.
	 */
	const char *const *environment;

	px4_embed_log_t log; /**< NULL: the lines go to px4.log in work_dir */
	void *log_user; /**< passed on to log */

	uint32_t timeout_ms; /**< for start, step and stop, in wall time. 0: 30 seconds */

	/**
	 * 0: PX4 opens no ports. 1: MAVLink and uXRCE-DDS on the same UDP ports as
	 * px4, counted up by instance, for QGroundControl, MAVSDK and ROS 2.
	 * Whoever can reach them can command the vehicle, but only the program can
	 * end it: PX4 refuses a shutdown over MAVLink.
	 */
	uint32_t network;
} px4_embed_config_t;

/** PX4_EMBED_ABI of the library */
PX4_EMBED_API uint32_t PX4_EMBED_CALL px4_embed_abi(void);

/**
 * Boot a vehicle. Returns when the startup script has ended. Simulated time
 * stands still until the first step.
 *
 * @param vehicle receives the vehicle
 * @param error receives the reason of a failure as text, may be NULL
 */
PX4_EMBED_API int PX4_EMBED_CALL px4_embed_start(const px4_embed_config_t *config, px4_embed_t **vehicle,
		char *error, size_t error_size);

/**
 * Run one simulation step and return when PX4 has finished it: every
 * controller has run and the output belongs to this step.
 *
 * With an external vehicle model (such as PX4_SIM_MODEL=none_iris) the input
 * is what a simulator sends to PX4 over TCP: MAVLink messages, among them one
 * HIL_SENSOR with id 0. Its time_usec is the new simulated time and has to be
 * larger than before. The output is HIL_ACTUATOR_CONTROLS.
 *
 * With PX4's own simulator SIH (such as sihsim_quadx) the input is empty and
 * time moves on by one simulation interval (4 ms by default). The output is
 * HIL_ACTUATOR_CONTROLS and HIL_STATE_QUATERNION, the state of the vehicle.
 *
 * @param output_size in: size of output, 512 is always enough. Out: bytes used
 */
PX4_EMBED_API int PX4_EMBED_CALL px4_embed_step(px4_embed_t *vehicle, const uint8_t *input, size_t input_size,
		uint8_t *output, size_t *output_size);

/*
 * For px4/sitl.h (study): requests and replies of sitl_link.h in place of MAVLink bytes, in two halves
 */
PX4_EMBED_API int PX4_EMBED_CALL px4_embed_begin(px4_embed_t *vehicle, const uint8_t *request, size_t size);
PX4_EMBED_API int PX4_EMBED_CALL px4_embed_end(px4_embed_t *vehicle, uint32_t timeout_ms, const uint8_t **reply, size_t *size);
/**
 * Run a PX4 shell command and wait until it has ended, but not longer than
 * timeout_ms. Many commands need simulated time: PX4_EMBED_ERROR_TIMEOUT
 * means that the command keeps running while you go on with the steps.
 *
 * @param result receives the return value of the command, may be NULL
 */
PX4_EMBED_API int PX4_EMBED_CALL px4_embed_command(px4_embed_t *vehicle, const char *command, uint32_t timeout_ms,
		int *result);

/**
 * Shut the vehicle down: save parameters, close the log, end all threads. Do
 * this before the program ends. macOS keeps the memory of a vehicle until then.
 * The handle is invalid afterwards, whatever the result is.
 * PX4_EMBED_ERROR_TIMEOUT means that a thread did not end; its code then stays
 * loaded and the vehicle's files and ports stay in use.
 */
PX4_EMBED_API int PX4_EMBED_CALL px4_embed_stop(px4_embed_t *vehicle);

#ifdef __cplusplus
}
#endif

#endif /* PX4_EMBED_H */
