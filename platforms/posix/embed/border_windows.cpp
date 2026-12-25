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
 * @file border_windows.cpp
 *
 * The border on Windows, where PX4 uses the POSIX layer in place of the C
 * library. The layer leaves the process alone when it knows that this belongs
 * to somebody else.
 */

#include "border.h"

#include <px4_posix/descriptors.h>
#include <px4_posix/host.h>
#include <px4_posix/threads.h>

#include <algorithm>
#include <exception>

#include <errno.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include <windows.h>

namespace
{

border::Settings settings{};
border::LogStream outputs[2] {}; ///< stdout and stderr

void write_output(void *, int fd, const char *data, size_t size)
{
	outputs[fd - STDOUT_FILENO].write(data, size);
}

std::vector<pthread_t> get_threads()
{
	std::vector<pthread_t> threads(px4_posix_get_threads(nullptr, 0) + 10); // more may start in between
	const int count = px4_posix_get_threads(threads.data(), static_cast<int>(threads.size()));
	threads.resize(std::min<size_t>(count, threads.size()));
	return threads;
}

/** PX4 ends, the program goes on: exit(), abort() or a signal that nobody handles */
[[noreturn]] void end_px4(void *, int status)
{
	border::log(status == 128 + SIGABRT ? "PX4 has aborted" : "PX4 has ended");

	if (settings.ended) {
		settings.ended();
	}

	for (const pthread_t thread : get_threads()) {
		if (pthread_equal(thread, pthread_self())) {
			px4_posix_end_thread();
		}
	}

	RaiseFailFastException(nullptr, nullptr, 0); // a thread of the program
	px4_posix_end_thread(); // not reached
}

/** In place of the function of the C++ runtime, which calls abort() of the C runtime and ends the program */
[[noreturn]] void terminate()
{
	border::log_exception();
	px4_posix_abort();
}

} // namespace

namespace border
{

int open(const Settings &new_settings)
{
	static const px4_posix_host host{nullptr, write_output, end_px4};
	static std::vector<char *> variables;

	settings = new_settings;
	px4_posix_set_host(&host);
	std::set_terminate(terminate);

	for (std::string &variable : settings.environment) {
		variables.push_back(&variable[0]);
	}

	variables.push_back(nullptr);
	environ = variables.data();
	signal(SIGCONT, [](int) {}); // for wake_sleepers()

	if (chdir(settings.work_dir.c_str()) != 0) {
		return errno;
	}

	open_log(settings);
	setvbuf(stdout, nullptr, _IOLBF, BUFSIZ); // each line at once, as on a terminal
	return 0;
}

void close()
{
	fflush(stdout);
	fflush(stderr);
	close_log();
	px4_posix_release();
	px4_posix_release_threads();
}

void wake_sleepers()
{
	for (const pthread_t thread : get_threads()) {
		pthread_kill(thread, SIGCONT);
	}
}

int running_threads(const char *without)
{
	int count = 0;

	for (const pthread_t thread : get_threads()) {
		char name[16] {};
		pthread_getname_np(thread, name, sizeof(name));
		count += !pthread_equal(thread, pthread_self()) && (without == nullptr || strncmp(name, without, strlen(without)) != 0);
	}

	return count;
}

std::string running_thread_names()
{
	std::string names;

	for (const pthread_t thread : get_threads()) {
		char name[16] {};
		pthread_getname_np(thread, name, sizeof(name));
		names += names.empty() ? name : (std::string{", "} + name);
	}

	return names;
}

bool cancel_threads(const std::string &name)
{
	bool is_running = false;

	for (const pthread_t thread : get_threads()) {
		char present_name[16] {};

		if (pthread_getname_np(thread, present_name, sizeof(present_name)) == 0
		    && strncmp(present_name, name.c_str(), std::min<size_t>(name.size(), sizeof(present_name) - 1)) == 0) {
			pthread_cancel(thread);
			is_running = true;
		}
	}

	return is_running;
}

void join_threads(const pthread_t *except)
{
	// Until Windows has forgotten them. The layer keeps what is left of them until close()
	while (px4_posix_get_threads(nullptr, 0) > (except != nullptr ? 1 : 0)) {
		usleep(1000);
	}
}

} // namespace border
