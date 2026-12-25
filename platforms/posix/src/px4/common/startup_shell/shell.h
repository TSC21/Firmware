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
 * @file shell.h
 *
 * A POSIX shell (XCU chapter 2) that is part of the program that uses it. It runs PX4's startup scripts where there is no
 * /bin/sh, as on Windows, and where PX4 is a library that must not start other processes.
 *
 * It has the grammar and the expansions of the standard, the built-in commands and the few programs that PX4's scripts
 * use, and it starts other programs from PATH. Whatever it cannot do ends the script with a message: it never leaves out
 * a part of a script. Everything it needs from the system is POSIX.
 *
 * Commands of pipelines and in the background run in threads of the process. A script changes nothing in the process:
 * its variables, working directory and redirections belong to the shell. The process has to ignore SIGPIPE.
 */

#pragma once

#include <functional>
#include <memory>
#include <string>
#include <vector>

namespace px4_shell
{

using Words = std::vector<std::string>;

/** What the program that runs scripts provides. */
struct Host {
	/**
	 * Runs a command of the program in the calling thread. Several can run at the same time.
	 *
	 * @param words   the name of the command and its arguments
	 * @param output  the descriptor of its standard output
	 * @param status  its exit status
	 * @return false if the program has no such command
	 */
	std::function<bool(const Words &words, int output, int &status)> run_command;

	/**
	 * Ends a script when it returns true, for example after a signal. The shell asks between commands and while it waits,
	 * from all threads in which commands run.
	 */
	std::function<bool()> stop;
};

struct Streams {
	int input{0};
	int output{1};
	int error{2};
};

class Session;

class Shell
{
public:
	explicit Shell(Host host);

	/** Waits for the commands that scripts have left in the background. They keep using the streams of their script. */
	~Shell();

	Shell(const Shell &) = delete;
	Shell &operator=(const Shell &) = delete;

	/**
	 * Runs a script. If the environment has a variable PX4_SH, the program with this path runs it instead.
	 *
	 * @param script       its file, which is also $0
	 * @param arguments    $1, $2 and so on
	 * @param environment  the variables of the script, as "NAME=value"
	 * @return its exit status, 130 if it was stopped
	 */
	int run_script(const std::string &script, const Words &arguments, const Words &environment,
		       const Streams &streams = Streams());

private:
	const Host _host;
	std::vector<std::unique_ptr<Session>> _sessions; // one for each script
};

} // namespace px4_shell
