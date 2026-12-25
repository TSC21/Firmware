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
 * @file host.c
 *
 * PX4 inside this program. It flies with PX4's own simulator SIH and with the
 * vehicle model in this file by turns: take off, hover for five seconds, land.
 *
 *     host ETC_FOLDER WORK_FOLDER [FLIGHTS]      PX4's output is in WORK_FOLDER/px4.log
 */

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <mavlink.h>
#include <px4_embed.h>

static const double LAT = 47.397742, LON = 8.545594, ALT = 488.0; /* deg, deg, m */
static const float DT = 0.004f, G = 9.80665f; /* s for one step, m/s^2 */

/* PX4 takes a sensor with constant values for a broken one */
#define NOISE(size) ((size) * (rand() / (float)RAND_MAX - 0.5f))

/* What the program knows about the vehicle: motors 0 to 1, heights in m */
static struct { float motor[4]; int armed; double height, ground; } state;

static void read_output(const uint8_t *data, size_t size)
{
	mavlink_message_t message;
	mavlink_status_t status = {0};

	for (size_t i = 0; i < size; i++) {
		if (mavlink_parse_char(MAVLINK_COMM_0, data[i], &message, &status)) {
			if (message.msgid == MAVLINK_MSG_ID_HIL_ACTUATOR_CONTROLS) {
				mavlink_hil_actuator_controls_t controls;
				mavlink_msg_hil_actuator_controls_decode(&message, &controls);
				memcpy(state.motor, controls.controls, sizeof(state.motor));
				state.armed = (controls.mode & MAV_MODE_FLAG_SAFETY_ARMED) != 0;

			} else if (message.msgid == MAVLINK_MSG_ID_HIL_STATE_QUATERNION) { /* from SIH only */
				const double altitude = mavlink_msg_hil_state_quaternion_get_alt(&message) * 1e-3;
				state.ground = isnan(state.ground) ? altitude : state.ground;
				state.height = altitude - state.ground;
			}
		}
	}
}

/* A quadrotor as in airframe 10016 none_iris. World: north, east, down. Body: forward, right, down. SI units. */
static struct { float position[3], velocity[3], attitude[4], rate[3], thrust[4]; } model;

static size_t run_model(uint8_t *buffer, uint64_t step)
{
	static const float X[4] = {0.15f, -0.15f, 0.15f, -0.15f}, Y[4] = {0.25f, -0.19f, -0.25f, 0.19f};
	static const float SPIN[4] = {0.05f, 0.05f, -0.05f, -0.05f}, INERTIA[3] = {0.03f, 0.03f, 0.06f}, MASS = 1.5f;
	static const float FIELD[3] = {0.215f, 0.008f, 0.427f}; /* gauss */
	float force = 0.f, torque[3] = {0}, R[3][3], accel[3] = {0}, mag[3] = {0};
	float *p = model.position, *v = model.velocity, *q = model.attitude, *w = model.rate;

	for (int i = 0; i < 4; i++) {
		model.thrust[i] += (state.motor[i] * MASS * G / 2.f - model.thrust[i]) * 0.1f; /* hovers at half throttle */
		force += model.thrust[i];
		torque[0] -= Y[i] * model.thrust[i];
		torque[1] += X[i] * model.thrust[i];
		torque[2] += SPIN[i] * model.thrust[i];
	}

	const int on_ground = p[2] >= 0.f && force < MASS * G;
	mavlink_quaternion_to_dcm(q, R);

	for (int i = 0; i < 3; i++) {
		const float a = on_ground ? 0.f : -R[i][2] * force / MASS - 0.2f * v[i] + (i == 2 ? G : 0.f);
		v[i] = on_ground ? 0.f : v[i] + a * DT;
		p[i] += v[i] * DT;
		w[i] = on_ground ? 0.f : w[i] + (torque[i] / INERTIA[i] - 0.5f * w[i]) * DT;

		for (int body = 0; body < 3; body++) {
			accel[body] += R[i][body] * (a - (i == 2 ? G : 0.f));
			mag[body] += R[i][body] * FIELD[i];
		}
	}

	const float turn[4] = {(-q[1] * w[0] - q[2] * w[1] - q[3] * w[2]), (q[0] * w[0] + q[2] * w[2] - q[3] * w[1]),
			       (q[0] * w[1] - q[1] * w[2] + q[3] * w[0]), (q[0] * w[2] + q[1] * w[1] - q[2] * w[0])
			      };
	const float correction = 1.5f - 0.5f * (q[0] * q[0] + q[1] * q[1] + q[2] * q[2] + q[3] * q[3]); /* keeps the length at 1 */

	for (int i = 0; i < 4; i++) {
		q[i] = q[i] * correction + 0.5f * DT * turn[i];
	}

	state.height = -p[2];

	const uint64_t time = 1000000 + step * 4000; /* us */
	const float pressure = 1013.25f * powf(1.f - 0.0065f * (float)(ALT + state.height) / 288.15f, 5.2561f); /* hPa */
	mavlink_message_t message;
	mavlink_msg_hil_sensor_pack(1, 200, &message, time, accel[0] + NOISE(0.1f), accel[1] + NOISE(0.1f), accel[2] + NOISE(0.1f),
				    w[0] + NOISE(0.01f), w[1] + NOISE(0.01f), w[2] + NOISE(0.01f), mag[0] + NOISE(0.002f), mag[1] + NOISE(0.002f),
				    mag[2] + NOISE(0.002f), pressure + NOISE(0.02f), 0.f, 0.f, 20.f, step % 5 ? 0x3f : 0x1fff, 0);
	size_t size = mavlink_msg_to_send_buffer(buffer, &message);

	if (step % 25 == 0) { /* 10 Hz */
		mavlink_msg_hil_gps_pack(1, 200, &message, time, 3, (int32_t)((LAT + p[0] / 111320.) * 1e7),
					 (int32_t)((LON + p[1] / 75350.) * 1e7), (int32_t)((ALT + state.height) * 1e3), 30, 40, UINT16_MAX,
					 (int16_t)(v[0] * 100.f), (int16_t)(v[1] * 100.f), (int16_t)(v[2] * 100.f), UINT16_MAX, 12, 0, 0);
		size += mavlink_msg_to_send_buffer(buffer + size, &message);
	}

	return size;
}

