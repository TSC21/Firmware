/**
 * @file repeat.cpp
 *
 * Is a flight the same when it is flown again? Compares every motor output of
 * every step, bit for bit, with the first flight.
 *
 *     repeat PX4 FLIGHTS [SECONDS]
 *
 * Environment: PX4_SITL_ALL_AT_ONCE=1, PX4_SITL_THREAD_ORDER=number, SIH=1 or a name such as SIH=sihsim_airplane, LOG=1, NETWORK=1
 */

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>

#include "../examples/quadrotor.hpp"

using namespace px4::sitl;
using namespace std::chrono_literals;

struct Record {
	std::array<float, 4> motors;
	Vector3 position;
	Quaternion attitude;
	bool armed;
};

static bool same(const Record &a, const Record &b)
{
	return std::memcmp(a.motors.data(), b.motors.data(), sizeof(a.motors)) == 0 && std::memcmp(&a.position, &b.position, sizeof(a.position)) == 0
	       && std::memcmp(&a.attitude, &b.attitude, sizeof(a.attitude)) == 0 && a.armed == b.armed;
}

/** One number for a whole flight, to compare flights of different programs and computers */
static unsigned long long fingerprint(const std::vector<Record> &records)
{
	unsigned long long hash = 14695981039346656037ull;

	for (const Record &record : records) {
		float values[12] {};
		std::copy(record.motors.begin(), record.motors.end(), values);
		std::memcpy(values + 4, &record.position, 12);
		std::memcpy(values + 7, &record.attitude, 16);
		values[11] = record.armed;

		for (std::size_t i = 0; i < sizeof(values); i++) {
			hash = (hash ^ reinterpret_cast<const unsigned char *>(values)[i]) * 1099511628211ull;
		}
	}

	return hash;
}

int main(int argc, char **argv)
{
	const int flights = argc > 2 ? atoi(argv[2]) : 5;
	const Time end = std::chrono::seconds(argc > 3 ? atoi(argv[3]) : 40);
	const bool sih = std::getenv("SIH") != nullptr;
	std::vector<Record> first;
	int identical = 0;

	for (int flight = 0; flight < flights; flight++) {
		Config config;
		config.px4 = argv[1];
		config.airframe = !sih ? "none_iris" : std::string{std::getenv("SIH")} == "1" ? "sihsim_quadx" : std::getenv("SIH");
		config.network = std::getenv("NETWORK") != nullptr;
		config.parameters = {{"MIS_TAKEOFF_ALT", 5.f}};

		if (std::getenv("LOG") == nullptr) { config.parameters.push_back({"SDLOG_BACKEND", 0}); }

		if (flight > 0 && std::getenv("OTHER_CPU") != nullptr) { // the C library then takes its variants for processors without FMA
#if defined(__linux__)
			setenv("GLIBC_TUNABLES", "glibc.cpu.hwcaps=-FMA,-AVX2,-AVX2_Usable,-FMA_Usable", 1);
#endif
		}

		Autopilot autopilot;
		Quadrotor vehicle;
		vehicle.set_wind(3.f, -2.f);

		const auto begin = std::chrono::steady_clock::now();

		if (const Status status = autopilot.start(config); !status) { std::printf("%s\n", status.text().c_str()); return 1; }

		const auto started = std::chrono::steady_clock::now();
		std::vector<Record> records;
		bool ordered = false, landing = false;
		long armed_at = -1;

		for (Time time = 4ms; time <= end; time += 4ms) {
			const Status status = sih ? autopilot.step(time) : autopilot.step(time, vehicle.sensors());

			if (!status) { std::printf("%s\n", status.text().c_str()); return 1; }

			vehicle.advance(4ms, autopilot.actuators());
			const State &state = autopilot.state();
			const Actuators &actuators = autopilot.actuators();
			records.push_back({{actuators.output[0], actuators.output[1], actuators.output[2], actuators.output[3]}, state.position, state.attitude, state.armed});

			if (state.armed && armed_at < 0) { armed_at = static_cast<long>(records.size()); }

			if (!ordered && state.ready_to_arm && time > 6s) {
				autopilot.send(takeoff());
				autopilot.send(arm());
				ordered = true;

			} else if (!landing && time > 25s) {
				autopilot.send(land());
				landing = true;
			}
		}

		const auto milliseconds = [](std::chrono::steady_clock::duration time) { return std::chrono::duration<double, std::milli>(time).count(); };
		const auto flown = std::chrono::steady_clock::now();
		std::printf("start %.0f ms, %.0f us for a step. ", milliseconds(started - begin), milliseconds(flown - started) * 1e3 / static_cast<double>(records.size()));

		if (first.empty()) {
			first = records;
			std::printf("flight 0: armed at step %ld, height %.2f m at 24 s, fingerprint %016llx\n", armed_at,
				    static_cast<double>(-records[std::min<std::size_t>(records.size() - 1, 6000)].position.z), fingerprint(records));
			continue;
		}

		std::size_t equal = 0, difference = records.size();
		float largest = 0.f, distance = 0.f;

		for (std::size_t i = 0; i < records.size(); i++) {
			if (same(records[i], first[i])) { equal++; } else { difference = std::min(difference, i); }

			for (int m = 0; m < 4; m++) { largest = std::max(largest, std::abs(records[i].motors[m] - first[i].motors[m])); }

			distance = std::max(distance, std::hypot(records[i].position.x - first[i].position.x, records[i].position.y - first[i].position.y, records[i].position.z - first[i].position.z));
		}

		if (equal == records.size()) {
			identical++;
			std::printf("flight %d: all %zu steps identical\n", flight, records.size());

		} else {
			std::printf("flight %d: armed at %ld, the same up to step %zu of %zu, %zu identical, motors differ by up to %.3f, position by %.3f m\n", flight, armed_at, difference,
				    records.size(), equal, static_cast<double>(largest), static_cast<double>(distance));
		}
	}

	std::printf("%d of %d flights identical to the first\n", identical, flights - 1);
	return 0;
}
