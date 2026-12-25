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
 * @file border_guest.cpp
 *
 * Stands for PX4 in border_test.cpp: a library that does what only a program
 * of its own may do. Linked with border.cpp, like PX4.
 */

#include "../border.h"
#include "../vehicle.h"

#include <stdexcept>
#include <string>
#include <vector>

#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

namespace
{

int cleanups{0};
int ends{0};
std::vector<std::string> lines;

/** Unwinding through a function that calls exit() would end the program */
struct Object {
	~Object() { cleanups = -100; }
};

void clean_up(void *) { cleanups++; }

void *call_exit(void *)
{
	const Object object{};
	exit(1);
}

void *call_abort(void *)
{
	const Object object{};
	abort();
}

void *throw_exception(void *)
{
	throw std::runtime_error{"thrown by PX4"};
}

void *exit_thread(void *)
{
	pthread_cleanup_push(clean_up, nullptr);
	pthread_exit(nullptr);
	pthread_cleanup_pop(0);
	return nullptr;
}

void *sleep_long(void *)
{
#if defined(__APPLE__)
	pthread_setname_np("sleeper");
#else
	pthread_setname_np(pthread_self(), "sleeper");
#endif
	pthread_cleanup_push(clean_up, nullptr);

	while (true) {
		pthread_testcancel();
		usleep(1000);
	}

	pthread_cleanup_pop(0);
	return nullptr;
}

/** The random numbers of a thread of PX4, all for the same seed */
void *get_random_numbers(void *numbers)
{
	srand(7);

	for (int i = 0; i < 2; i++) {
		static_cast<int *>(numbers)[i] = rand();
	}

	return nullptr;
}

void run_thread(void *(*entry)(void *), void *argument = nullptr)
{
	pthread_t thread;
	pthread_create(&thread, nullptr, entry, argument);
	pthread_join(thread, nullptr);
}

} // namespace

#if defined(_WIN32)
#define GUEST extern "C" __declspec(dllexport)
#else
#define GUEST extern "C" __attribute__((visibility("default")))
#endif

GUEST int guest_open(const char *work_dir)
{
	border::Settings settings{};
	settings.work_dir = work_dir;
	settings.environment = {"GUEST=yes"};
	settings.log = [](void *, const char *line) { lines.push_back(line); };
	settings.ended = [] { ends++; };
	return border::open(settings);
}

GUEST void guest_close() { border::close(); }
GUEST int guest_ends() { return ends; }
GUEST int guest_cleanups() { return cleanups; }
GUEST const char *guest_line(int back) { return static_cast<int>(lines.size()) > back ? (lines.end() - 1 - back)->c_str() : ""; }
GUEST int guest_threads() { return border::running_threads(); }

GUEST void guest_exit() { run_thread(call_exit); }
GUEST void guest_abort() { run_thread(call_abort); }
GUEST void guest_throw() { run_thread(throw_exception); }
GUEST void guest_exit_thread() { run_thread(exit_thread); }

GUEST void guest_cancel()
{
	pthread_t thread;
	pthread_create(&thread, nullptr, sleep_long, nullptr);

	while (!border::cancel_threads("sleep")) { // until it has its name
		usleep(1000);
	}

	while (border::cancel_threads("sleep")) {
		usleep(1000);
	}

	printf("%d cleanups when no thread is left\n", cleanups);
	pthread_join(thread, nullptr);
}

GUEST void guest_print()
{
	printf("half a ");
	printf("line\n\033[31mred\033[0m\n");
	fprintf(stderr, "error\n");
}

GUEST const char *guest_environment(const char *name) { return getenv(name); }
GUEST void guest_random(int *numbers) { run_thread(get_random_numbers, numbers); }

GUEST int guest_write_file(const char *path)
{
	FILE *file = fopen(path, "w");
	return (file && fputs("guest", file) >= 0) ? fclose(file) : -1;
}

#if defined(_WIN32)
GUEST void *guest_heap() { return get_heap(); }
#endif

/** Memory that nobody frees */
GUEST void guest_leak(size_t size)
{
	static void *volatile memory; // volatile keeps the compiler from leaving out the allocation
	memory = malloc(size);
	memset(memory, 1, size);
}
