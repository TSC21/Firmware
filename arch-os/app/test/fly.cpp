/** The flight of the recording without the app, on Linux: fly PX4 ETC_FOLDER WORK_FOLDER STATES NORTH EAST NORTH EAST. Prints what one would see, and writes it for preview.cpp */
#include "../cpp/flight.hpp"

#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <thread>

int main(int argc, char **argv)
{
	if (argc < 4) { return 64; }

	Flight flight(argv[1], argv[2], argv[3]);
	const auto start = std::chrono::steady_clock::now();
	float landed_s = 0.f, ready_s = 0.f;
	int phase = 0;
	std::string text;
	FILE *states = argc > 4 ? fopen(argv[4], "w") : nullptr;
	const auto point = [&](int i) { return argc > i ? static_cast<float>(atof(argv[i])) : 0.f; };
	const auto go = [&](float north, float east) { flight.go_to(north, east); if (states) { fprintf(states, "target %f %f\n", north, east); } };

	for (int i = 0; i < 2000 && landed_s < 2.f; i++) {
		std::this_thread::sleep_until(start + std::chrono::milliseconds(20 * i));
		const Flight::State s = flight.state();
		const float wall_s = std::chrono::duration<float>(std::chrono::steady_clock::now() - start).count();
		const float *q = s.attitude.data(), tilt_deg = std::acos(1.f - 2.f * (q[1] * q[1] + q[2] * q[2])) * 57.3f,
			     yaw_deg = std::atan2(2 * (q[0] * q[3] + q[1] * q[2]), 1 - 2 * (q[2] * q[2] + q[3] * q[3])) * 57.3f;

		if (states) {
			fprintf(states, "state %f %d %f %f", wall_s, s.in_the_air, s.height_m, s.simulated_s);

			for (float value : s.position_ned_m) { fprintf(states, " %f", value); }

			for (float value : s.attitude) { fprintf(states, " %f", value); }

			for (float value : s.motors) { fprintf(states, " %f", value); }

			fprintf(states, " %s\n", s.text.c_str());
		}

		if (i % 12 == 0 || s.text != text) {
			printf("%5.1f s  sim %5.1f s  %4.1fx  %-18s h %5.2f  n %5.2f  e %5.2f  tilt %4.1f  yaw %6.1f  motors %.2f %.2f %.2f %.2f\n", wall_s,
			       s.simulated_s, s.pace, s.text.c_str(), s.height_m,
			       s.position_ned_m[0], s.position_ned_m[1], tilt_deg, yaw_deg, s.motors[0], s.motors[1], s.motors[2], s.motors[3]);
		}

		text = s.text;

		if (phase == 0 && s.can_take_off) { ready_s = wall_s; phase = 1; }

		if (phase == 1 && wall_s > ready_s + 1.f) { printf("--- take off\n"); flight.take_off(); phase = 2; }

		if (phase == 2 && s.text != "Hold") { ready_s = wall_s; }

		if (phase == 2 && wall_s > ready_s + 1.f) { go(point(5), point(6)); phase = 3; ready_s = wall_s; }

		if (phase == 3 && wall_s > ready_s + 3.6f) { go(point(7), point(8)); phase = 4; ready_s = wall_s; }

		if (phase == 4 && wall_s > ready_s + 3.8f) { printf("--- land\n"); flight.land(); phase = 5; }

		if (phase == 5 && !s.in_the_air) { landed_s += 0.02f; }
	}

	if (states) { fclose(states); }

	printf("PX4 was ready %.2f s after its start\n", flight.state().boot_s);
	return 0;
}
