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
 * @file utilities.h
 *
 * The commands that are part of the shell: built-in commands and the programs that PX4's scripts use.
 */

#pragma once

#include "interpreter.h"

namespace px4_shell
{

/** Runs a command. words[0] is its name. Returns its exit status. */
using Utility = int (*)(Interpreter &shell, const Words &words);

/** @return null if the shell has no such command */
Utility find_utility(const std::string &name);

/** The part of find_utility() for awk, basename, cat and so on. */
Utility find_program_utility(const std::string &name);

/** Whether this is a special built-in (XCU 2.15): its errors end the shell, and assignments in front of it stay. */
bool is_special_utility(const std::string &name);

/** Whether POSIX defines this command. Windows does not have it, but maybe another program with this name. */
bool is_standard_utility(const std::string &name);

/** The options and operands of a command (XBD 12.2). */
struct Options {
	/** @param known  the letters of the options, with a colon after those that have an argument. Others end the script */
	Options(Interpreter &shell, const Words &words, const std::string &known);

	bool has(char option) const { return arguments.find(option) != arguments.end(); }

	/** The last argument of an option, or the default one if the option was not given. */
	std::string argument(char option, const std::string &otherwise) const
	{
		return has(option) ? arguments.at(option).back() : otherwise;
	}

	bool valid{true};
	std::map<char, Words> arguments; ///< of all options that were given
	Words operands;
};

} // namespace px4_shell
