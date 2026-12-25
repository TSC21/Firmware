/** Is a flight repeatable?   repeat PX4 ETC_FOLDER WORK_FOLDER FLIGHTS [AT_A_TIME]
 *  The same flight again and again, every output of every step compared with the first one, bit by bit. */
#include "px4_sitl.hpp"
#include "quadrotor.hpp"

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <thread>

using Record = std::vector<px4_sitl::Actuators>;

static Record fly(const px4_sitl::Config &config, int steps)
{
	px4_sitl::Vehicle vehicle; Quadrotor body; px4_sitl::Actuators actuators; px4_sitl::Command command; Record record;
	const px4_sitl::Result started = vehicle.start(config);
	if (!started) { printf("%s\n", started.text.c_str()); return record; }
	for (int step = 0; step < steps && vehicle.step(body.measure(), actuators); step++) {
		body.move(actuators); record.push_back(actuators);
		if (step == 2500) { command = vehicle.run("commander takeoff"); }
	}
	return record;
}

int main(int argc, char **argv)
{
	if (argc < 5) { return 64; }
	const int flights = atoi(argv[4]), steps = 5000; std::vector<Record> records(static_cast<size_t>(flights));
	for (int i = 0; i < flights; i++) {
		px4_sitl::Config config; config.px4 = argv[1]; config.etc = argv[2]; config.folder = std::string(argv[3]) + "/repeat"; config.instance = 30; config.network = false;
#if !defined(_WIN32)
		(void)!system(("rm -rf '" + config.folder + "'").c_str()); // the same parameters and no old logs
#endif
		records[i] = fly(config, steps);
	}
	const Record &first = records[0]; const auto armed = [](const Record &r) { return std::find_if(r.begin(), r.end(), [](const px4_sitl::Actuators &a) { return a.armed; }) - r.begin(); };
	for (int i = 1; i < flights; i++) {
		size_t same = 0, different = 0; float largest = 0.f; const size_t n = std::min(first.size(), records[i].size());
		while (same < n && memcmp(&first[same].controls, &records[i][same].controls, sizeof(first[same].controls)) == 0 && first[same].armed == records[i][same].armed) { same++; }
		for (size_t s = same; s < n; s++) { float d = 0.f; for (int m = 0; m < 4; m++) { d = std::max(d, std::fabs(first[s].controls[m] - records[i][s].controls[m])); } different += d != 0.f; largest = std::max(largest, d); }
		printf("flight %d: identical for the first %zu of %zu steps, armed at step %td (first flight: %td); after that %zu steps differ, by %.4f of full thrust at most\n", i, same, n, armed(records[i]), armed(first), different, largest);
	}
	return 0;
}
