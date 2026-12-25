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
 * @file border_test.cpp
 *
 * What a library that is linked with border.cpp does to the program it runs in: nothing.
 *
 *     border_test GUEST_LIBRARY WORK_FOLDER
 */

#include <dlfcn.h>
#include <fcntl.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string>
#include <unistd.h>

#include "process_usage.h"

static void *guest;
static int failures;

static void check(bool is_true, const char *text)
{
	printf("  %s %s\n", is_true ? "ok   " : "WRONG", text);
	failures += !is_true;
}

template<typename Function = void()>
static Function * function(const char *name)
{
	return reinterpret_cast<Function *>(dlsym(guest, name));
}

static std::string line(int back) { return function<const char *(int)>("guest_line")(back); }

int main(int argc, char **argv)
{
	char library[PATH_MAX];
	char work_dir[PATH_MAX];
	char start_folder[PATH_MAX];

	// GIVEN: a program with its own output, environment, random numbers and working folder
	if (argc < 3 || realpath(argv[1], library) == nullptr || realpath(argv[2], work_dir) == nullptr || chdir("/") != 0
	    || getcwd(start_folder, sizeof(start_folder)) == nullptr) {
		return 1;
	}

	const std::string own_output = std::string{work_dir} + "/stderr.txt";
	const int own_stderr = open(own_output.c_str(), O_CREAT | O_TRUNC | O_RDWR, 0644);
	dup2(own_stderr, STDERR_FILENO);
	setenv("PROGRAM", "yes", 1);
	srand(7);
	const int first = rand();
	const int second = rand();
	srand(7);
	const size_t memory_before = get_process_usage().memory;

	guest = dlopen(library, RTLD_NOW | RTLD_LOCAL);

	if (guest == nullptr || function<int(const char *)>("guest_open")(work_dir) != 0) {
		fprintf(stderr, "cannot open the guest\n");
		return 1;
	}

	// WHEN: code of the library ends the process, in four ways, each on a thread with something to clean up
	// THEN: only the thread ends, and the program gets to know
	function("guest_exit")();
	check(function<int()>("guest_ends")() == 1 && line(0) == "PX4 has ended", "exit() ends the guest, not the program");
	function("guest_abort")();
	check(function<int()>("guest_ends")() == 2 && line(0) == "PX4 has aborted", "abort() too");
	function("guest_throw")();
	check(function<int()>("guest_ends")() == 3, "an uncaught exception too");
	check(line(1) == "uncaught exception: thrown by PX4", "its text is in the log");

	// WHEN: a thread ends itself or is cancelled
	// THEN: it cleans up
	check(function<int()>("guest_cleanups")() == 0, "none of them unwinds the functions that have called it");
	function("guest_exit_thread")();
	check(function<int()>("guest_cleanups")() == 1, "pthread_exit() cleans up");
	function("guest_cancel")();
	check(function<int()>("guest_cleanups")() == 2, "a cancelled thread too");
	check(function<int()>("guest_threads")() == 0, "no thread is left");

	// WHEN: it prints
	// THEN: the log gets whole lines without colors
	function("guest_print")();
	check(line(2) == "half a line" && line(1) == "red" && line(0) == "error", "output goes to the log, line by line");
	check(lseek(own_stderr, 0, SEEK_END) == 0, "nothing of it to the stderr of the program");

	// WHEN: it reads the environment
	// THEN: it sees its own only
	auto environment = function<const char *(const char *)>("guest_environment");
	check(environment("PROGRAM") == nullptr && std::string{environment("GUEST")} == "yes", "it has its own environment");

	// WHEN: it uses random numbers
	// THEN: they are the same for the same seed, and the program's sequence goes on as if nothing has happened
	int numbers[4] {};
	function<void(int *)>("guest_random")(&numbers[0]);
	check(rand() == first, "the program's sequence is its own");
	function<void(int *)>("guest_random")(&numbers[2]);
	check(rand() == second, "and goes on");
	check(numbers[0] != numbers[1] && numbers[0] == numbers[2] && numbers[1] == numbers[3], "same random numbers for the same seed");
#if defined(__GLIBC__)
	check(numbers[0] == first && numbers[1] == second, "those of px4, too");
#endif

	// WHEN: it writes a file with a relative path
	// THEN: the file is in its folder, and the program's working folder has not changed
	const std::string file = std::string{work_dir} + "/guest.txt";
	unlink(file.c_str());
	check(function<int(const char *)>("guest_write_file")("guest.txt") == 0 && access(file.c_str(), R_OK) == 0, "files are in its folder");
	char folder[PATH_MAX] = "";
	check(getcwd(folder, sizeof(folder)) != nullptr && std::string{folder} == start_folder, "the program's working folder stays");

	// WHEN: it leaks 10 MB and is unloaded
	// THEN: the memory is back
	function<void(size_t)>("guest_leak")(5 << 20);
	function<void(size_t)>("guest_leak")(5 << 20);
	check(memory_before == 0 || get_process_usage().memory > memory_before + (9 << 20), "10 MB in use");
	function("guest_close")();
#if defined(_WIN32)
	const HANDLE heap = function<void *()>("guest_heap")();
	dlclose(guest);
	HeapDestroy(heap); // as host.cpp does
	check(GetModuleHandleA(library) == nullptr, "the library is gone");
#else
	dlclose(guest);
#endif
#if defined(__linux__)
	check(dlopen(library, RTLD_NOW | RTLD_NOLOAD) == nullptr, "the library is gone");
#endif
	check(get_process_usage().memory < memory_before + (1 << 20), "given back when it is unloaded");

	printf("%d failures\n", failures);
	return failures != 0;
}
