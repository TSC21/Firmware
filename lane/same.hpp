// same.hpp: one flight that shall repeat. All samples of all steps go into one number (FNV-1a), so that two flights are the same if their numbers are
// hover: SIH's quadrotor. model: the quadrotor of the examples, sensors from the program. vtol: transition there and back. gnss: GNSS fails in the air, failsafe
#pragma once
#include "pilot.hpp"
#include "quadrotor.hpp"
#include <algorithm>
#include <chrono>
#include <cstdio>
#include <cstring>
#include <memory>
#include <string>
#include <type_traits>
/** A bool in the first versions of the object */
template<typename T> void close_ports(T &ports) { if constexpr (std::is_same<T, bool>::value) { ports = false; } else { ports = T::Closed; } }

inline const char *airframe_of(const std::string &flight) { return flight == "model" ? "none_iris" : flight == "vtol" ? "sihsim_standard_vtol" : "sihsim_quadx"; }
/** @return "good ..." or "BAD ..." with the number of the flight */
inline std::string fly_same(px4_sitl::Options options, const std::string &flight)
{
	using namespace px4_sitl; Vehicle vehicle; close_ports(options.ports); options.repeatable = true; options.airframe = airframe_of(flight); if (flight == "gnss") { options.environment.push_back("PX4_PARAM_SYS_FAILURE_EN=1"); }
	std::unique_ptr<Quadrotor> model; if (flight == "model") { model = std::make_unique<Quadrotor>(vehicle); }
	Pilot pilot{vehicle}; Writer<VehicleCommand> commands = vehicle.writer<VehicleCommand>(); // the same topic as the pilot's
	const Reader<ActuatorOutputs> outputs = vehicle.reader<ActuatorOutputs>(); const Reader<VehicleStatus> status = vehicle.reader<VehicleStatus>(); const Reader<VehicleAttitude> attitude = vehicle.reader<VehicleAttitude>();
	const Reader<VehicleAngularVelocity> rates = vehicle.reader<VehicleAngularVelocity>(); const Reader<VehicleLocalPosition> position = vehicle.reader<VehicleLocalPosition>(); const Reader<VehicleGlobalPosition> global = vehicle.reader<VehicleGlobalPosition>();
	const Reader<VehicleLandDetected> landed = vehicle.reader<VehicleLandDetected>(); const Reader<VtolVehicleStatus> vtol = vehicle.reader<VtolVehicleStatus>(); const Reader<LogMessage> log = vehicle.reader<LogMessage>();
	char text[700]; const auto began = std::chrono::steady_clock::now(); const auto ms = [&began] { return std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - began).count(); };
	if (vehicle.start(options) != Result::Ok) { snprintf(text, sizeof(text), "BAD %s start: %s", flight.c_str(), vehicle.problem()); return text; }
	const double booted = ms(); uint64_t number = 14695981039346656037u, bytes = 0, time = 0, hold = 0; float highest = 0.f; bool has_landed = false; int in_plane = 0; std::string said;
	const auto add = [&number, &bytes](const void *data, size_t size) { for (size_t i = 0; i < size; i++, bytes++) { number = (number ^ static_cast<const uint8_t *>(data)[i]) * 1099511628211u; } };
	const auto all = [&add](const auto &reader) { for (const auto &message : reader) { add(&message, sizeof(message)); } };
	const auto send = [&commands](uint32_t command, float param1, float param2, float param3) { VehicleCommand c; c.command = command; c.param1 = param1; c.param2 = param2; c.param3 = param3; commands.write(c); };
	while (!has_landed && time < 200000000) {
		if (model) { model->step(); }
		if (vehicle.step(time += 4000) != Result::Ok) { snprintf(text, sizeof(text), "BAD %s step at %.3f s: %s", flight.c_str(), double(time) * 1e-6, vehicle.problem()); return text; }
		all(outputs); all(status); all(attitude); all(rates); all(position); all(global); all(landed); all(vtol);
		for (const LogMessage &message : log) { add(message.text, strlen(message.text)); if (strstr(message.text, "Failsafe:")) { said += std::string(", ") + message.text; } }
		highest = std::max(highest, -position.latest().z); in_plane += vtol.latest().vehicle_vtol_state == 4;
		if (hold == 0 && status.latest().nav_state == 4 && status.latest().arming_state == 2) { hold = time; } // it holds its place in the air
		if (flight == "vtol" && hold != 0 && (time == hold + 2000000 || time == hold + 20000000)) { send(3000, time == hold + 2000000 ? 4.f : 3.f, 0.f, 0.f); } // MAV_CMD_DO_VTOL_TRANSITION
		if (flight == "gnss" && hold != 0 && time == hold + 5000000) { send(420, 4.f, 1.f, 0.f); } // MAV_CMD_INJECT_FAILURE: GNSS off
		has_landed = pilot.fly(flight == "vtol" ? 90000000 : flight == "gnss" ? 60000000 : 10000000);
	}
	const bool good = has_landed && highest > 2.f && (flight != "vtol" || in_plane > 1000) && (flight != "gnss" || !said.empty());
	snprintf(text, sizeof(text), "%s %s %016llx %llu bytes, landed after %.3f s, %.1f m high, %.1f s as a plane%s; started in %.0f ms, %.1f s of real time", good ? "good" : "BAD", flight.c_str(), (unsigned long long)number, (unsigned long long)bytes,
		 double(time) * 1e-6, double(highest), in_plane * 0.004, said.substr(0, 200).c_str(), booted, ms() * 1e-3);
	return text;
}
