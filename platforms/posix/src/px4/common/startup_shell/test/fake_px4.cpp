/****************************************************************************
 *
 *   Copyright (c) 2026 PX4 Development Team. All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 *
 * 1. Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 * 2. Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in
 *    the documentation and/or other materials provided with the
 *    distribution.
 * 3. Neither the name PX4 nor the names of its contributors may be
 *    used to endorse or promote products derived from this software
 *    without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS
 * "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT
 * LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS
 * FOR A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE
 * COPYRIGHT OWNER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT,
 * INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING,
 * BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS
 * OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED
 * AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT
 * LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN
 * ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE
 * POSSIBILITY OF SUCH DAMAGE.
 *
 ****************************************************************************/

/**
 * @file fake_px4.cpp
 */

#include "fake_px4.h"

#include <cstdlib>
#include <fstream>
#include <map>
#include <sstream>
#include <unistd.h>

namespace
{

std::string environment(const char *name)
{
	const char *const value = getenv(name);
	return value != nullptr ? value : "";
}

using Parameters = std::map<std::string, std::string>;

/** The parameter command, with the answers on which the startup scripts depend. */
int param(const std::vector<std::string> &words, int output)
{
	Parameters parameters{{"EKF2_EN", "1"}, {"SDLOG_BACKEND", "3"}, {"SIM_BAT_DRAIN", "60"}, {"MNT_MODE_IN", "-1"}, {"IMU_GYRO_CAL_EN", "1"}};
	std::ifstream input(environment("FAKE_PX4_PARAMETERS"));
	std::string name;
	std::string value;

	while (input >> name >> value) { parameters[name] = value; }

	std::vector<std::string> operands;

	for (size_t i = 2; i < words.size(); ++i) {
		if (words[i] != "-s" && words[i] != "-q") { operands.push_back(words[i]); }
	}

	const std::string verb = words.size() > 1 ? words[1] : "";
	name = operands.empty() ? "" : operands[0];
	value = parameters.count(name) > 0 ? parameters[name] : "0";

	if (verb == "set" || verb == "set-default") {
		if (operands.size() < 2) { return 1; }

		parameters[name] = operands[1];
		std::ofstream file(environment("FAKE_PX4_PARAMETERS"));

		for (const auto &parameter : parameters) { file << parameter.first << ' ' << parameter.second << '\n'; }

	} else if (verb == "compare" || verb == "greater") {
		for (size_t i = 1; i < operands.size(); ++i) {
			const double difference = atof(value.c_str()) - atof(operands[i].c_str());

			if (verb == "greater" ? difference > 0. : !(difference < 0.) && !(difference > 0.)) { return 0; }
		}

		return 1;

	} else if (verb == "show") {
		return write(output, value.data(), value.size()) == ssize_t(value.size()) ? 0 : 1;
	}

	return 0;
}

} // namespace

bool run_fake_px4(const std::vector<std::string> &words, int output, int &status)
{
	if (words[0].compare(0, 4, "px4-") != 0) { return false; }

	// The real client joins its arguments, and the server splits them at white space
	std::string line = words[0].substr(4);

	for (size_t i = words.size() > 2 && words[1] == "--instance" ? 3 : 1; i < words.size(); ++i) { line += " " + words[i]; }

	std::istringstream input(line);
	std::vector<std::string> arguments;
	std::ifstream commands(environment("FAKE_PX4_COMMANDS"));
	std::string word;
	bool exists = false;

	while (input >> word) { arguments.push_back(word); }

	while (commands >> word) { exists = exists || word == arguments[0]; }

	if (!exists) { return false; }

	std::string call = arguments[0];

	for (size_t i = 1; i < arguments.size(); ++i) { call += " " + arguments[i]; }

	std::ofstream(environment("FAKE_PX4_LOG"), std::ios::app) << call + "\n";

	// Without a log, there is nothing to replay
	const std::string failures = environment("FAKE_PX4_FAILURES") + "|replay tryapplyparams|";
	status = failures.find(call + "|") != std::string::npos ? 1 : arguments[0] == "param" ? param(arguments, output) : 0;
	return true;
}
