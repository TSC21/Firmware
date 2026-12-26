/** The bridge between MainActivity and the native code */
#include "flight.hpp"

#include <jni.h>
#include <cstdlib>
#include <memory>

static std::unique_ptr<Flight> flight;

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
	setenv("PATH", (text(env, bin) + ":/system/bin").c_str(), 1); // the startup script reads px4-alias.sh from there
	flight.reset(new Flight(text(env, px4), text(env, etc), text(env, folder)));
}

EXPORT(void, stop)(JNIEnv *, jclass) { flight.reset(); }
EXPORT(void, takeOff)(JNIEnv *, jclass) { flight->take_off(); }
EXPORT(void, land)(JNIEnv *, jclass) { flight->land(); }
EXPORT(void, goTo)(JNIEnv *, jclass, jfloat north_m, jfloat east_m) { flight->go_to(north_m, east_m); }
EXPORT(jstring, text)(JNIEnv *env, jclass) { return env->NewStringUTF(flight ? flight->state().text.c_str() : ""); }

/** north, east, down, w, x, y, z, four motors, height, time, pace, can take off, in the air */
EXPORT(void, state)(JNIEnv *env, jclass, jfloatArray to)
{
	if (!flight) { return; }

	const Flight::State s = flight->state();
	const float values[16] {s.position_ned_m[0], s.position_ned_m[1], s.position_ned_m[2], s.attitude[0], s.attitude[1], s.attitude[2], s.attitude[3],
				s.motors[0], s.motors[1], s.motors[2], s.motors[3], s.height_m, s.simulated_s, s.pace, s.can_take_off ? 1.f : 0.f, s.in_the_air ? 1.f : 0.f
			       };
	env->SetFloatArrayRegion(to, 0, 16, values);
}
