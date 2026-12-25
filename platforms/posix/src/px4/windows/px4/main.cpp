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
 * @file main.cpp
 *
 * main() of px4.exe and of the programs px4-<command>.exe, which are links to it. It gives the one in
 * common/main.cpp what that gets on other systems.
 */

#include "../posix/path.h"

#include <algorithm>
#include <ctype.h>
#include <string.h>

int px4_main(int argc, char **argv);

namespace
{

/** The absolute path of the program with slashes, without .exe. */
std::string program_path()
{
	std::wstring path(32768, L'\0'); // no path of Windows is longer
	path.resize(GetModuleFileNameW(nullptr, &path[0], static_cast<DWORD>(path.size())));
	std::string program = px4_posix::to_posix(path);

	// A name that is typed at a prompt can have upper case letters: Windows finds the program all the same
	std::transform(program.begin() + static_cast<ptrdiff_t>(program.rfind('/') + 1), program.end(),
	program.begin() + static_cast<ptrdiff_t>(program.rfind('/') + 1), [](unsigned char letter) {
		return static_cast<char>(tolower(letter));
	});

	if (program.size() > 4 && program.compare(program.size() - 4, 4, ".exe") == 0) {
		program.resize(program.size() - 4);
	}

	return program;
}

} // namespace

int main(int argc, char **argv)
{
	std::string program = program_path();
	const bool is_client = program.compare(program.rfind('/') + 1, strlen(PX4_SHELL_COMMAND_PREFIX), PX4_SHELL_COMMAND_PREFIX) == 0;

	if (argc > 0) {
		argv[0] = &program[0];
	}

	// All arguments of the server that have a backslash are paths. Those of a client belong to a module
	for (int i = 1; i < argc && !is_client; i++) {
		std::replace(argv[i], argv[i] + strlen(argv[i]), '\\', '/');
	}

	// Other systems keep 8 bits of the status. Windows has 32, and "if errorlevel 1" does not see -1 as an error
	return px4_main(argc, argv) & 0xff;
}
