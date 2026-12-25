/* A quadrotor as in airframe 10016 none_iris, taken from platforms/posix/embed/example/host.c (win/embed a750e7b4afd),
 * so that every variant flies the same vehicle. World: north, east, down. Body: forward, right, down. SI units. */
#pragma once
#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#include <mavlink.h>
#pragma GCC diagnostic pop

struct Model {
	static constexpr double LAT = 47.397742, LON = 8.545594, ALT = 488.0;
	static constexpr float DT = 0.004f, G = 9.80665f;
	static constexpr uint64_t START = 1000000, INTERVAL = 4000; // us
	float motor[4] {};
	bool armed{false};
	double height{0.};
	float position[3] {}, velocity[3] {}, attitude[4] {1.f, 0.f, 0.f, 0.f}, rate[3] {}, thrust[4] {};
	unsigned seed{1};

	/* PX4 takes a sensor with constant values for a broken one. Same numbers in every run and on every system */
	float noise(float size) { seed = seed * 1103515245u + 12345u; return size * (static_cast<float>((seed >> 16) & 0x7fff) / 32767.f - 0.5f); }

	size_t sense(uint8_t *buffer, uint64_t step, uint64_t time)
	{
		static const float X[4] = {0.15f, -0.15f, 0.15f, -0.15f}, Y[4] = {0.25f, -0.19f, -0.25f, 0.19f};
		static const float SPIN[4] = {0.05f, 0.05f, -0.05f, -0.05f}, INERTIA[3] = {0.03f, 0.03f, 0.06f}, MASS = 1.5f;
		static const float FIELD[3] = {0.215f, 0.008f, 0.427f}; // gauss
		float force = 0.f, torque[3] = {0}, R[3][3], accel[3] = {0}, mag[3] = {0};
		float *p = position, *v = velocity, *q = attitude, *w = rate;

		for (int i = 0; i < 4; i++) {
			thrust[i] += (motor[i] * MASS * G / 2.f - thrust[i]) * 0.1f; // hovers at half throttle
			force += thrust[i];
			torque[0] -= Y[i] * thrust[i];
			torque[1] += X[i] * thrust[i];
			torque[2] += SPIN[i] * thrust[i];
		}

		const bool on_ground = p[2] >= 0.f && force < MASS * G;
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
		const float correction = 1.5f - 0.5f * (q[0] * q[0] + q[1] * q[1] + q[2] * q[2] + q[3] * q[3]);

		for (int i = 0; i < 4; i++) { q[i] = q[i] * correction + 0.5f * DT * turn[i]; }

		height = -p[2];
		const float pressure = 1013.25f * powf(1.f - 0.0065f * static_cast<float>(ALT + height) / 288.15f, 5.2561f); // hPa
		mavlink_message_t message;
		// One noise value after the other: the order in which arguments are evaluated differs between compilers
		float n[10];
		for (float &value : n) { value = noise(1.f); }
		mavlink_msg_hil_sensor_pack(1, 200, &message, time, accel[0] + 0.1f * n[0], accel[1] + 0.1f * n[1], accel[2] + 0.1f * n[2],
					    w[0] + 0.01f * n[3], w[1] + 0.01f * n[4], w[2] + 0.01f * n[5], mag[0] + 0.002f * n[6], mag[1] + 0.002f * n[7],
					    mag[2] + 0.002f * n[8], pressure + 0.02f * n[9], 0.f, 0.f, 20.f, step % 5 ? 0x3f : 0x1fff, 0);
		size_t size = mavlink_msg_to_send_buffer(buffer, &message);

		if (step % 25 == 0) { // 10 Hz
			mavlink_msg_hil_gps_pack(1, 200, &message, time, 3, static_cast<int32_t>((LAT + p[0] / 111320.) * 1e7),
						 static_cast<int32_t>((LON + p[1] / 75350.) * 1e7), static_cast<int32_t>((ALT + height) * 1e3), 30, 40, UINT16_MAX,
						 static_cast<int16_t>(v[0] * 100.f), static_cast<int16_t>(v[1] * 100.f), static_cast<int16_t>(v[2] * 100.f), UINT16_MAX, 12, 0, 0);
			size += mavlink_msg_to_send_buffer(buffer + size, &message);
		}

		return size;
	}

	void act(const mavlink_hil_actuator_controls_t &controls)
	{
		memcpy(motor, controls.controls, sizeof(motor));
		armed = (controls.mode & MAV_MODE_FLAG_SAFETY_ARMED) != 0;
	}
};
