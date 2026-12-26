/** A quadrotor as in airframe 10016 none_iris, simple enough to read. World NED, body FRD, SI units. */

#pragma once

#include <px4/sitl.hpp>

#include <random>

class Quadrotor
{
public:
	void move(const std::array<float, 16> &motor, float dt)
	{
		static constexpr float FORWARD[4] {0.15f, -0.15f, 0.15f, -0.15f}, RIGHT[4] {0.25f, -0.19f, -0.25f, 0.19f};
		static constexpr float SPIN[4] {0.05f, 0.05f, -0.05f, -0.05f}, INERTIA[3] {0.03f, 0.03f, 0.06f};
		float force = 0.f;
		float torque[3] {};

		for (int i = 0; i < 4; i++) {
			_thrust[i] += (motor[static_cast<size_t>(i)] * MASS * G / 2.f - _thrust[i]) * 0.1f; // hovers at half throttle
			force += _thrust[i];
			torque[0] -= RIGHT[i] * _thrust[i];
			torque[1] += FORWARD[i] * _thrust[i];
			torque[2] += SPIN[i] * _thrust[i];
		}

		const bool on_ground = _position[2] >= 0.f && force < MASS * G;

		for (int i = 0; i < 3; i++) {
			_acceleration[i] = on_ground ? 0.f : -axis(i, 2) * force / MASS - 0.2f * _velocity[i] + (i == 2 ? G : 0.f);
			_velocity[i] = on_ground ? 0.f : _velocity[i] + _acceleration[i] * dt;
			_position[i] += _velocity[i] * dt;
			_rate[i] = on_ground ? 0.f : _rate[i] + (torque[i] / INERTIA[i] - 0.5f * _rate[i]) * dt;
		}

		const float (&q)[4] = _q, (&w)[3] = _rate;
		const float turn[4] {-q[1] *w[0] - q[2] *w[1] - q[3] *w[2], q[0] *w[0] + q[2] *w[2] - q[3] *w[1],
				     q[0] *w[1] - q[1] *w[2] + q[3] *w[0], q[0] *w[2] + q[1] *w[1] - q[2] *w[0]
				    };
		const float length = std::sqrt(q[0] * q[0] + q[1] * q[1] + q[2] * q[2] + q[3] * q[3]);

		for (int i = 0; i < 4; i++) {
			_q[i] = _q[i] / length + 0.5f * dt * turn[i];
		}
	}

	px4::Sensors measure(px4::Time time)
	{
		static constexpr float FIELD[3] {0.215f, 0.008f, 0.427f}; // gauss, NED, near Zurich
		float accel[3] {}, mag[3] {};

		for (int body = 0; body < 3; body++) {
			for (int i = 0; i < 3; i++) {
				accel[body] += axis(i, body) * (_acceleration[i] - (i == 2 ? G : 0.f));
				mag[body] += axis(i, body) * FIELD[i];
			}
		}

		px4::Sensors sensors{time, {frd(accel, 0.05f), frd(_rate, 0.005f)}};
		_step++;

		if (_step % 5 == 0) {
			const float altitude = 488.f + height();
			sensors.mag_gauss = frd(mag, 0.001f);
			sensors.baro = {101325.f *std::pow(1.f - 0.0065f * altitude / 288.15f, 5.2561f) + noise(1.f), 20.f};
		}

		if (_step % 25 == 0) {
			sensors.gnss = px4::Sensors::Gnss{47.397742 + _position[0] / 111320., 8.545594 + _position[1] / 75350., 488. + height(),
				{_velocity[0], _velocity[1], _velocity[2]}};
		}

		return sensors;
	}

	float height() const { return -_position[2]; }

private:
	static constexpr float MASS = 1.5f, G = 9.80665f;

	/** Rotation matrix from body to world, one element */
	float axis(int world, int body) const
	{
		const float w = _q[0], x = _q[1], y = _q[2], z = _q[3];
		const float r[3][3] {{1 - 2 * (y * y + z * z), 2 * (x * y - w * z), 2 * (x * z + w * y)},
			{2 * (x * y + w * z), 1 - 2 * (x * x + z * z), 2 * (y * z - w * x)},
			{2 * (x * z - w * y), 2 * (y * z + w * x), 1 - 2 * (x * x + y * y)}
		};
		return r[world][body];
	}

	float noise(float size) { return std::normal_distribution<float> {0.f, size}(_random); }
	px4::Frd frd(const float (&v)[3], float size) { return {v[0] + noise(size), v[1] + noise(size), v[2] + noise(size)}; }

	float _position[3] {}, _velocity[3] {}, _acceleration[3] {}, _q[4] {1.f, 0.f, 0.f, 0.f}, _rate[3] {}, _thrust[4] {};
	std::mt19937 _random{1};
	unsigned _step{0};
};
