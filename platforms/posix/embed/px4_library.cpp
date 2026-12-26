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
 * @file px4_library.cpp
 *
 * px4 as a library: what main() is for the px4 program, this is for a program that
 * PX4 is a part of. One PX4 for each process, as long as the process lives: it uses the
 * working directory and the environment of the process as px4 does. Its output goes to a file.
 * It starts no other process, for systems where a program must not.
 */

#include "socket_host.h"
#include "../src/px4/common/px4_instance.h"

#include <unistd.h>

static std::atomic<bool> has_ended{false};

/**
 * Runs PX4 in the calling thread, until the simulation program closes the connection. After
 * that PX4's threads sleep, because its time stands still.
 *
 * @param address of the program, as in PX4_SIM_HOST
 * @return 0, or an error after a message
 */
#if defined(_WIN32)
extern "C" __declspec(dllexport) int px4_sitl_run(
#else
extern "C" __attribute__((visibility("default"))) int px4_sitl_run(
#endif
	int number, const char *data_path, const char *working_directory, const char *address)
{
	static SocketHost host;
	Px4Instance::Options options;
	options.number = number;
	options.data_path = data_path;
	options.working_directory = working_directory;
	options.has_own_shell = true;
	options.binary_path = std::string{data_path} + "/../bin"; // px4-alias.sh

	px4_daemon::Server::set_log(fopen((std::string{working_directory} + "/px4.log").c_str(), "w"));
	setvbuf(px4_daemon::Server::get_log(), nullptr, _IOLBF, BUFSIZ);

	if (!host.connect(address, [] { has_ended = true; })) {
		return -1;
	}

	Px4Instance px4{options};
	const int ret = px4.start();

	if (ret == 0) {
		host.set_ready();

		while (!has_ended) {
			::usleep(10000);
		}
	}

	return ret;
}
