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
 * @file log.cpp
 */

#include "border.h"

#include <exception>

#include <ctype.h>
#include <fcntl.h>
#include <stdio.h>
#include <unistd.h>

namespace
{

void (*log_function)(void *user, const char *line) {nullptr};
void *log_user{nullptr};
int log_file{-1}; ///< if there is no function

} // namespace

namespace border
{

void open_log(const Settings &settings)
{
	log_function = settings.log;
	log_user = settings.log_user;

	if (log_function == nullptr) {
		log_file = ::open("px4.log", O_WRONLY | O_CREAT | O_TRUNC | O_APPEND, 0666);
	}
}

void close_log()
{
	if (log_file >= 0) {
		::close(log_file);
		log_file = -1;
	}
}

void log(const char *line)
{
	if (log_function != nullptr) {
		log_function(log_user, line);

	} else if (log_file >= 0) {
		dprintf(log_file, "%s\n", line);
	}
}

void log_exception()
{
	if (const std::exception_ptr uncaught = std::current_exception()) {
		try {
			std::rethrow_exception(uncaught);

		} catch (const std::exception &exception) {
			log((std::string{"uncaught exception: "} + exception.what()).c_str());

		} catch (...) {
			log("uncaught exception");
		}
	}
}

void LogStream::write(const char *data, size_t size)
{
	const std::lock_guard<std::mutex> lock{_mutex};

	for (size_t i = 0; i < size; i++) {
		if (_in_escape) {
			_in_escape = !isalpha(static_cast<unsigned char>(data[i]));

		} else if (data[i] == '\033') {
			_in_escape = true; // colors are for terminals

		} else if (data[i] != '\n') {
			_line += data[i];

		} else {
			log(_line.c_str());
			_line.clear();
		}
	}
}

} // namespace border
