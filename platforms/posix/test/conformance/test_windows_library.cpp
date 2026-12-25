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
 * @file test_windows_library.cpp
 *
 * px4 as a library of another program, the host: which threads are left, what remains in the process when they have
 * been released, what belongs to the host, and what still works after Windows has stopped all other threads.
 */

#include "processes.h"
#include "threads.h"

#include <px4_posix/host.h>
#include <px4_posix/threads.h>

#include <io.h>
#include <semaphore.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#include <algorithm>
#include <atomic>
#include <functional>

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#include <tlhelp32.h>

using conformance::exit_code;
using conformance::spawn;
using conformance::status_of_child;
using conformance::Thread;

namespace
{

void pause_ms(unsigned int ms) { usleep(ms * 1000); }

std::vector<pthread_t> threads_left()
{
	std::vector<pthread_t> ids(100);
	ids.resize(px4_posix_get_threads(ids.data(), static_cast<int>(ids.size())));
	return ids;
}

/** Tries every number that a handle can have, because GetProcessHandleCount() of Wine returns 0. */
int open_handles()
{
	int count = 0;

	for (uintptr_t number = 4; number < 0x10000; number += 4) {
		DWORD flags;
		count += GetHandleInformation(reinterpret_cast<HANDLE>(number), &flags) != 0;
	}

	return count;
}

/** The threads of this process that Windows knows, whoever has started them. */
int threads_of_windows()
{
	const HANDLE snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPTHREAD, 0);
	THREADENTRY32 entry{};
	entry.dwSize = sizeof(entry);
	int count = 0;

	for (BOOL found = Thread32First(snapshot, &entry); found; found = Thread32Next(snapshot, &entry)) {
		count += entry.th32OwnerProcessID == GetCurrentProcessId();
	}

	CloseHandle(snapshot);
	return count;
}

/** The host of the children below. */
const px4_posix_host host{
	const_cast<char *>("context"),
	[](void *, int, const char *, size_t) {},
	[](void *context, int status) { TerminateProcess(GetCurrentProcess(), strcmp(static_cast<char *>(context), "context") ? 1 : status); }
};

void (*last_function)();

/**
 * Runs a function in the last thread of the process, when Windows has stopped all others.
 *
 * Destructors of static objects in a DLL run at the same point, but this works in a program as well.
 */
void run_at_the_very_end(void (*function)())
{
	last_function = function;
	EXPECT_TRUE(FlsSetValue(FlsAlloc([](void *) { last_function(); }), &last_function));
}

} // namespace

TEST(WindowsLibrary, KnowsWhichThreadsAreLeft)
{
	static sem_t end;
	static std::atomic<int> waiting;
	ASSERT_EQ(sem_init(&end, 0, 0), 0);
	waiting = 0;
	EXPECT_EQ(pthread_setname_np(pthread_self(), "creator"), 0);
	const auto wait_for_end = [] {
		waiting++;
		EXPECT_EQ(sem_wait(&end), 0);
	};
	const size_t before = threads_left().size();

	// GIVEN: a thread that somebody joins, one that nobody joins, and one that the layer has not started
	Thread joinable(wait_for_end);
	std::function<void()> body = wait_for_end;
	pthread_t detached;
	ASSERT_EQ(pthread_create(&detached, nullptr, [](void *function) { (*static_cast<std::function<void()> *>(function))(); return function; },
	&body), 0);
	ASSERT_EQ(pthread_detach(detached), 0);
	const HANDLE of_host = CreateThread(nullptr, 0, [](void *function) -> DWORD {
		(*static_cast<std::function<void()> *>(function))();
		return 0;
	}, &body, 0, nullptr);

	while (waiting < 3) {
		pause_ms(1);
	}

	// THEN: the host finds the first two, and can ask for their names
	const std::vector<pthread_t> ids = threads_left();
	EXPECT_EQ(ids.size(), before + 2);

	for (pthread_t id : {joinable.id(), detached}) {
		char name[16];
		EXPECT_EQ(std::count(ids.begin(), ids.end(), id), 1);
		EXPECT_EQ(pthread_getname_np(id, name, sizeof(name)), 0);
		EXPECT_STREQ(name, "creator"); // until they get one of their own
	}

	// THEN: a short array gets as many as it can hold, and the number is that of all
	pthread_t some[2] {};
	EXPECT_EQ(px4_posix_get_threads(some, 1), static_cast<int>(before + 2));
	EXPECT_NE(some[0], pthread_t{});
	EXPECT_EQ(some[1], pthread_t{});

	// WHEN: they end
	for (int i = 0; i < 3; i++) {
		EXPECT_EQ(sem_post(&end), 0);
	}

	joinable.join();
	EXPECT_EQ(WaitForSingleObject(of_host, 10000), WAIT_OBJECT_0);
	CloseHandle(of_host);

	// THEN: they are gone once Windows has forgotten them, so that no thread runs code that the host unloads
	while (threads_left().size() > before) {
		pause_ms(1);
	}
}

