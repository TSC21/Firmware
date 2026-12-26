/**
 * @file quadrotor.hpp
 *
 * A quadrotor of 1.5 kg as in PX4's airframe 10016 none_iris, on four legs, and its sensors. SI units, NED world (its
 * origin on the ground), FRD body.
 */
#pragma once

#include "px4_sitl.hpp"

#include <algorithm>
#include <cmath>

class Quadrotor
{
public:
	static constexpr float DT = 0.004f; // s, 250 steps per second
	static constexpr float G = 9.80665f;
	static constexpr float MOTOR_X[4] {0.15f, -0.15f, 0.15f, -0.15f}, MOTOR_Y[4] {0.25f, -0.19f, -0.25f, 0.19f}; // m
	static constexpr float LEG_X = 0.13f, LEG_Y = 0.13f, LEG_Z = 0.13f; // m, of the feet

	/** One step with what PX4 orders. First the forces, then the motion */
	void move(const px4_sitl::Actuators &actuators)
	{
		static constexpr float SPIN[4] {0.05f, 0.05f, -0.05f, -0.05f}; // m, torque around the vertical for a force
		static constexpr float INERTIA[3] {0.03f, 0.03f, 0.06f};
		float up = 0.f, torque[3] {}, force[3] {0.f, 0.f, MASS * G}; // up: along the body. force: in the world

		for (int i = 0; i < 4; i++) {
			const float order = actuators.armed ? std::max(actuators.controls[i], 0.f) : 0.f;
			_thrust[i] += (order * MASS * G / 2.f - _thrust[i]) * 0.1f; // hovers at half of the throttle
			up += _thrust[i];
			torque[0] -= MOTOR_Y[i] * _thrust[i];
			torque[1] += MOTOR_X[i] * _thrust[i];
			torque[2] += SPIN[i] * _thrust[i];
		}

		const float *q = _attitude;
		const float to_world[3][3] {
			{1 - 2 * (q[2] * q[2] + q[3] * q[3]), 2 * (q[1] * q[2] - q[0] * q[3]), 2 * (q[1] * q[3] + q[0] * q[2])},
			{2 * (q[1] * q[2] + q[0] * q[3]), 1 - 2 * (q[1] * q[1] + q[3] * q[3]), 2 * (q[2] * q[3] - q[0] * q[1])},
			{2 * (q[1] * q[3] - q[0] * q[2]), 2 * (q[2] * q[3] + q[0] * q[1]), 1 - 2 * (q[1] * q[1] + q[2] * q[2])}
		};

		for (int i = 0; i < 3; i++) { force[i] -= to_world[i][2] * up + DRAG * _velocity[i]; }

		for (int leg = 0; leg < 4; leg++) { stand(to_world, leg, force, torque); }

		for (int i = 0; i < 3; i++) {
			_force_frd[i] = _field_frd[i] = 0.f;

			for (int world = 0; world < 3; world++) {
				_force_frd[i] += to_world[world][i] * (force[world] / MASS - (world == 2 ? G : 0.f));
				_field_frd[i] += to_world[world][i] * FIELD[world];
			}
		}

		for (int i = 0; i < 3; i++) {
			_velocity[i] += force[i] / MASS * DT;
			_position[i] += _velocity[i] * DT;
			_rate[i] += (torque[i] / INERTIA[i] - 0.5f * _rate[i]) * DT;
		}

		const float *w = _rate.data();
		const float turn[4] {-q[1] * w[0] - q[2] * w[1] - q[3] * w[2], q[0] * w[0] + q[2] * w[2] - q[3] * w[1],
				     q[0] * w[1] - q[1] * w[2] + q[3] * w[0], q[0] * w[2] + q[1] * w[1] - q[2] * w[0]
				    };
		const float length = 1.5f - 0.5f * (q[0] * q[0] + q[1] * q[1] + q[2] * q[2] + q[3] * q[3]); // keeps it at 1

		for (int i = 0; i < 4; i++) { _attitude[i] = _attitude[i] * length + 0.5f * DT * turn[i]; }

		_step++;
	}

