/** Each of these mistakes has to stop the compiler. MISTAKE=0 has none. See mistakes in the report */

#include <px4/parameters.hpp>
#include <px4/sitl.hpp>
#include <px4/topics/vehicle_attitude.h>
#include <px4/topics/vehicle_local_position.h>

using namespace std::chrono_literals;

void fly(px4::Sitl &sitl)
{
	const px4::Sensors::Imu imu{{0.f, 0.f, -9.81f}, {0.f, 0.f, 0.f}};
	px4::Sensors sensors{sitl.time() + 4ms, imu};
	auto position = sitl.subscribe(px4::topic::vehicle_local_position).value();
	auto sent = sitl.advertise(px4::topic::vehicle_attitude).value();
	sensors.mag_gauss = px4::Frd{0.2f, 0.f, 0.4f};
	sitl.set(px4::param::MAV_SYS_ID, 3).value();
#if MISTAKE == 1
	sensors.mag_gauss = px4::Ned {0.2f, 0.f, 0.4f}; // a vector of the world for one of the vehicle
#elif MISTAKE == 2
	sensors.time = std::chrono::system_clock::now(); // the clock of the computer
#elif MISTAKE == 3
	sensors.time = std::chrono::steady_clock::now();
#elif MISTAKE == 4
	px4::Sensors without_imu {sitl.time() + 4ms}; // a step without IMU
#elif MISTAKE == 5
	(void)sitl.set(px4::param::MAV_SYS_ID, 2.5f); // a fraction for a whole number
#elif MISTAKE == 6
	(void)sitl.set(px4::param::MIS_TAKEOF_ALT, 5.f); // no such parameter
#elif MISTAKE == 7
	(void)sent.publish(position.get()); // a position as an attitude
#elif MISTAKE == 8
	std::printf("%f\n", double(position->lat)); // the message has no such field
#elif MISTAKE == 9
	px4::Sitl second = sitl; // two owners
#elif MISTAKE == 10
	sitl.step(sensors); // nobody looks at the result
#elif MISTAKE == 11
	sensors.time = px4::Time {4000}; // 4000 of what?
#elif MISTAKE == 12
	sitl.arm(); // nobody looks at the answer
#endif
	(void)sitl.step(sensors);
}
