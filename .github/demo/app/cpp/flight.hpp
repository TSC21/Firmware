/**
 * @file flight.hpp
 *
 * The simulation: a quadrotor whose motors PX4 drives, for an app to draw. flight.cpp and quadrotor.hpp are the only files of
 * the app that know the library px4_sitl and the topics of PX4. Nobody commands the vehicle here, a ground station does that.
 */
#pragma once

#include <px4_sitl/px4_sitl.hpp>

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
		std::array<float, 2> target_ned_m{};                 ///< where the ground station has sent the vehicle
		bool has_target{false};
		float height_m{};                                    ///< above the place of the start, as PX4 estimates it
		float simulated_s{};                                 ///< since the first step
		float pace{};                                        ///< seconds of simulated time in one second, 1 is reality
		std::string text{"Starting PX4"};                    ///< for people: how far PX4 is, or its flight mode
		bool in_the_air{false};
	};

	/** options say where PX4 runs: in a service of this app, or inside of it. Returns at once */
	explicit Flight(const px4_sitl::Options &options);
	~Flight(); ///< the end of the flight

	State state() const;

private:
	struct Implementation;
	std::unique_ptr<Implementation> _implementation;
};
