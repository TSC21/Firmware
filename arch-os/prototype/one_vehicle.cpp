/** A physics loop with one vehicle: take off, hover for five seconds, land.   one_vehicle PX4 ETC_FOLDER WORK_FOLDER */
#include "px4_sitl.hpp"
#include "quadrotor.hpp"

#include <algorithm>
#include <cstdio>

int main(int argc, char **argv)
{
	if (argc < 4) { return 64; }

	px4_sitl::Config config;
	config.px4 = argv[1];
	config.etc = argv[2];
	config.folder = argv[3];
	config.model = "none_iris";
	config.network = false;
	config.in_this_process = config.px4.find("px4_main") != std::string::npos; // the library in the place of the program

	px4_sitl::Vehicle vehicle;
	const px4_sitl::Result started = vehicle.start(config);

	if (!started) {
		printf("%s\n", started.text.c_str());
		return 1;
	}

	Quadrotor quadrotor;
	px4_sitl::Actuators actuators;
	px4_sitl::Command takeoff, land;
	double hover_s = 0., top_m = 0.;
	bool landing = false;

	for (int step = 0; step < 25000 && !(landing && !actuators.armed); step++) {
		const px4_sitl::Result result = vehicle.step(quadrotor.measure(), actuators);

		if (!result) {
			printf("step %d: %s\n", step, result.text.c_str());
			return 1;
		}

		quadrotor.move(actuators);
		top_m = std::max(top_m, quadrotor.height_m());
		hover_s += quadrotor.height_m() > 2. ? Quadrotor::DT : 0.;

		// PX4 refuses until its estimator is ready, which takes a few seconds of simulated time
		if (!actuators.armed && !landing && step % 1250 == 1249) {
			takeoff = vehicle.run("commander takeoff");

		} else if (hover_s > 5. && !landing) {
			land = vehicle.run("commander land");
			landing = true;
		}
	}

	const bool good = landing && !actuators.armed && std::fabs(top_m - 2.5) < 0.3 && std::fabs(quadrotor.height_m()) < 0.3;
	printf("%s: climbed to %.2f m, landed at %.2f m, after %.1f s of simulated time\n", good ? "good" : "BAD", top_m, quadrotor.height_m(), actuators.time_us * 1e-6 - 1.);
	return good ? 0 : 1;
}
