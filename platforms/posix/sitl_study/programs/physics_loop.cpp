/**
 * A physics loop with one vehicle: take off, hover, land.
 *
 *     physics_loop WORK_DIR [process|library]
 */

#include "quadrotor.hpp"

#include <px4/parameters.hpp>
#include <px4/topics/vehicle_local_position.h>

using namespace std::chrono_literals;

int main(int argc, char **argv)
{
	px4::Sitl::Options options;
	options.model = "none_iris";
	options.work_dir = argc > 1 ? argv[1] : "physics_loop";
	options.where = argc > 2 && argv[2][0] == 'l' ? px4::Sitl::Where::ThisProcess : px4::Sitl::Where::Process;

	px4::Sitl sitl = px4::Sitl::start(options).value();
	sitl.set(px4::param::MIS_TAKEOFF_ALT, 5.f).value();
	auto position = sitl.subscribe(px4::topic::vehicle_local_position).value();

	Quadrotor quadrotor;
	px4::Outputs outputs;
	px4::Request takeoff;
	px4::Request land;
	float highest = 0.f;

	for (px4::Time time{}; time < px4::Time{60s}; time += 4ms) {
		quadrotor.move(outputs.actuator, 0.004f);
		outputs = sitl.step(quadrotor.measure(time + 4ms)).value();
		position.update();
		highest = std::max(highest, quadrotor.height());

		if (time > px4::Time{5s} && !takeoff.is_accepted() && !takeoff.is_pending()) {
			takeoff = sitl.takeoff().value(); // again when PX4 says not yet

		} else if (time == px4::Time{35s}) {
			land = sitl.land().value();

		} else if (land.is_accepted() && !outputs.armed) {
			break;
		}
	}

	std::printf("climbed to %.2f m, PX4's estimate is %.2f m now, landed at %.2f m after %.1f s\n", double(highest), double(-position->z),
		    double(quadrotor.height()), std::chrono::duration<double>(sitl.time().time_since_epoch()).count());
	sitl.stop().value();
	return land.is_accepted() && highest > 4.5f && highest < 5.6f && std::abs(quadrotor.height()) < 0.2f ? 0 : 1;
}
