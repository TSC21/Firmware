/**
 * @file jni.cpp
 *
 * The bridge from MainActivity to the flight and to its picture. What belongs to the scene is called from the thread that draws.
 */
#include "../../cpp/flight.hpp"
#include "../../cpp/scene.hpp"

#include <android/log.h>
#include <jni.h>
#include <sys/socket.h>

#include <chrono>
#include <memory>

static std::unique_ptr<Flight> flight;
static std::unique_ptr<Scene> scene;

#define EXPORT(type, name) extern "C" JNIEXPORT type JNICALL Java_org_px4_sitl_flight_MainActivity_##name

/** Starts the simulation. @return the other end of its connection, for PX4 */
EXPORT(jint, start)(JNIEnv *, jclass)
{
	int ends[2];

	if (socketpair(AF_UNIX, SOCK_STREAM, 0, ends) != 0) { return -1; }

	px4_sitl::Options options;
	options.place = px4_sitl::Place::Connection;
	options.connection = ends[0];
	flight.reset(new Flight(options));
	return ends[1];
}

EXPORT(void, stop)(JNIEnv *, jclass) { flight.reset(); }

/** What PX4 says, for people. numbers: height in m, simulated time in s, seconds of simulated time in one second */
EXPORT(jstring, status)(JNIEnv *env, jclass, jfloatArray numbers)
{
	const Flight::State state = flight ? flight->state() : Flight::State{};
	const float values[3] {state.height_m, state.simulated_s, state.pace};
	env->SetFloatArrayRegion(numbers, 0, 3, values);
	return env->NewStringUTF(state.text.c_str());
}

static float seconds_since(std::chrono::steady_clock::time_point before) { return std::chrono::duration<float>(std::chrono::steady_clock::now() - before).count(); }

EXPORT(void, sceneBegins)(JNIEnv *, jclass) { scene.reset(new Scene); }

EXPORT(void, sceneChanges)(JNIEnv *, jclass, jint width, jint height) { scene->resize(width, height); }

EXPORT(void, sceneDraws)(JNIEnv *, jclass)
{
	static auto before = std::chrono::steady_clock::now();
	static std::array<float, 2> target{};
	static bool has_target = false;
	const auto now = std::chrono::steady_clock::now();
	const Flight::State state = flight ? flight->state() : Flight::State{};

	if (state.has_target && (!has_target || state.target_ned_m != target)) { scene->show_target(state.target_ned_m[0], state.target_ned_m[1]); }

	if (!state.has_target && has_target) { scene->hide_target(); }

	target = state.target_ned_m;
	has_target = state.has_target;
	scene->draw({state.position_ned_m, state.attitude, state.motors, state.in_the_air}, std::chrono::duration<float>(now - before).count());
	before = now;

	if (seconds_since(now) > 0.2f) { __android_log_print(ANDROID_LOG_INFO, "flight", "a picture took %.2f s", static_cast<double>(seconds_since(now))); }
}
