/* The simulation as a library of an app: the same source as the program one_vehicle */
#include <jni.h>
#include <cstdio>
#include <string>
#include <unistd.h>
#define main one_vehicle_main
#include "../prototype/one_vehicle.cpp"
#undef main

static std::string text(JNIEnv *env, jstring s) { const char *c = env->GetStringUTFChars(s, nullptr); const std::string r = c; env->ReleaseStringUTFChars(s, c); return r; }

extern "C" JNIEXPORT jint JNICALL Java_org_px4_archos_Main_fly(JNIEnv *env, jclass, jstring px4, jstring etc, jstring folder, jstring path, jstring output, jint seconds)
{
	setenv("PATH", (text(env, path) + ":/system/bin").c_str(), 1); // px4-alias.sh is in this folder
	std::string p = text(env, px4), e = text(env, etc), f = text(env, folder);

	if (seconds > 0) { // two vehicles on the ground, stepped until somebody ends the app
		px4_sitl::Vehicle a, b; px4_sitl::Config c; c.px4 = p; c.etc = e; c.folder = f + "-a"; if (!a.start(c)) { return 1; } c.folder = f + "-b"; c.instance = 1; if (!b.start(c)) { return 1; }
		Quadrotor qa, qb; px4_sitl::Actuators aa, ab;
		for (int i = 0; i < seconds * 250; i++) { if (!a.step(qa.measure(), aa) || !b.step(qb.measure(), ab)) { return 1; } qa.move(aa); qb.move(ab); usleep(3000); }
		return 0;
	}

	freopen(text(env, output).c_str(), "w", stdout);
	char *argv[] {const_cast<char *>("one_vehicle"), &p[0], &e[0], &f[0], nullptr};
	const int result = one_vehicle_main(4, argv);
	fflush(stdout);
	return result;
}
