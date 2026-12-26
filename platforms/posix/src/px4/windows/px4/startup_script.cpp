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
 * @file startup_script.cpp
 *
 * Connects PX4's shell for startup scripts with the commands of px4.
 */

#include "px4_windows.h"

#include "../../common/px4_daemon/pxh.h"
#include "../../common/px4_daemon/server.h"
#include "../../common/startup_shell/shell.h"
#include "apps.h"

#include <stdio.h>
#include <unistd.h>

#if defined(__APPLE__)
extern char **environ;
#endif

namespace
{

/** Runs px4-<command> --instance N ... in this process, in the way in which the server does it for a client. */
bool run_command(int instance, const px4_shell::Words &words, int output, int &status)
{
	static const std::string prefix(PX4_SHELL_COMMAND_PREFIX);
	static const apps_map_type commands = [] {
		apps_map_type map;
		init_app_map(map);
		return map;
	}();
	const bool has_instance = words.size() > 2 && words[1] == "--instance";

	if (words[0].compare(0, prefix.size(), prefix) != 0 || commands.count(words[0].substr(prefix.size())) == 0
	    || (has_instance ? words[2] : "0") != std::to_string(instance)) {
		return false; // another program, or a client for another instance, which the shell finds in PATH
	}

	std::string line = words[0].substr(prefix.size());

	for (size_t i = has_instance ? 3 : 1; i < words.size(); i++) {
		line += ' ' + words[i];
	}

	// If the output does not go to stdout, for example in $(...), the thread has a stream of its own, see get_stdout()
	FILE *const stream = output == STDOUT_FILENO ? nullptr : fdopen(dup(output), "w");
	px4_daemon::Server::CmdThreadSpecificData data{stream, isatty(output) == 1};

	if (stream != nullptr) {
		pthread_setspecific(px4_daemon::Server::get_pthread_key(), &data);
	}

	status = px4_daemon::Pxh::process_line(line, true) & 0xff;

	if (stream != nullptr) {
		pthread_setspecific(px4_daemon::Server::get_pthread_key(), nullptr);
		fclose(stream);
	}

	return true;
}

} // namespace

int px4_windows::run_startup_script(const std::string &script, int instance, const std::function<bool()> &stop)
{
	// It stays until the process ends, because commands in the background can run longer than the script
	static px4_shell::Shell &shell = *new px4_shell::Shell({
		[instance](const px4_shell::Words & words, int output, int &status) { return run_command(instance, words, output, status); },
		stop
	});

	px4_shell::Words environment;

	for (char **variable = environ; *variable != nullptr; variable++) {
		environment.push_back(*variable);
	}

	return shell.run_script(script, {std::to_string(instance)}, environment);
}
