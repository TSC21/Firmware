/**
 * @file service.cpp
 *
 * PX4 in the process of the service. Its library ends the process when the app hangs up.
 */
#include "px4_library.h"

#include <jni.h>

#include <cstdio>
#include <string>
#include <unistd.h>
#include <vector>

static std::vector<char *> pointers_to(std::vector<std::string> &texts)
{
	std::vector<char *> pointers;

	for (std::string &text : texts) { pointers.push_back(text.data()); }

	pointers.push_back(nullptr);
	return pointers;
}

extern "C" JNIEXPORT void JNICALL Java_org_px4_sitl_flight_Px4Service_run(JNIEnv *env, jclass, jint connection, jstring from)
{
	const char *characters = env->GetStringUTFChars(from, nullptr);
	const std::string files = characters;
	env->ReleaseStringUTFChars(from, characters);
	freopen((files + "/px4.log").c_str(), "w", stdout);
	std::vector<std::string> arguments{files + "/bin/px4", "-d", "-w", files + "/vehicle", files + "/etc"}; // px4-alias.sh lies in bin
	std::vector<std::string> variables{
		"PX4_SIM_FD=" + std::to_string(connection), "PX4_SIM_MODEL=none_iris", "PX4_RUNTIME_DIR=.",
		"PX4_PARAM_MIS_TAKEOFF_ALT=2.0", "PX4_PARAM_MPC_TKO_RAMP_T=1.5", "PX4_PARAM_MPC_ACC_HOR=5", "PX4_PARAM_MPC_JERK_AUTO=10" // a lively flight
	};
	_exit(px4_sitl_run(arguments.size(), pointers_to(arguments).data(), pointers_to(variables).data())); // returns only if PX4 cannot start
}
