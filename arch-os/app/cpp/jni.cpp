/**
 * @file jni.cpp
 *
 * The bridge from MainActivity to the flight and to its picture. What belongs to the scene is called from the thread that draws.
 */
#include "flight.hpp"
#include "scene.hpp"

#include <android/log.h>
#include <jni.h>

#include <chrono>
#include <cstdlib>
#include <memory>
#include <string>

static std::unique_ptr<Flight> flight;
static std::unique_ptr<Scene> scene;

static std::string text(JNIEnv *env, jstring from)
{
	const char *characters = env->GetStringUTFChars(from, nullptr);
	const std::string result = characters;
	env->ReleaseStringUTFChars(from, characters);
	return result;
}

#define EXPORT(type, name) extern "C" JNIEXPORT type JNICALL Java_org_px4_sitl_flight_MainActivity_##name

EXPORT(void, start)(JNIEnv *env, jclass, jstring px4, jstring etc, jstring folder, jstring bin)
{
	setenv("PATH", (text(env, bin) + ":/system/bin").c_str(), 1); // PX4's startup script reads px4-alias.sh from there
	flight.reset(new Flight(text(env, px4), text(env, etc), text(env, folder)));
}

EXPORT(void, stop)(JNIEnv *, jclass) { flight.reset(); }

EXPORT(void, takeOff)(JNIEnv *, jclass) { flight->take_off(); }

EXPORT(void, land)(JNIEnv *, jclass) { flight->land(); }

/**
 * What PX4 says, for people. numbers: height in m, simulated time in s, time until ready in s, can take off, in the air, can fly to a
 * point, seconds of simulated time in one second */
EXPORT(jstring, status)(JNIEnv *env, jclass, jfloatArray numbers)
{
	const Flight::State state = flight ? flight->state() : Flight::State{};
	const float values[7] {state.height_m, state.simulated_s, state.boot_s, state.can_take_off ? 1.f : 0.f, state.in_the_air ? 1.f : 0.f, state.can_go ? 1.f : 0.f, state.pace};
	env->SetFloatArrayRegion(numbers, 0, 7, values);
	return env->NewStringUTF(state.text.c_str());
}

static float seconds_since(std::chrono::steady_clock::time_point before) { return std::chrono::duration<float>(std::chrono::steady_clock::now() - before).count(); }

EXPORT(void, sceneBegins)(JNIEnv *, jclass)
{
	const auto begin = std::chrono::steady_clock::now();
	scene.reset(new Scene);
	__android_log_print(ANDROID_LOG_INFO, "flight", "scene prepared in %.2f s", seconds_since(begin));
}

EXPORT(void, sceneChanges)(JNIEnv *, jclass, jint width, jint height) { scene->resize(width, height); }

EXPORT(void, sceneDraws)(JNIEnv *, jclass)
{
	static auto before = std::chrono::steady_clock::now();
	const auto now = std::chrono::steady_clock::now();
	const Flight::State state = flight ? flight->state() : Flight::State{};

	if (!state.in_the_air) { scene->hide_target(); } // it stays until the vehicle stands on it

	scene->draw({state.position_ned_m, state.attitude, state.motors, state.in_the_air}, std::chrono::duration<float>(now - before).count());
	before = now;

	if (seconds_since(now) > 0.2f) { __android_log_print(ANDROID_LOG_INFO, "flight", "a picture took %.2f s", seconds_since(now)); }
}

/** A tap on the ground sends the vehicle there */
EXPORT(void, sceneTapped)(JNIEnv *, jclass, jfloat x, jfloat y)
{
	float north_m, east_m;

	if (flight && flight->state().can_go && scene->ground_at(x, y, north_m, east_m)) {
		flight->go_to(north_m, east_m);
		scene->show_target(north_m, east_m);
	}
}