TEST(WindowsLibrary, AThreadCanEndWithoutUnwindingItsStack)
{
	struct Counted {
		int *count;
		~Counted() { *count += 1; }
	};
	static int on_stack, handlers, data;
	static pthread_key_t key;
	on_stack = handlers = data = 0;
	ASSERT_EQ(pthread_key_create(&key, [](void *) { data++; }), 0);

	// WHEN: a function that no exception may leave, such as exit(), ends its thread
	static bool ends;
	ends = true;
	Thread thread([] {
		const Counted object{&on_stack};
		EXPECT_EQ(pthread_setspecific(key, &key), 0);
		pthread_cleanup_push([](void *) { handlers++; }, nullptr);

		if (ends)
		{
			px4_posix_end_thread();
		}

		pthread_cleanup_pop(0);
	});
	thread.join();

	// THEN: everything happens that pthread_exit() does, but the objects on the stack stay as they are
	EXPECT_EQ(handlers, 1);
	EXPECT_EQ(data, 1);
	EXPECT_EQ(on_stack, 0);
	EXPECT_EQ(pthread_key_delete(key), 0);
}

CHILD(releases_its_threads)
{
	static pthread_key_t key;
	static std::atomic<int> destroyed, expirations;
	static std::atomic<bool> has_used_it;
	static HANDLE end;
	static pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
	end = CreateEventA(nullptr, TRUE, FALSE, nullptr);
	EXPECT_EQ(pthread_key_create(&key, [](void *) { destroyed++; }), 0);
	const int threads = threads_of_windows();
	int handles = 0;

	for (int round = 0; round < 4; round++) {
		// GIVEN: a library that uses threads, their data and a timer, and a thread of the host that goes on
		destroyed = expirations = 0;
		has_used_it = false;
		Thread([] { EXPECT_EQ(pthread_setspecific(key, &key), 0); }).join();
		sigevent event{};
		event.sigev_notify = SIGEV_THREAD;
		event.sigev_notify_function = [](sigval) { expirations++; };
		timer_t timer;
		EXPECT_EQ(timer_create(CLOCK_MONOTONIC, &event, &timer), 0);
		const itimerspec every{{0, 1000000}, {0, 1000000}};
		EXPECT_EQ(timer_settime(timer, 0, &every, nullptr), 0);
		const HANDLE of_host = CreateThread(nullptr, 0, [](void *) -> DWORD {
			EXPECT_EQ(pthread_setspecific(key, &key), 0);
			has_used_it = true;
			WaitForSingleObject(end, INFINITE);
			return 0;
		}, nullptr, 0, nullptr);

		while (expirations < 3 || !has_used_it) {
			pause_ms(1);
		}

		EXPECT_EQ(timer_delete(timer), 0);

		while (px4_posix_get_threads(nullptr, 0) > 0) {
			pause_ms(1);
		}

		// WHEN: the host releases the threads
		EXPECT_EQ(destroyed, 1);
		px4_posix_release_threads();

		// THEN: nothing is left that would call the library when a thread of the host ends
		EXPECT_EQ(destroyed, 2);
		SetEvent(end);
		EXPECT_EQ(WaitForSingleObject(of_host, 10000), WAIT_OBJECT_0);
		CloseHandle(of_host);
		ResetEvent(end);
		EXPECT_EQ(destroyed, 2);

		// THEN: none of its threads is left, also not the one that waits for timers. Windows may take a moment to forget one
		for (int i = 0; i < 2000 && threads_of_windows() > threads; i++) {
			Sleep(1);
		}

		EXPECT_LE(threads_of_windows(), threads);

		// THEN: destructors of static objects can still use locks and sleep
		EXPECT_EQ(pthread_mutex_lock(&mutex), 0);
		pause_ms(1);
		EXPECT_EQ(pthread_mutex_unlock(&mutex), 0);

		// THEN: no handle is left, and the next round shows that the layer starts again
		const int left = open_handles();
		EXPECT_EQ(left, round == 0 ? left : handles);
		handles = left;
	}

	return testing::Test::HasFailure();
}

