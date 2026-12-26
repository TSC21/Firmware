/**
 * @file quadrotor.hpp
 *
 * The simulation program's side: a small quadrotor with sensors, for PX4's
 * airframe none_iris. World NED, body FRD, SI units.
 */

#pragma once

#include <algorithm>
#include <cmath>
#include <random>

#include <px4_sitl/autopilot.hpp>

class Quadrotor
{
public:
	explicit Quadrotor(unsigned seed = 1) : _random(seed) {}

	/** Wind in the world frame [m/s] */
	void set_wind(float north, float east) { _wind[0] = north; _wind[1] = east; }
	float height() const { return -_position[2]; }
	float distance() const { return std::hypot(_position[0], _position[1]); }

	void advance(px4::sitl::Time step, const px4::sitl::Actuators &actuators)
	{
		static constexpr float X[] {0.15f, -0.15f, 0.15f, -0.15f}, Y[] {0.25f, -0.19f, -0.25f, 0.19f}; // motors [m]
		static constexpr float SPIN[] {0.05f, 0.05f, -0.05f, -0.05f}, INERTIA[] {0.03f, 0.03f, 0.06f};
		const float dt = static_cast<float>(step.count()) * 1e-6f;
		float force = 0.f;
		float torque[3] {};

		for (int i = 0; i < 4; i++) { // full throttle lifts twice the weight, the motors need 40 ms
			_thrust[i] += (actuators.output[i] * MASS * G / 2.f - _thrust[i]) * dt / 0.04f;
			force += _thrust[i];
			torque[0] -= Y[i] * _thrust[i];
			torque[1] += X[i] * _thrust[i];
			torque[2] += SPIN[i] * _thrust[i];
		}

		const bool on_ground = _position[2] >= 0.f && force < MASS * G;
		update_rotation();

		for (int i = 0; i < 3; i++) {
			const float drag = 0.2f * (_velocity[i] - _wind[i]);
			_acceleration[i] = on_ground ? 0.f : -_rotation[i][2] * force / MASS - drag + (i == 2 ? G : 0.f);
			_velocity[i] = on_ground ? 0.f : _velocity[i] + _acceleration[i] * dt;
			_position[i] += _velocity[i] * dt;
			_rate[i] = on_ground ? 0.f : _rate[i] + (torque[i] / INERTIA[i] - 0.5f * _rate[i]) * dt;
		}

		const float *q = _attitude, *w = _rate;
		const float turn[] {-q[1] * w[0] - q[2] * w[1] - q[3] * w[2], q[0] * w[0] + q[2] * w[2] - q[3] * w[1],
				    q[0] * w[1] - q[1] * w[2] + q[3] * w[0], q[0] * w[2] + q[1] * w[1] - q[2] * w[0]};
		float next[4], length = 0.f;

		for (int i = 0; i < 4; i++) {
			next[i] = q[i] + 0.5f * dt * turn[i];
			length += next[i] * next[i];
		}

		for (int i = 0; i < 4; i++) {
			_attitude[i] = next[i] / std::sqrt(length);
		}

		_steps++;
	}

	/** IMU in every step, magnetometer and barometer in every 5th (50 Hz), GNSS in every 25th (10 Hz) */
	px4::sitl::Sensors sensors()
	{
		static constexpr float FIELD[] {21.5e-6f, 0.8e-6f, 42.7e-6f}; // Zurich [T]
		update_rotation();
		float acceleration[3] {}, field[3] {};

		for (int body = 0; body < 3; body++) {
			for (int i = 0; i < 3; i++) {
				acceleration[body] += _rotation[i][body] * (_acceleration[i] - (i == 2 ? G : 0.f));
				field[body] += _rotation[i][body] * FIELD[i];
			}
		}

		px4::sitl::Sensors sensors;
		sensors.imu.acceleration = {acceleration[0] + noise(0.05f), acceleration[1] + noise(0.05f), acceleration[2] + noise(0.05f)};
		sensors.imu.angular_velocity = {_rate[0] + noise(0.005f), _rate[1] + noise(0.005f), _rate[2] + noise(0.005f)};

		if (_steps % 5 == 0) {
			const float altitude = HOME.altitude + height();
			sensors.magnetometer = {{field[0] + noise(1e-7f), field[1] + noise(1e-7f), field[2] + noise(1e-7f)}};
			sensors.barometer = {101325.f * std::pow(1.f - 0.0065f * altitude / 288.15f, 5.2561f) + noise(1.f), 20.f};
		}

		if (_steps % 25 == 0) {
			px4::sitl::Gnss gnss;
			gnss.position = {HOME.latitude + _position[0] / 111320., HOME.longitude + _position[1] / 75350., HOME.altitude + height()};
			gnss.velocity = {_velocity[0], _velocity[1], _velocity[2]};
			sensors.gnss = gnss;
		}

		return sensors;
	}

private:
	static constexpr float G = 9.80665f, MASS = 1.5f;
	static constexpr px4::sitl::GeoPoint HOME{47.397742, 8.545594, 488.};

	float noise(float size) { return size * (2.f * static_cast<float>(_random()) / static_cast<float>(_random.max()) - 1.f); }

	void update_rotation()
	{
		const float w = _attitude[0], x = _attitude[1], y = _attitude[2], z = _attitude[3];
		const float rotation[3][3] {{1 - 2 * (y * y + z * z), 2 * (x * y - w * z), 2 * (x * z + w * y)},
			{2 * (x * y + w * z), 1 - 2 * (x * x + z * z), 2 * (y * z - w * x)},
			{2 * (x * z - w * y), 2 * (y * z + w * x), 1 - 2 * (x * x + y * y)}};
		std::copy(&rotation[0][0], &rotation[0][0] + 9, &_rotation[0][0]);
	}

	std::minstd_rand _random;
	unsigned _steps{0};
	float _wind[3] {}, _position[3] {}, _velocity[3] {}, _acceleration[3] {}, _rate[3] {}, _thrust[4] {};
	float _attitude[4] {1.f, 0.f, 0.f, 0.f};
	float _rotation[3][3] {};
};
