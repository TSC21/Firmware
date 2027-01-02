/**
 * @file quadrotor.hpp
 *
 * A quadrotor of 1.5 kg as in PX4's airframe 10016 none_iris, on four legs, and its sensors. SI units, NED world (its
 * origin on the ground), FRD body.
 */
#pragma once

#include <px4_sitl/messages.hpp>

#include <algorithm>
#include <array>
#include <cmath>

class Quadrotor
{
public:
	static constexpr float DT = 0.004f; // s, 250 steps per second
	static constexpr float G = 9.80665f;
	static constexpr float MOTOR_X[4] {0.15f, -0.15f, 0.15f, -0.15f}, MOTOR_Y[4] {0.25f, -0.19f, -0.25f, 0.19f}; // m
	static constexpr float LEG_X = 0.13f, LEG_Y = 0.13f, LEG_Z = 0.13f; // m, of the feet

	explicit Quadrotor(px4_sitl::Vehicle &vehicle) :
		_outputs(vehicle.reader<px4_sitl::ActuatorOutputs>()), _accel(vehicle.writer<px4_sitl::SensorAccel>()), _gyro(vehicle.writer<px4_sitl::SensorGyro>()),
		_mag(vehicle.writer<px4_sitl::SensorMag>()), _baro(vehicle.writer<px4_sitl::SensorBaro>()), _gnss(vehicle.writer<px4_sitl::SensorGnss>()) {}

	/** One step with what PX4 has ordered in the last one. First the forces, then the motion, then what the sensors measure */
	void step()
	{
		move();
		measure();
		_step++;
	}

	const std::array<float, 3> &position_ned_m() const { return _position; } ///< of its centre
	const float *attitude() const { return _attitude; }                      ///< quaternion w, x, y, z from body to world
	const std::array<float, 4> &motors() const { return _motors; }           ///< what PX4 orders, 0 to 1
	bool stands() const { return _stands; }                                  ///< at least one leg touches the ground

	/** Where a point of the globe lies in the world, north and east [m] */
	static std::array<float, 2> position_of(double latitude_deg, double longitude_deg)
	{
		return {{static_cast<float>((latitude_deg - LATITUDE) * NORTH_M), static_cast<float>((longitude_deg - LONGITUDE) * EAST_M)}};
	}

private:
	void move()
	{
		static constexpr float SPIN[4] {0.05f, 0.05f, -0.05f, -0.05f}; // m, torque around the vertical for a force
		static constexpr float INERTIA[3] {0.03f, 0.03f, 0.06f};
		float up = 0.f, torque[3] {}, force[3] {0.f, 0.f, MASS * G}; // up: along the body. force: in the world

		for (int i = 0; i < 4; i++) {
			_motors[i] = std::max(_outputs.latest().output[i], 0.f);
			_thrust[i] += (_motors[i] * MASS * G / 2.f - _thrust[i]) * 0.1f; // hovers at half of the throttle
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
		const float turn[4] {-q[1] *w[0] - q[2] *w[1] - q[3] *w[2], q[0] *w[0] + q[2] *w[2] - q[3] *w[1],
				     q[0] *w[1] - q[1] *w[2] + q[3] *w[0], q[0] *w[2] + q[1] *w[1] - q[2] *w[0]
				    };
		const float length = 1.5f - 0.5f * (q[0] * q[0] + q[1] * q[1] + q[2] * q[2] + q[3] * q[3]); // keeps it at 1

		for (int i = 0; i < 4; i++) { _attitude[i] = _attitude[i] * length + 0.5f * DT * turn[i]; }
	}

	void measure()
	{
		_accel.write({0, _force_frd[0] + noise(0.1f), _force_frd[1] + noise(0.1f), _force_frd[2] + noise(0.1f)});
		_gyro.write({0, _rate[0] + noise(0.01f), _rate[1] + noise(0.01f), _rate[2] + noise(0.01f)});

		if (_step % 5 == 0) { // 50 Hz
			_mag.write({0, _field_frd[0] + noise(0.002f), _field_frd[1] + noise(0.002f), _field_frd[2] + noise(0.002f)});
			_baro.write({0, 101325.f * std::pow(1.f - 0.0065f * (ALTITUDE - _position[2]) / 288.15f, 5.2561f) + noise(2.f)});
		}

		if (_step % 25 == 0) { // 10 Hz
			px4_sitl::SensorGnss gnss;
			gnss.latitude = LATITUDE + static_cast<double>(_position[0]) / NORTH_M;
			gnss.longitude = LONGITUDE + static_cast<double>(_position[1]) / EAST_M;
			gnss.altitude_msl = gnss.altitude_ellipsoid = static_cast<double>(ALTITUDE - _position[2]);
			gnss.vel_north = _velocity[0];
			gnss.vel_east = _velocity[1];
			gnss.vel_down = _velocity[2];
			gnss.ground_speed = std::hypot(_velocity[0], _velocity[1]);
			_gnss.write(gnss);
		}
	}

	static constexpr double LATITUDE = 47.397742, LONGITUDE = 8.545594, NORTH_M = 111320., EAST_M = 75350.; // deg, and m for each degree
	static constexpr float MASS = 1.5f;      // kg
	static constexpr float DRAG = 0.35f;     // N s/m
	static constexpr float ALTITUDE = 488.f; // m, of the ground above the sea
	static constexpr float FIELD[3] {0.215f, 0.008f, 0.427f}; // gauss

	/** A foot is a spring with a damper that gives way by 2.5 mm under the weight. Friction holds it in place */
	void stand(const float (&to_world)[3][3], int leg, float (&force)[3], float (&torque)[3])
	{
		static constexpr float SPRING = 1500.f, DAMPER = 24.f, FRICTION = 0.8f; // N/m, N s/m
		const float foot[3] {leg & 1 ? LEG_X : -LEG_X, leg & 2 ? LEG_Y : -LEG_Y, LEG_Z};
		const float swing[3] {_rate[1] *foot[2] - _rate[2] *foot[1], _rate[2] *foot[0] - _rate[0] *foot[2], _rate[0] *foot[1] - _rate[1] *foot[0]};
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

	/** The same numbers in each run */
	float noise(float size)
	{
		_seed = _seed * 1103515245u + 12345u;
		return size * (static_cast<float>((_seed >> 16) & 0x7fff) / 32767.f - 0.5f);
	}

	px4_sitl::Reader<px4_sitl::ActuatorOutputs> _outputs;
	px4_sitl::Writer<px4_sitl::SensorAccel> _accel;
	px4_sitl::Writer<px4_sitl::SensorGyro> _gyro;
	px4_sitl::Writer<px4_sitl::SensorMag> _mag;
	px4_sitl::Writer<px4_sitl::SensorBaro> _baro;
	px4_sitl::Writer<px4_sitl::SensorGnss> _gnss;

	std::array<float, 3> _position{{0.f, 0.f, -LEG_Z + 0.0025f}}, _velocity{}, _rate{}, _force_frd{{0.f, 0.f, -G}}, _field_frd{{FIELD[0], FIELD[1], FIELD[2]}};
	std::array<float, 4> _motors{};
	float _attitude[4] {1.f, 0.f, 0.f, 0.f}, _thrust[4] {};
	bool _stands{true};
	unsigned _seed{1};
	uint64_t _step{0};
};