static int fly(const char *etc_dir, const char *work_dir, int own_model)
{
	const char *environment[] = {own_model ? "PX4_SIM_MODEL=none_iris" : "PX4_SIM_MODEL=sihsim_quadx", NULL};
	px4_embed_config_t config = {.struct_size = sizeof(config), .etc_dir = etc_dir, .work_dir = work_dir, .environment = environment};
	config.network = getenv("NETWORK") != NULL; /* QGroundControl can watch */
	px4_embed_t *vehicle;
	char error[200];
	int result = px4_embed_start(&config, &vehicle, error, sizeof(error));

	if (result != PX4_EMBED_OK) {
		printf("start: %d, %s\n", result, error);
		return 1;
	}

	memset(&state, 0, sizeof(state));
	memset(&model, 0, sizeof(model));
	state.ground = NAN;
	model.attitude[0] = 1.f;
	double top = 0., hover = 0.;
	int landing = 0;
	uint64_t step = 0;

	for (; step < 25000 && result == PX4_EMBED_OK && !(landing && !state.armed); step++) {
		uint8_t input[600], output[512];
		size_t output_size = sizeof(output);
		result = px4_embed_step(vehicle, input, own_model ? run_model(input, step) : 0, output, &output_size);
		read_output(output, output_size);
		top = fmax(top, state.height);
		hover += state.height > 2. ? DT : 0.;

		/* PX4 refuses until its sensors and estimator are ready. Not more often: each takeoff adds its height */
		if (!state.armed && !landing && step % 1250 == 1249) {
			px4_embed_command(vehicle, "commander takeoff", 0, NULL);

		} else if (hover > 5. && !landing) {
			landing = px4_embed_command(vehicle, "commander land", 0, NULL) == PX4_EMBED_ERROR_TIMEOUT; /* as asked, not awaited */
		}
	}

	const int stopped = px4_embed_stop(vehicle);
	const int good = result == PX4_EMBED_OK && stopped == PX4_EMBED_OK && landing && !state.armed
			 && fabs(top - 2.5) < 0.3 && fabs(state.height) < 0.3;
	printf("%s %s: climbed to %.2f m, landed at %.2f m after %.1f s, step %d, stop %d\n", own_model ? "own model" : "SIH      ",
	       good ? "good" : "BAD", top, state.height, step * DT, result, stopped);
	return !good;
}

int main(int argc, char **argv)
{
	int bad = argc < 3;

	for (int i = 0; !bad && i < (argc > 3 ? atoi(argv[3]) : 2); i++) {
		bad = fly(argv[1], argv[2], i % 2);
	}

	return bad;
}
