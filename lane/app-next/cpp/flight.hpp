/**
 * @file flight.hpp
 *
 * A quadrotor simulated and controlled by the app. Only the simulation thread uses the PX4 API.
 */
#pragma once

#include <px4_sitl/px4_sitl.hpp>

#include <array>
#include <memory>
#include <string>

class Flight
{
public:
	enum class Action { Takeoff, Out, Back, Land, None };

	/** After a step of the simulation */
	struct State {
		Action enabled{Action::None};
		unsigned completed{};
		std::string error;
		std::array<float, 3> position_ned_m{};               ///< of the physics, from the place of the start
		std::array<float, 4> attitude{{1.f, 0.f, 0.f, 0.f}}; ///< quaternion w, x, y, z from body (FRD) to world (NED)
		std::array<float, 4> motors{};                       ///< what PX4 orders, 0 to 1: front right, rear left, front left, rear right
		std::array<float, 2> target_ned_m{};                 ///< the accepted reposition target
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

	bool request(Action action); ///< a single UIKit press, handled between two physics steps
	State state() const;

private:
	struct Implementation;
	std::unique_ptr<Implementation> _implementation;
};
