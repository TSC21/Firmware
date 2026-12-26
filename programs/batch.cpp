/**
 * A batch of many independent flights: how much wind does the hover take?
 *
 *     batch WORK_DIR [FLIGHTS] [AT_THE_SAME_TIME] [process|library]
 */

#include <px4/parameters.hpp>
#include <px4/sitl.hpp>
#include <px4/topics/vehicle_local_position.h>

#include <atomic>
#include <thread>

using namespace std::chrono_literals;

struct Flight {
	float wind_m_s;
	float drift_m{NAN};
	std::string error{};
};

static px4::Result<float> fly(const px4::Sitl::Options &options, float wind_m_s)
{
	auto sitl = px4::Sitl::start(options);

	if (!sitl) { return sitl.error(); }

	if (auto set = sitl->set(px4::param::SIH_WIND_N, wind_m_s); !set) { return set.error(); }

	auto position = sitl->subscribe(px4::topic::vehicle_local_position_groundtruth);

	if (!position) { return position.error(); }

	px4::Request takeoff;
	float drift_m = 0.f;

	while (sitl->time() < px4::Time{30s}) {
		if (auto outputs = sitl->step(); !outputs) { return outputs.error(); }

		if (sitl->time() > px4::Time{5s} && !takeoff.is_accepted() && !takeoff.is_pending()) {
			auto request = sitl->takeoff();

			if (!request) { return request.error(); }

			takeoff = *request;
		}

		while (position->update()) { drift_m = std::max(drift_m, std::hypot(position->get().x, position->get().y)); }
	}

	return drift_m;
}

int main(int argc, char **argv)
{
	const std::string work_dir = argc > 1 ? argv[1] : "batch";
	std::vector<Flight> flights(argc > 2 ? std::stoul(argv[2]) : 100);
	std::vector<std::thread> threads(argc > 3 ? std::stoul(argv[3]) : 4);
	std::atomic<size_t> next{0};
	const auto start = std::chrono::steady_clock::now();

	for (size_t worker = 0; worker < threads.size(); worker++) {
		threads[worker] = std::thread{[ &, worker] {
				px4::Sitl::Options options;
				options.model = "sihsim_quadx";
				options.instance = static_cast<unsigned>(worker);
				options.work_dir = work_dir + std::to_string(worker);
				options.where = argc > 4 && argv[4][0] == 'l' ? px4::Sitl::Where::ThisProcess : px4::Sitl::Where::Process;

				for (size_t i = next++; i < flights.size(); i = next++)
				{
					flights[i].wind_m_s = 10.f * static_cast<float>(i) / static_cast<float>(flights.size());
					auto drift = fly(options, flights[i].wind_m_s);

					if (drift) { flights[i].drift_m = *drift; } else { flights[i].error = drift.error().text; }
				}
			}};
	}

	for (std::thread &thread : threads) { thread.join(); }

	const double seconds = std::chrono::duration<double>(std::chrono::steady_clock::now() - start).count();
	size_t good = 0;

	for (const Flight &flight : flights) {
		good += flight.error.empty();

		if (!flight.error.empty()) { std::printf("wind %.1f m/s: %s\n", double(flight.wind_m_s), flight.error.c_str()); }
	}

	std::printf("%zu of %zu flights of 30 s in %.1f s, %.0f times real time. Drift %.2f m without wind, %.2f m in %.1f m/s\n", good,
		    flights.size(),
		    seconds, 30. * double(flights.size()) / seconds, double(flights.front().drift_m), double(flights.back().drift_m),
		    double(flights.back().wind_m_s));
	return good == flights.size() ? 0 : 1;
}
