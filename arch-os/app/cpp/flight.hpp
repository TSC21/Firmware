/**
 * @file flight.hpp
 *
 * A quadrotor that PX4 flies, for an app to draw and to command. flight.cpp is the only file of the app that knows the
 * library px4_sitl and the topics of PX4.
 */
#pragma once

#include <array>
#include <memory>
#include <string>

class Flight
{
public:
	/** After a step of the simulation */
	struct State {
		std::array<float, 3> position_ned_m{};               ///< of the physics, from the place of the start
		std::array<float, 4> attitude{{1.f, 0.f, 0.f, 0.f}}; ///< quaternion w, x, y, z from body (FRD) to world (NED)
		std::array<float, 4> motors{};                       ///< what PX4 orders, 0 to 1: front right, rear left, front left, rear right
		float height_m{};                                    ///< above the place of the start, as PX4 estimates it
		float simulated_s{};                                 ///< since the first step
		float pace{};                                        ///< seconds of simulated time in one second, 1 is reality
		float boot_s{};                                      ///< of real time, from the start of the program px4 until it was ready to fly
		std::string text{"Starting PX4"};                    ///< for people: how far PX4 is, or its flight mode
		bool can_take_off{false};
		bool in_the_air{false};
		bool can_go{false};                                  ///< go_to() has an effect: PX4 holds its place in the air
	};

	/** px4 is the program in the app's package, etc its folder of scripts, folder a place to write. Returns at once. */
	Flight(const std::string &px4, const std::string &etc, const std::string &folder);
	~Flight(); ///< ends PX4

	void take_off();
	void go_to(float north_m, float east_m); ///< at the present height, nose first
	void land();

	State state() const;

private:
	struct Implementation;
	std::unique_ptr<Implementation> _implementation;
};
