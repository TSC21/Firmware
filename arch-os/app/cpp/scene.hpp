/**
 * @file scene.hpp
 *
 * Draws a flight with OpenGL ES 3: sky, hills, ground, and the quadrotor with its shadow, its path and the point where it
 * flies to. It knows nothing of PX4 and nothing of Android.
 */
#pragma once

#include <array>
#include <cstdint>
#include <deque>
#include <vector>

class Scene
{
public:
	/** What there is to draw. Metres, north, east and down from the place of the start */
	struct Vehicle {
		std::array<float, 3> position_ned_m{};
		std::array<float, 4> attitude{{1.f, 0.f, 0.f, 0.f}}; ///< quaternion w, x, y, z from body (forward, right, down) to world
		std::array<float, 4> motors{};                       ///< 0 to 1: front right, rear left, front left, rear right
		bool in_the_air{false};
	};

	Scene();                             ///< needs a current context of OpenGL ES 3
	void resize(int width, int height);  ///< in pixels
	void draw(const Vehicle &vehicle, float seconds); ///< seconds since the picture before

	/** The point of the ground under a pixel. False for the sky */
	bool ground_at(float x, float y, float &north_m, float &east_m) const;
	/** Mark the point where the vehicle flies to */
	void show_target(float north_m, float east_m);
	void hide_target();

private:
	struct Vector { float x, y, z; };
	struct Mesh { uint32_t array{}, buffer{}; int vertices{}; }; // triangles in the memory of the graphics

	static Mesh make_quadrotor();
	static Mesh upload(const std::vector<float> &vertices, const std::vector<int> &sizes);
	void follow(const Vehicle &vehicle, float seconds);
	void draw_path(const Vehicle &vehicle);

	int _width{1}, _height{1};
	uint32_t _sky{}, _ground{}, _body{}, _rotor{}, _path{};
	Mesh _full, _quadrotor, _ribbon;

	float _time_s{};
	Vector _focus{0.f, 0.3f, 0.f}, _focus_speed{}, _eye{};
	float _distance_m{2.6f}, _distance_speed{};
	std::array<float, 16> _view_projection{}, _from_screen{};

	std::array<float, 4> _angle{}, _spin{}; // of the propellers, rad and 0 to 1
	std::deque<std::array<float, 4>> _points; // of the path: east, up, south, age
	float _target_north{}, _target_east{}, _target_age_s{-1.f}, _target_strength{};
	bool _target{false};
};
