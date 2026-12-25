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
 * @file startup.cpp
 *
 * What has to be in place before the first constructor of the program runs.
 */

#include "descriptor.h"
#include "socket.h"

#include <fcntl.h>
#include <io.h>
#include <stdlib.h>

#if defined(_MSC_VER) && defined(_DEBUG)
#include <crtdbg.h>
#endif

namespace px4_posix
{

namespace
{

/**
 * By default the C runtime ends the program when it gets an argument that it does not accept. In POSIX
 * that is an error like others (learn.microsoft.com/en-us/cpp/c-runtime-library/parameter-validation).
 */
// LCOV_EXCL_START -- msvcrt.dll, with which the coverage is measured, never calls it
void ignore_invalid_parameter(const wchar_t *, const wchar_t *, const wchar_t *, unsigned int, uintptr_t)
{
}
// LCOV_EXCL_STOP

/** False in a library. What belongs to the process is not PX4's then, but that of the program around it. */
bool is_program()
{
	HMODULE module = nullptr;
	GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
			   reinterpret_cast<const wchar_t *>(ignore_invalid_parameter), &module);
	return module == GetModuleHandleW(nullptr);
}

/**
 * Takes care of a standard stream that the program was started without.
 *
 * A parent that knows descriptors passes a list of them, see process.cpp. One that is not in it is closed, as after
 * ">&-" in a shell, and its number is free. Another parent often has no streams that it could pass on, for example a
 * service or a program with windows. If the numbers were free then too, px4 would print into the first files that it
 * opens. So the null device takes the place of these streams.
 */
void replace_missing_stream(int fd)
{
	_close(fd);
	STARTUPINFOW start{};
	start.cb = sizeof(start);
	GetStartupInfoW(&start);

	if (start.cbReserved2 == 0) {
		_open("NUL", _O_RDWR | _O_BINARY | _O_NOINHERIT); // gets this number, because it is the lowest free one
	}
}

} // namespace

void start_up()
{
	static std::atomic<bool> started{false};

	if (started.exchange(true) || !is_program()) {
		return;
	}

	atexit(stop_internet_sockets); // runs last, because it is the first
	_set_invalid_parameter_handler(ignore_invalid_parameter);
#if defined(_MSC_VER) && defined(_DEBUG)
	_CrtSetReportMode(_CRT_ASSERT, _CRTDBG_MODE_DEBUG); // the debug runtime would show a window for each
#endif

	for (int fd = 0; fd <= 2; ++fd) {
		const intptr_t handle = _get_osfhandle(fd);

		if (handle == -2) {
			replace_missing_stream(fd);
			continue;
		}

		_setmode(fd, _O_BINARY); // a line ends with one character, also in a file or pipe

		// std::cout writes without the layer, so a console has to know UTF-8 and colours now. The rest waits
		// until the program uses it: if a shell reads from the same pipe, some questions about it do not get
		// an answer before that has ended
		if (fd != 0 && GetFileType(reinterpret_cast<HANDLE>(handle)) == FILE_TYPE_CHAR) {
			find(fd);
		}
	}
}

} // namespace px4_posix

#ifdef _MSC_VER

static int __cdecl run_start_up()
{
	px4_posix::start_up();
	return 0;
}

// The runtime calls the functions in .CRT$XI before the constructors, which are in .CRT$XC
#pragma section(".CRT$XIU", long, read)
extern "C" __declspec(allocate(".CRT$XIU")) int(__cdecl *const px4_posix_start_up)() = run_start_up;
#pragma comment(linker, "/include:px4_posix_start_up")

#else

// Some builds of mingw-w64, such as that of conda-forge, replace "*" in the arguments of a program with the
// names of files. On other systems the shell does that, and only if the user wants it
extern "C" int _dowildcard;
int _dowildcard = 0;

__attribute__((constructor(101))) static void px4_posix_start_up() // constructors have 65535
{
	px4_posix::start_up();
}

#endif
