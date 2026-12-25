/** The part that a simulation programmer has already: a quadrotor as in PX4's airframe 10016 none_iris, and its sensors.
 *  Physics from platforms/posix/embed/example/host.c (win/embed a750e7b4afd). SI units, NED world, FRD body. */
#pragma once

#include "px4_sitl.hpp"

#include <cmath>

class Quadrotor
{
public:
	static constexpr float DT = 0.004f; // s, 250 steps per second
	static constexpr float G = 9.80665f;

	double height_m() const { return -_position[2]; }

	void move(const px4_sitl::Actuators &actuators)
	{
		static constexpr float X[4] {0.15f, -0.15f, 0.15f, -0.15f}, Y[4] {0.25f, -0.19f, -0.25f, 0.19f}, SPIN[4] {0.05f, 0.05f, -0.05f, -0.05f};
		static constexpr float INERTIA[3] {0.03f, 0.03f, 0.06f};
		float force = 0.f, torque[3] {};

		for (int i = 0; i < 4; i++) {
			_thrust[i] += ((actuators.armed ? actuators.controls[i] : 0.f) * MASS * G / 2.f - _thrust[i]) * 0.1f; // hovers at half throttle
			force += _thrust[i];
			torque[0] -= Y[i] * _thrust[i];
			torque[1] += X[i] * _thrust[i];
			torque[2] += SPIN[i] * _thrust[i];
		}

		const bool on_ground = _position[2] >= 0.f && force < MASS * G;
		const float *q = _q;
		const float to_world[3][3] {
			{1 - 2 * (q[2] * q[2] + q[3] * q[3]), 2 * (q[1] * q[2] - q[0] * q[3]), 2 * (q[1] * q[3] + q[0] * q[2])},
			{2 * (q[1] * q[2] + q[0] * q[3]), 1 - 2 * (q[1] * q[1] + q[3] * q[3]), 2 * (q[2] * q[3] - q[0] * q[1])},
			{2 * (q[1] * q[3] - q[0] * q[2]), 2 * (q[2] * q[3] + q[0] * q[1]), 1 - 2 * (q[1] * q[1] + q[2] * q[2])}
		};
		_force_frd = {};
		_field_frd = {};

		for (int i = 0; i < 3; i++) {
			const float gravity = i == 2 ? G : 0.f;
			const float acceleration = on_ground ? 0.f : -to_world[i][2] * force / MASS - 0.2f * _velocity[i] + gravity;
			_velocity[i] = on_ground ? 0.f : _velocity[i] + acceleration * DT;
			_position[i] += _velocity[i] * DT;
			_rate[i] = on_ground ? 0.f : _rate[i] + (torque[i] / INERTIA[i] - 0.5f * _rate[i]) * DT;

			for (int body = 0; body < 3; body++) {
				_force_frd[body] += to_world[i][body] * (acceleration - gravity);
				_field_frd[body] += to_world[i][body] * FIELD[i];
			}
		}

		const float *w = _rate.data();
		const float turn[4] {-q[1] * w[0] - q[2] * w[1] - q[3] * w[2], q[0] * w[0] + q[2] * w[2] - q[3] * w[1],
				     q[0] * w[1] - q[1] * w[2] + q[3] * w[0], q[0] * w[2] + q[1] * w[1] - q[2] * w[0]
				    };
		const float length = 1.5f - 0.5f * (q[0] * q[0] + q[1] * q[1] + q[2] * q[2] + q[3] * q[3]); // keeps it at 1

		for (int i = 0; i < 4; i++) { _q[i] = _q[i] * length + 0.5f * DT * turn[i]; }

		_step++;
	}

	px4_sitl::Sensors measure()
	{
		px4_sitl::Sensors sensors;
		sensors.time_us = 1000000 + _step * 4000;

		for (int i = 0; i < 3; i++) {
			sensors.acceleration_frd_m_s2[i] = _force_frd[i] + noise(0.1f);
			sensors.angular_velocity_frd_rad_s[i] = _rate[i] + noise(0.01f);
		}

		if (_step % 5 == 0) { // 50 Hz
			sensors.magnetic_field_frd_gauss = {{_field_frd[0] + noise(0.002f), _field_frd[1] + noise(0.002f), _field_frd[2] + noise(0.002f)}};
			sensors.pressure_pa = 101325.f * std::pow(1.f - 0.0065f * static_cast<float>(ALTITUDE + height_m()) / 288.15f, 5.2561f) + noise(2.f);
		}

		if (_step % 25 == 0) { // 10 Hz
			px4_sitl::Gnss gnss;
			gnss.latitude_deg = 47.397742 + _position[0] / 111320.;
			gnss.longitude_deg = 8.545594 + _position[1] / 75350.;
			gnss.altitude_m = ALTITUDE + height_m();
			gnss.velocity_ned_m_s = _velocity;
			sensors.gnss = gnss;
		}

		return sensors;
	}

private:
	static constexpr float MASS = 1.5f; // kg
	static constexpr double ALTITUDE = 488.; // m, of the ground
	static constexpr float FIELD[3] {0.215f, 0.008f, 0.427f}; // gauss

	/** Same numbers in every run and on every system */
	float noise(float size)
	{
		_seed = _seed * 1103515245u + 12345u;
		return size * (static_cast<float>((_seed >> 16) & 0x7fff) / 32767.f - 0.5f);
	}

	px4_sitl::Vector3 _position{}, _velocity{}, _rate{}, _force_frd{{0.f, 0.f, -G}}, _field_frd{{FIELD[0], FIELD[1], FIELD[2]}};
	float _q[4] {1.f, 0.f, 0.f, 0.f}, _thrust[4] {};
	unsigned _seed{1};
	uint64_t _step{0};
};
