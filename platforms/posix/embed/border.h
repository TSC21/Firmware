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
 * @file border.h
 *
 * What PX4 shares with the process it runs in: working folder, output, exit,
 * environment, signals and threads. Linux and macOS have it in border.cpp,
 * Windows in border_windows.cpp, and both have the log in log.cpp.
 */

#pragma once

#include <pthread.h>
#include <stddef.h>
#include <string>
#include <vector>

namespace border
{

struct Settings {
	std::string work_dir;
	std::vector<std::string> environment; ///< NAME=value
	void (*log)(void *user, const char *line);
	void *log_user;
	void (*ended)(); ///< PX4 code asked for the end of the process
};

/** @return 0 or an errno */
int open(const Settings &settings);

/** Close what open() opened. No PX4 thread may be running. */
void close();

/** Wake the threads that sleep in wall time because simulated time has not started yet. */
void wake_sleepers();

/**
 * Threads that PX4 created and that have not ended, except the calling one
 * @param without beginning of the names of threads that do not count, or null
 */
int running_threads(const char *without = nullptr);
std::string running_thread_names();

/**
 * Cancel the threads of a module
 * @param name beginning of their names, of which the first 15 characters count
 * @return true if one of them has not ended yet
 */
bool cancel_threads(const std::string &name);

/**
 * Wait until the threads have left the library for good and release them. They have to be at their end.
 * @param except a thread that goes on, or null
 */
void join_threads(const pthread_t *except);

/** Write one line to the log of the host, or to px4.log if the host has no function for it */
void log(const char *line);
void open_log(const Settings &settings);
void close_log();

/** Write what the exception says that nobody has caught */
void log_exception();

/** Cuts what PX4 prints into lines for the log */
class LogStream
{
public:
	void write(const char *data, size_t size);

private:
	std::string _line{}; ///< the beginning of a line whose end is not there yet
	bool _in_escape{false};
};

} // namespace border
