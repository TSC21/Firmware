/** flight.cpp, arch-judge: what the first two pull requests and the object are good for, without any topic.
 *  flight PX4 ETC WORK [VEHICLES] [FLIGHTS]: take off when PX4 is ready, hover for 5 s, land. All vehicles on one thread.
 *  Then: a program that is killed while its vehicles boot.   flight PX4 ETC WORK boot N */
#include "process.hpp"
#include "quadrotor.hpp"

#include <algorithm>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <thread>

using namespace px4_sitl;
using Clock = std::chrono::steady_clock;
static double ms_since(Clock::time_point t) { return std::chrono::duration<double, std::milli>(Clock::now() - t).count(); }

struct Drone {
	Vehicle px4; Quadrotor body; Actuators actuators; Command command;
	enum { Waiting, TakingOff, Hovering, Landing, Done } phase{Waiting};
	int since{0}; double top{0.}; bool failed{false}; int asked{0};

	/** Text is all that there is: "commander check" says whether PX4 is ready */
	void decide(int step)
	{
		if (phase == Waiting && step % 250 == 0) {
			if (step > 0 && command.ended() && command.output().find("check: OK") != std::string::npos) { command = px4.run("commander takeoff"); phase = TakingOff; since = step; }
			else if (command.ended()) { command = px4.run("commander check"); asked++; }
		}

		top = std::max(top, body.height_m());

		if (phase == TakingOff && body.height_m() > 1.8) { phase = Hovering; since = step; }

		if (phase == Hovering && step - since > 1250) { command = px4.run("commander land"); phase = Landing; }

		if (phase == Landing && !actuators.armed) { phase = Done; }
	}
};

int main(int argc, char **argv)
{
	if (argc < 4) { return 64; }

	Config config; config.px4 = argv[1]; config.etc = argv[2]; config.network = true; config.instance = 60;
	const std::string root = argv[3];

	if (argc > 5 && strcmp(argv[4], "boot") == 0) { // killed while its vehicles start. The child writes no list, so ask the system afterwards
		for (int i = 0; i < atoi(argv[5]); i++) {
			Stream ours, theirs; Process owner; Stream::create_pair(ours, theirs);
			make_folder(root + "/o"); if (!owner.start(argv[0], {argv[1], argv[2], root + "/o", "4", "1"}, {}, theirs, root + "/o/owner.log")) { return 1; }
			std::this_thread::sleep_for(std::chrono::milliseconds(20 + (i * 137) % 400)); owner.end(0);
		}
		printf("%s programs killed while their vehicles started\n", argv[5]); return 0;
	}

	const int vehicles = argc > 4 ? atoi(argv[4]) : 1, flights = argc > 5 ? atoi(argv[5]) : 1; int good = 0, all = 0; std::vector<double> starts, steps;

	for (int f = 0; f < flights; f++) {
		std::vector<Drone> drones(static_cast<size_t>(vehicles)); int step = 0;

		for (size_t i = 0; i < drones.size(); i++) {
			Config c = config; c.folder = root + "/" + std::to_string(i); c.instance += static_cast<int>(i); const auto t = Clock::now();
			const Result r = drones[i].px4.start(c); if (!r) { printf("start: %s\n", r.text.c_str()); return 1; }
			starts.push_back(ms_since(t));
		}

		for (; step < 30000 && std::any_of(drones.begin(), drones.end(), [](const Drone & d) { return d.phase != Drone::Done && !d.failed; }); step++) {
			const auto t = Clock::now();
			for (Drone &d : drones) { d.decide(step); if (!d.px4.begin_step(d.body.measure())) { d.failed = true; } }
			for (Drone &d : drones) { const Result r = d.px4.finish_step(d.actuators); if (!r) { printf("step %d: %s\n", step, r.text.c_str()); d.failed = true; } d.body.move(d.actuators); }
			steps.push_back(ms_since(t) * 1000.);
		}

		for (Drone &d : drones) { all++; const bool ok = d.phase == Drone::Done && d.top > 1.8 && d.body.height_m() < 0.3; good += ok; if (!ok) { printf("BAD flight: phase %d, top %.2f m, asked %d times\n", d.phase, d.top, d.asked); } }
		if (f == 0) { printf("first flight: landed after %.1f s of simulated time, top %.2f m, ready after asking %d times\n", step * 0.004, drones[0].top, drones[0].asked); }
	}

	std::sort(starts.begin(), starts.end()); std::sort(steps.begin(), steps.end());
	printf("%d of %d flights good, %d vehicle(s) at a time; start median %.0f ms, longest %.0f; one step of all: median %.0f us, 99 %% %.0f, longest %.0f\n", good, all, vehicles,
	       starts[starts.size() / 2], starts.back(), steps[steps.size() / 2], steps[steps.size() * 99 / 100], steps.back());
	return good != all;
}