TEST(WindowsLibrary, LeavesNothingBehind)
{
	EXPECT_EQ(exit_code(status_of_child(spawn("releases_its_threads"))), 0);
}

CHILD(ends_in_a_host)
{
	px4_posix_set_host(&host);
	const int signal = atoi(args[0].c_str());

	if (signal == SIGABRT) {
		px4_posix_abort();
	}

	raise(signal);
	return 1;
}

TEST(WindowsLibrary, TheHostDecidesHowAFatalSignalEnds)
{
	// THEN: its function gets the status that a shell shows for a program that the signal has ended
	for (int signal : {SIGABRT, SIGINT, SIGTERM}) {
		EXPECT_EQ(exit_code(status_of_child(spawn("ends_in_a_host", {std::to_string(signal)}))), 128 + signal);
	}
}

CHILD(aborts_in_a_host)
{
	// GIVEN: a host with a function for faults, which programs of all compilers but GCC have. It would end the host
	SetUnhandledExceptionFilter([](EXCEPTION_POINTERS *) -> LONG {
		TerminateProcess(GetCurrentProcess(), 7);
		return EXCEPTION_CONTINUE_SEARCH;
	});
	px4_posix_set_host(&host);
	Thread([&] {
		if (args[0] == "abort")
		{
			abort();
		}

		throw 1;
	}).join();
	return 1;
}

TEST(WindowsLibrary, TheHostDecidesHowAbortEnds)
{
	// THEN: abort() and an exception that nobody catches end at the host, and not in the C runtime that it shares
	for (const char *way : {"abort", "exception"}) {
		EXPECT_EQ(exit_code(status_of_child(spawn("aborts_in_a_host", {way}))), 128 + SIGABRT) << way;
	}
}

CHILD(replaces_its_output_in_a_host)
{
	// GIVEN: a library in a host
	static std::string written;
	static const px4_posix_host listener{
		host.context,
		[](void *, int fd, const char *data, size_t size) { written += std::to_string(fd) + std::string(data, size); },
		host.exit
	};
	const HANDLE of_process = GetStdHandle(STD_OUTPUT_HANDLE);
	const intptr_t of_runtime = _get_osfhandle(STDOUT_FILENO);
	px4_posix_set_host(&listener);
	int ends[2];
	char text[10] {};
	EXPECT_EQ(pipe(ends), 0);

	// WHEN: it puts a pipe on descriptor 1, as PX4's shell for MAVLink does
	const int own = dup(STDOUT_FILENO);
	EXPECT_EQ(dup2(ends[1], STDOUT_FILENO), STDOUT_FILENO);
	printf("a");
	fflush(stdout);

	// THEN: what it prints goes there, and the process keeps its output
	EXPECT_EQ(read(ends[0], text, sizeof(text)), 1);
	EXPECT_EQ(written, "");
	EXPECT_EQ(_get_osfhandle(STDOUT_FILENO), of_runtime);
	EXPECT_EQ(GetStdHandle(STD_OUTPUT_HANDLE), of_process);

	// WHEN: it writes to its own output again
	// THEN: the host gets that
	EXPECT_EQ(write(own, "b", 1), 1);
	EXPECT_EQ(dup2(own, STDOUT_FILENO), STDOUT_FILENO);
	printf("c");
	fflush(stdout);
	EXPECT_EQ(write(STDERR_FILENO, "d", 1), 1);
	EXPECT_EQ(written, "1b1c2d");
	return testing::Test::HasFailure();
}

TEST(WindowsLibrary, TheHostKeepsItsOutput)
{
	EXPECT_EQ(exit_code(status_of_child(spawn("replaces_its_output_in_a_host"))), 0);
}

CHILD(has_a_fault_in_a_host)
{
	// GIVEN: a host with a function for faults, and a library that wants to know of them
	SetUnhandledExceptionFilter([](EXCEPTION_POINTERS *) -> LONG {
		TerminateProcess(GetCurrentProcess(), 7);
		return EXCEPTION_CONTINUE_SEARCH;
	});
	px4_posix_set_host(&host);
	struct sigaction action {};
	action.sa_handler = [](int) { TerminateProcess(GetCurrentProcess(), 8); };
	EXPECT_EQ(sigaction(SIGSEGV, &action, nullptr), 0);

	// WHEN: something in the process has a fault
	RaiseException(static_cast<DWORD>(EXCEPTION_ACCESS_VIOLATION), 0, 0, nullptr);
	return 1;
}

TEST(WindowsLibrary, TheHostKeepsItsFunctionForFaults)
{
	EXPECT_EQ(exit_code(status_of_child(spawn("has_a_fault_in_a_host"))), 7);
}

