/** The same flight without a line of text: PX4's own topics.   typed PX4 ETC_FOLDER WORK_FOLDER [FLIGHTS] [fixed]
 *  Several flights are compared with the first one, bit by bit. With "fixed" the commands come at fixed steps, otherwise when
 *  PX4 says that it is ready. */
#include "px4_sitl.hpp"
#include "quadrotor.hpp"

#define __EXPORT // the headers that PX4 generates need these and <uORB/uORB.h>, nothing else
#if !defined(__BEGIN_DECLS)
#define __BEGIN_DECLS extern "C" {
#define __END_DECLS }
#endif
#include <uORB/topics/vehicle_command.h>
#include <uORB/topics/vehicle_command_ack.h>
#include <uORB/topics/vehicle_local_position.h>
#include <uORB/topics/vehicle_status.h>

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>

using Record = std::vector<px4_sitl::Actuators>;

static vehicle_command_s command(uint32_t number, float param1 = NAN, float param7 = NAN)
{
	vehicle_command_s c{};
	c.command = number; c.param1 = param1; c.param2 = c.param3 = c.param4 = NAN; c.param5 = c.param6 = static_cast<double>(NAN); c.param7 = param7;
	c.target_system = c.source_system = 1; c.target_component = c.source_component = 1;
	return c;
}

static int fly(const px4_sitl::Config &config, Record &record, bool fixed)
{
	px4_sitl::Vehicle vehicle; Quadrotor body; px4_sitl::Actuators actuators;
	px4_sitl::Result result = vehicle.start(config);
	if (!result) { printf("%s\n", result.text.c_str()); return 1; }

	const auto position = vehicle.subscribe<vehicle_local_position_s>("vehicle_local_position");
	const auto status = vehicle.subscribe<vehicle_status_s>("vehicle_status");
	const auto ack = vehicle.subscribe<vehicle_command_ack_s>("vehicle_command_ack");
	enum { waiting, taking_off, hovering, landing, done } phase = waiting;
	double top_m = 0.; int hover = 0; uint64_t last_ack = 0;

	for (int step = 0; step < 15000 && phase != done; step++) {
		if (!(result = vehicle.step(body.measure(), actuators))) { printf("%s\n", result.text.c_str()); return 1; }
		body.move(actuators); record.push_back(actuators); top_m = std::max(top_m, body.height_m());

		if (ack->timestamp != last_ack) { last_ack = ack->timestamp; printf("  %.3f s: command %u: result %u\n", last_ack * 1e-6 - 1., ack->command, ack->result); }

		if (fixed) {
			if (step == 1500) { vehicle.publish("vehicle_command", command(vehicle_command_s::VEHICLE_CMD_NAV_TAKEOFF)); }
			if (step == 1525) { vehicle.publish("vehicle_command", command(vehicle_command_s::VEHICLE_CMD_COMPONENT_ARM_DISARM, 1.f)); }
			if (step == 4000) { vehicle.publish("vehicle_command", command(vehicle_command_s::VEHICLE_CMD_NAV_LAND)); }
			if (step > 4000 && !actuators.armed) { phase = done; }
			continue;
		}

		switch (phase) {
		case waiting: // PX4 says itself when it is ready
			if (status->pre_flight_checks_pass && position->xy_valid) {
				vehicle.publish("vehicle_command", command(vehicle_command_s::VEHICLE_CMD_NAV_TAKEOFF)); phase = taking_off;
			}
			break;

		case taking_off:
			if (ack->command == vehicle_command_s::VEHICLE_CMD_NAV_TAKEOFF && ack->result == vehicle_command_ack_s::VEHICLE_CMD_RESULT_ACCEPTED && !actuators.armed && hover++ == 0) {
				vehicle.publish("vehicle_command", command(vehicle_command_s::VEHICLE_CMD_COMPONENT_ARM_DISARM, 1.f));
			}
			if (-position->z > 2.3f) { phase = hovering; hover = 0; }
			break;

		case hovering:
			if (++hover == 1250) { vehicle.publish("vehicle_command", command(vehicle_command_s::VEHICLE_CMD_NAV_LAND)); phase = landing; }
			break;

		case landing:
			if (status->arming_state != vehicle_status_s::ARMING_STATE_ARMED) { phase = done; }
			break;

		default:
			break;
		}
	}

	const bool good = phase == done && std::fabs(top_m - 2.5) < 0.3 && std::fabs(body.height_m()) < 0.3;
	printf("%s: climbed to %.2f m, estimator says %.2f m now, model %.2f m, %.1f s\n", good ? "good" : "BAD", top_m, static_cast<double>(-position->z), body.height_m(), actuators.time_us * 1e-6 - 1.);
	return !good;
}

int main(int argc, char **argv)
{
	if (argc < 4) { return 64; }
	px4_sitl::Config config; config.px4 = argv[1]; config.etc = argv[2]; config.network = false; int bad = 0; Record first;

	for (int i = 0; i < (argc > 4 ? atoi(argv[4]) : 1); i++) {
		config.folder = std::string(argv[3]) + "/typed-" + std::to_string(i); Record record; bad += fly(config, record, argc > 5);
		if (i == 0) { first = record; continue; }
		size_t same = 0; const size_t n = std::min(first.size(), record.size());
		while (same < n && memcmp(&first[same].controls, &record[same].controls, sizeof(first[same].controls)) == 0) { same++; }
		printf("  the first %zu of %zu and %zu steps are the same, bit by bit\n", same, first.size(), record.size());
	}
	return bad;
}