	/** Numbers of a simple noise, the same in each run */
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
			sensors.pressure_pa = 101325.f * std::pow(1.f - 0.0065f * (ALTITUDE - _position[2]) / 288.15f, 5.2561f) + noise(2.f);
		}

		if (_step % 25 == 0) { // 10 Hz
			sensors.gnss = gnss_at(_position[0], _position[1], -_position[2]);
			sensors.gnss->velocity_ned_m_s = _velocity;
		}

		return sensors;
	}

	/** A point of the world on the globe */
	static px4_sitl::Gnss gnss_at(float north_m, float east_m, float up_m)
	{
		px4_sitl::Gnss gnss;
		gnss.latitude_deg = 47.397742 + north_m / 111320.;
		gnss.longitude_deg = 8.545594 + east_m / 75350.;
		gnss.altitude_m = static_cast<double>(ALTITUDE) + static_cast<double>(up_m);
		return gnss;
	}

	const px4_sitl::Vector3 &position_ned_m() const { return _position; } ///< of its centre
	const float *attitude() const { return _attitude; }                   ///< quaternion w, x, y, z from body to world
	bool stands() const { return _stands; }                               ///< at least one leg touches the ground

private:
	static constexpr float MASS = 1.5f;      // kg
	static constexpr float DRAG = 0.35f;     // N s/m
	static constexpr float ALTITUDE = 488.f; // m, of the ground above the sea
	static constexpr float FIELD[3] {0.215f, 0.008f, 0.427f}; // gauss

	/** A foot is a spring with a damper that gives way by 2.5 mm under the weight. Friction holds it in place */
	void stand(const float (&to_world)[3][3], int leg, float (&force)[3], float (&torque)[3])
	{
		static constexpr float SPRING = 1500.f, DAMPER = 24.f, FRICTION = 0.8f; // N/m, N s/m
		const float foot[3] {leg & 1 ? LEG_X : -LEG_X, leg & 2 ? LEG_Y : -LEG_Y, LEG_Z};
		const float swing[3] {_rate[1] * foot[2] - _rate[2] * foot[1], _rate[2] * foot[0] - _rate[0] * foot[2], _rate[0] * foot[1] - _rate[1] * foot[0]};
		float down = _position[2], speed[3], push[3], push_frd[3] {};

		for (int i = 0; i < 3; i++) {
			down += to_world[2][i] * foot[i];
			speed[i] = _velocity[i] + to_world[i][0] * swing[0] + to_world[i][1] * swing[1] + to_world[i][2] * swing[2];
		}

		_stands = down > 0.f || (leg != 0 && _stands);

		if (down <= 0.f) { return; }

		push[2] = -std::max(SPRING * down + DAMPER * speed[2], 0.f);
		const float sliding = std::hypot(speed[0], speed[1]), grip = std::min(DAMPER, FRICTION * -push[2] / std::max(sliding, 0.001f));
		push[0] = -grip * speed[0];
		push[1] = -grip * speed[1];

		for (int i = 0; i < 3; i++) {
			force[i] += push[i];
			push_frd[0] += to_world[i][0] * push[i];
			push_frd[1] += to_world[i][1] * push[i];
			push_frd[2] += to_world[i][2] * push[i];
		}

		torque[0] += foot[1] * push_frd[2] - foot[2] * push_frd[1];
		torque[1] += foot[2] * push_frd[0] - foot[0] * push_frd[2];
		torque[2] += foot[0] * push_frd[1] - foot[1] * push_frd[0];
	}

	float noise(float size)
	{
		_seed = _seed * 1103515245u + 12345u;
		return size * (static_cast<float>((_seed >> 16) & 0x7fff) / 32767.f - 0.5f);
	}

	px4_sitl::Vector3 _position{{0.f, 0.f, -LEG_Z + 0.0025f}}, _velocity{}, _rate{}, _force_frd{{0.f, 0.f, -G}}, _field_frd{{FIELD[0], FIELD[1], FIELD[2]}};
	float _attitude[4] {1.f, 0.f, 0.f, 0.f}, _thrust[4] {};
	bool _stands{true};
	unsigned _seed{1};
	uint64_t _step{0};
};