CHILD(gets_a_signal_in_a_host)
{
	// GIVEN: a library that wants to know of a signal. The main thread has used it, but belongs to the host
	static std::atomic<pthread_t> handled_by;
	px4_posix_set_host(&host);
	const pthread_t of_host = pthread_self();
	struct sigaction action {};
	action.sa_handler = [](int) { handled_by = pthread_self(); };
	EXPECT_EQ(sigaction(SIGUSR1, &action, nullptr), 0);

	// WHEN: a thread of the library sends the signal to its process
	Thread([] {
		EXPECT_EQ(kill(getpid(), SIGUSR1), 0);

		// THEN: it handles the signal itself, because the main thread may never call the library again
		EXPECT_EQ(handled_by, pthread_self());
	}).join();
	EXPECT_NE(handled_by, of_host);
	return testing::Test::HasFailure();
}

TEST(WindowsLibrary, TheMainThreadOfTheHostGetsNoSignals)
{
	EXPECT_EQ(exit_code(status_of_child(spawn("gets_a_signal_in_a_host"))), 0);
}

CHILD(ends_with_busy_threads)
{
	// GIVEN: threads that Windows stops at any point of their work with shared objects
	static pthread_mutex_t mutexes[4];
	static pthread_cond_t condition;
	static sem_t semaphore;
	static pthread_t one;
	static std::atomic<bool> begin{false};
	EXPECT_EQ(pthread_cond_init(&condition, nullptr), 0);
	EXPECT_EQ(sem_init(&semaphore, 0, 0), 0);

	for (pthread_mutex_t &mutex : mutexes) {
		EXPECT_EQ(pthread_mutex_init(&mutex, nullptr), 0);
	}

	for (int i = 0; i < 6; i++) {
		EXPECT_EQ(pthread_create(&one, nullptr, [](void *argument) {
			while (!begin) { pause_ms(1); }

			unsigned int k = 0;

			while (!argument) {
				pthread_mutex_t &mutex = mutexes[k % 4];
				pthread_mutex_lock(&mutex);
				timespec soon;
				clock_gettime(CLOCK_REALTIME, &soon);
				k % 16 ? pthread_cond_broadcast(&condition) : pthread_cond_timedwait(&condition, &mutex, &soon);
				pthread_mutex_unlock(&mutex);
				k % 2 ? sem_post(&semaphore) : sem_trywait(&semaphore);
				k++;
			}

			return argument;
		}, nullptr), 0);
		// These hold a lock of the layer nearly all the time
		EXPECT_EQ(pthread_create(&one, nullptr, [](void *argument) {
			while (!begin) { pause_ms(1); }

			while (!argument) { px4_posix_get_threads(nullptr, 0); }

			return argument;
		}, nullptr), 0);
	}

	// THEN: whatever they have left behind, calls that wait for nobody come back
	run_at_the_very_end([] {
		static pthread_mutex_t own = PTHREAD_MUTEX_INITIALIZER;
		const timespec time{0, 1000000};
		pthread_mutex_lock(&own);
		pthread_mutex_unlock(&own);
		pthread_mutex_trylock(&mutexes[0]);
		pthread_cond_broadcast(&condition);
		sem_post(&semaphore);
		pthread_cancel(one);
		nanosleep(&time, nullptr);
	});
	begin = true;
	pause_ms(20);
	exit(7);
}

CHILD(waits_for_a_stopped_thread)
{
	static pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
	static sem_t locked;
	pthread_t thread;
	EXPECT_EQ(sem_init(&locked, 0, 0), 0);
	EXPECT_EQ(pthread_create(&thread, nullptr, [](void *argument) {
		pthread_mutex_lock(&mutex);
		sem_post(&locked);
		pause();
		return argument;
	}, nullptr), 0);
	EXPECT_EQ(sem_wait(&locked), 0);
	run_at_the_very_end([] { pthread_mutex_lock(&mutex); });
	exit(7);
}

TEST(WindowsLibrary, EndsAlsoWhenWindowsHasStoppedItsThreads)
{
	for (int i = 0; i < 5; i++) {
		EXPECT_EQ(exit_code(status_of_child(spawn("ends_with_busy_threads"))), 7);
	}

	// THEN: a wait for something that only a stopped thread could do ends the process, instead of lasting for ever
	const int status = status_of_child(spawn("waits_for_a_stopped_thread"));
	EXPECT_TRUE(WIFSIGNALED(status));
	EXPECT_EQ(WTERMSIG(status), SIGABRT);
}
