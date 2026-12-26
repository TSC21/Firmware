/**
 * What a game engine does with four vehicles: every frame it moves simulated time by the length of the
 * frame and draws the vehicles where they are. An error of one vehicle is not one of the game.
 *
 *     game_engine WORK_DIR [process|library]
 */

#include <px4/sitl.hpp>
#include <px4/topics/vehicle_attitude.h>
#include <px4/topics/vehicle_local_position.h>

#include <cstring>
#include <thread>

using namespace std::chrono_literals;

/** One vehicle in the game. PX4's own simulator flies it, the engine shows it */
class Drone
{
public:
	Drone(px4::Sitl sitl, float east_m) :
		_sitl(std::move(sitl)),
		_position(_sitl.subscribe(px4::topic::vehicle_local_position_groundtruth).value()),
		_attitude(_sitl.subscribe(px4::topic::vehicle_attitude_groundtruth).value()),
		_east_m(east_m)
	{
	}

	bool begin(px4::Time time)
	{
		_has_begun = !_has_failed && _sitl.time() < time;
		return _has_begun && check(_sitl.begin_step());
	}

	void end()
	{
		if (_has_begun && !_has_failed && check(_sitl.end_step())) {
			while (_position.update()) {}

			while (_attitude.update()) {}
		}
	}

	void take_off()
	{
		if (!_takeoff.is_accepted() && !_takeoff.is_pending()) {
			if (auto request = _sitl.takeoff()) {
				_takeoff = *request;
			}
		}
	}

	/** Unreal: x north, y east, z up, in cm */
	std::array<float, 3> unreal_position() const { return {_position->x * 100.f, (_position->y + _east_m) * 100.f, -_position->z * 100.f}; }

	bool has_failed() const { return _has_failed; }

private:
	template<typename T>
	bool check(const px4::Result<T> &result)
	{
		if (!result && !_has_failed) {
			std::printf("a drone is out of the game: %s\n", result.error().text.c_str());
			_has_failed = true;
		}

		return !_has_failed;
	}

	px4::Sitl _sitl;
	px4::Subscription<px4::vehicle_local_position_s> _position;
	px4::Subscription<px4::vehicle_attitude_s> _attitude;
	px4::Request _takeoff{};
	float _east_m;
	bool _has_begun{false};
	bool _has_failed{false};
};

class Game
{
public:
	Game(const std::string &work_dir, px4::Sitl::Where where)
	{
		for (unsigned i = 0; i < 4; i++) {
			px4::Sitl::Options options;
			options.model = "sihsim_quadx";
			options.instance = i;
			options.work_dir = work_dir + "/drone" + std::to_string(i);
			options.where = where;

			if (auto sitl = px4::Sitl::start(options)) {
				_drones.emplace_back(*std::move(sitl), 3.f * static_cast<float>(i));

			} else {
				std::printf("drone %u does not start: %s\n", i, sitl.error().text.c_str());
			}
		}
	}

	/** Once for each frame, on whatever thread the engine likes */
	void tick(std::chrono::duration<float> frame)
	{
		_time += std::chrono::duration_cast<px4::SimClock::duration>(frame);

		for (bool is_behind = true; is_behind;) { // a frame of 16.7 ms has four or five steps of 4 ms
			is_behind = false;

			for (Drone &drone : _drones) { is_behind |= drone.begin(_time); } // all compute at the same time

			for (Drone &drone : _drones) { drone.end(); }
		}
	}

	std::vector<Drone> &drones() { return _drones; }

private:
	std::vector<Drone> _drones{};
	px4::Time _time{};
};

int main(int argc, char **argv)
{
	Game game{argc > 1 ? argv[1] : "game", argc > 2 && argv[2][0] == 'l' ? px4::Sitl::Where::ThisProcess : px4::Sitl::Where::Process};
	const bool is_paced = argc > 3 && std::strcmp(argv[3], "real") == 0;
	std::vector<double> frame_ms;
	auto next_frame = std::chrono::steady_clock::now();

	for (int frame = 0; frame < 20 * 60; frame++) {
		const auto start = std::chrono::steady_clock::now();
		game.tick(1.f / 60.f * 1s);
		frame_ms.push_back(std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - start).count());

		if (frame > 5 * 60 && frame % 60 == 0) {
			for (Drone &drone : game.drones()) { drone.take_off(); }
		}

		if (is_paced) { std::this_thread::sleep_until(next_frame += 16667us); }
	}

	bool is_good = game.drones().size() == 4;

	for (Drone &drone : game.drones()) {
		const auto [x, y, z] = drone.unreal_position();
		std::printf("x %.0f y %.0f z %.0f cm\n", double(x), double(y), double(z));
		is_good = is_good && !drone.has_failed() && z > 200.f;
	}

	std::sort(frame_ms.begin(), frame_ms.end());
	std::printf("PX4 takes %.2f ms of a frame of 16.67 ms (median), 99 %% of the frames less than %.2f ms\n", frame_ms[frame_ms.size() / 2],
		    frame_ms[frame_ms.size() * 99 / 100]);
	return is_good ? 0 : 1;
}
