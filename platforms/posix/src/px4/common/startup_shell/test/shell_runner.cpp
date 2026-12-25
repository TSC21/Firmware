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
 * @file shell_runner.cpp
 *
 * Runs a script as PX4 does at its start: shell_runner <script> [arguments]. Under the name px4-<command> it is one of the
 * commands that the script calls, for the comparison with /bin/sh.
 */

#include "fake_px4.h"

#include "../shell.h"

#include <atomic>
#include <csignal>
#include <unistd.h>

extern char **environ;

int main(int argc, char *argv[])
{
	std::vector<std::string> words(argv, argv + argc);
	words[0].erase(0, words[0].rfind('/') + 1);
	int status = 127;

	if (run_fake_px4(words, STDOUT_FILENO, status)) { return status; }

	static std::atomic<bool> stop{false};
	signal(SIGINT, [](int) { stop = true; });
	signal(SIGPIPE, SIG_IGN); // as in PX4

	std::vector<std::string> environment;

	for (char **variable = environ; *variable != nullptr; ++variable) { environment.emplace_back(*variable); }

	px4_shell::Host host;
	host.run_command = run_fake_px4;
	host.stop = [] { return stop.load(); };
	return argc < 2 ? 2 : px4_shell::Shell(host).run_script(words[1], {words.begin() + 2, words.end()}, environment);
}
