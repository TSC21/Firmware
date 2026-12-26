/**
 * Is a flight the same when it is flown again? Compares the estimate and the outputs of every step, bit for bit.
 *
 *     repeat WORK_DIR process|library [FLIGHTS] [TAKEOFF_STEP]
 */

#include "../programs/quadrotor.hpp"

#include <px4/topics/sensor_combined.h>
#include <px4/topics/vehicle_attitude.h>
#include <px4/topics/vehicle_local_position.h>

#include <cstring>

using namespace std::chrono_literals;

struct Record {
	px4::vehicle_attitude_s attitude{};
	px4::vehicle_local_position_s position{};
	std::array<float, 16> outputs{};
	bool armed{false};
};

static std::vector<Record> fly(const px4::Sitl::Options &options, int takeoff_step)
{
	px4::Sitl sitl = px4::Sitl::start(options).value();
	auto attitude = sitl.subscribe(px4::topic::vehicle_attitude).value();
	auto position = sitl.subscribe(px4::topic::vehicle_local_position).value();
	Quadrotor quadrotor;
	px4::Outputs outputs;
	std::vector<Record> records;

	for (int step = 0; step < 6000; step++) {
		if (step == takeoff_step) { (void)sitl.takeoff().value(); }

		quadrotor.move(outputs.actuator, 0.004f);
		outputs = sitl.step(quadrotor.measure(sitl.time() + 4ms)).value();
		attitude.update();
		position.update();
		records.push_back({attitude.get(), position.get(), outputs.actuator, outputs.armed});
	}

	return records;
}

int main(int argc, char **argv)
{
	px4::Sitl::Options options;
	options.model = "none_iris";
	options.where = argv[2][0] == 'p' ? px4::Sitl::Where::Process : px4::Sitl::Where::ThisProcess;
	const int flights = argc > 3 ? std::stoi(argv[3]) : 3;
	std::vector<Record> first;

	for (int flight = 0; flight < flights; flight++) {
		options.work_dir = std::string{argv[1]} + std::to_string(flight);
		const std::vector<Record> records = fly(options, argc > 4 ? std::stoi(argv[4]) : 1250);

		if (flight == 0) {
			first = records;
			continue;
		}

		int estimate = -1, output = -1, armed = -1, same = 0;
		float largest = 0.f;

		for (int step = 0; step < int(records.size()); step++) {
			const Record &a = first[size_t(step)], &b = records[size_t(step)];
			const bool same_estimate = std::memcmp(&a.attitude, &b.attitude, sizeof(a.attitude)) == 0
						   && std::memcmp(&a.position, &b.position, sizeof(a.position)) == 0;
			const bool same_outputs = a.outputs == b.outputs;
			same += same_estimate && same_outputs;

			if (!same_estimate && estimate < 0) { estimate = step; }

			if (!same_outputs && output < 0) { output = step; }

			if (b.armed && armed < 0) { armed = step; }

			for (size_t i = 0; i < 4; i++) { largest = std::max(largest, std::abs(a.outputs[i] - b.outputs[i])); }
		}

		std::printf("%s flight %d against the first: first different estimate at step %d, first different output at step %d, armed at step %d, %d of %zu steps the same, largest difference of a motor %.3f\n",
			    argv[2], flight, estimate, output, armed, same, records.size(), double(largest));
	}
}
