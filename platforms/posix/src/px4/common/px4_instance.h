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
 * @file px4_instance.h
 *
 * One PX4 on a computer: its folder, its lock, its command server and its startup script.
 * The px4 program has one, and so has a program that runs PX4 inside of itself.
 *
 * What belongs to the process and not to PX4 is not in here: arguments, signal
 * handlers, the terminal.
 */

#pragma once

#include <atomic>
#include <memory>
#include <string>
#include <vector>

#include "px4_daemon/server.h"

class Px4Instance
{
public:
	struct Options {
		int number{0}; ///< px4 -i
		std::string data_path{}; ///< PX4's etc folder. Empty: the working directory has everything
		std::string working_directory{}; ///< created if missing. Empty: the current one
		std::string test_data_path{};
		std::string commands_file{"etc/init.d-posix/rcS"};
		std::string binary_path{}; ///< folder of the px4-<command> links, for the startup script
#ifdef __PX4_WINDOWS
		bool has_own_shell {true};
#else
		bool has_own_shell {false}; ///< run the startup script in this process, where there is no /bin/sh or no other process may be started
#endif
	};

	explicit Px4Instance(const Options &options) : _options(options) {}
	~Px4Instance();

	/** Prepare the folder, start PX4 and run the startup script. @return PX4_OK, or an error after a message */
	int start();

	/** The startup script ends early */
	void request_stop() { _should_stop = true; }

	/** For the clients of a server in another process */
	static int is_running(int number, bool *is_server_running);

private:
	int prepare_folder();
	int run_own_shell();
	static bool run_script_command(int number, const std::vector<std::string> &words, int output, int &status);

	Options _options;
	std::unique_ptr<px4_daemon::Server> _server{};
	bool _is_locked{false};
	std::atomic<bool> _should_stop{false};
};
