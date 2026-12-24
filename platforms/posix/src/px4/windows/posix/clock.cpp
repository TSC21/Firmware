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
 * @file clock.cpp
 *
 * Clocks and sleeps.
 *
 * CLOCK_MONOTONIC is the performance counter and CLOCK_REALTIME the precise system time. Windows
 * moves its other clocks once per tick, every 15.6 ms unless a program asks for less.
 */

#include "thread.h"

#include <errno.h>
#include <time.h>

#include <algorithm>
#include <atomic>

namespace
{

constexpr int64_t NS_PER_S = 1000000000;

int64_t filetime_100ns(const FILETIME &time)
{
	return static_cast<int64_t>(static_cast<uint64_t>(time.dwHighDateTime) << 32 | time.dwLowDateTime);
}

} // namespace

namespace px4_posix
{

int64_t clock_ns(clockid_t clock)
{
	if (clock == CLOCK_MONOTONIC) {
		static std::atomic<int64_t> frequency{0}; // constant while Windows runs
		int64_t per_second = frequency.load(std::memory_order_relaxed);

		if (!per_second) {
			LARGE_INTEGER value;
			QueryPerformanceFrequency(&value);
			per_second = value.QuadPart;
			frequency.store(per_second, std::memory_order_relaxed);
		}

		LARGE_INTEGER count;
		QueryPerformanceCounter(&count);
		return count.QuadPart / per_second * NS_PER_S + count.QuadPart % per_second * NS_PER_S / per_second;
	}

	if (clock == CLOCK_REALTIME) {
		constexpr int64_t EPOCH_100NS = 116444736000000000; // 1601 to 1970, too long for nanoseconds
		FILETIME now;
		GetSystemTimePreciseAsFileTime(&now);
		return (filetime_100ns(now) - EPOCH_100NS) * 100;
	}

	FILETIME created;
	FILETIME ended;
	FILETIME kernel;
	FILETIME user;

	if (clock == CLOCK_THREAD_CPUTIME_ID) {
		GetThreadTimes(GetCurrentThread(), &created, &ended, &kernel, &user);

	} else {
		GetProcessTimes(GetCurrentProcess(), &created, &ended, &kernel, &user);
	}

	return (filetime_100ns(kernel) + filetime_100ns(user)) * 100;
}

Deadline deadline_after(int64_t ns)
{
	const int64_t now = clock_ns(CLOCK_MONOTONIC);
	return Deadline{CLOCK_MONOTONIC, ns < INT64_MAX - now ? now + ns : INT64_MAX};
}

Deadline deadline_at(clockid_t clock, const struct timespec &time)
{
	if (time.tv_sec < 0) {
		return Deadline{clock, 0}; // has passed
	}

	return Deadline{clock, time.tv_sec < INT64_MAX / NS_PER_S ? NS_PER_S *time.tv_sec + time.tv_nsec : INT64_MAX};
}

} // namespace px4_posix

using namespace px4_posix;
using namespace px4_posix::threads;

namespace
{

struct timespec to_timespec(int64_t ns)
{
	struct timespec time;
	time.tv_sec = ns / NS_PER_S;
	time.tv_nsec = static_cast<long>(ns % NS_PER_S);
	return time;
}

bool is_clock(clockid_t clock) { return clock >= CLOCK_REALTIME && clock <= CLOCK_THREAD_CPUTIME_ID; }

} // namespace

// Clocks

int clock_gettime(clockid_t clock, struct timespec *now)
{
	if (!is_clock(clock)) {
		return fail_with(EINVAL);
	}

	*now = to_timespec(clock_ns(clock));
	return 0;
}

int clock_getres(clockid_t clock, struct timespec *resolution)
{
	if (!is_clock(clock)) {
		return fail_with(EINVAL);
	}

	int64_t ns = 100;

	if (clock == CLOCK_MONOTONIC) {
		LARGE_INTEGER frequency;
		QueryPerformanceFrequency(&frequency);
		ns = std::max<int64_t>(1, NS_PER_S / frequency.QuadPart);

	} else if (clock != CLOCK_REALTIME) {
		// Windows charges processor time in ticks
		DWORD adjustment;
		DWORD increment;
		BOOL disabled;
		GetSystemTimeAdjustment(&adjustment, &increment, &disabled);
		ns = static_cast<int64_t>(increment) * 100;
	}

	if (resolution) {
		*resolution = to_timespec(ns);
	}

	return 0;
}

int clock_settime(clockid_t clock, const struct timespec *now)
{
	// A flight simulation does not set the clock of the computer, whatever its privileges are
	return fail_with(clock == CLOCK_REALTIME && is_valid(now) ? EPERM : EINVAL);
}

// Sleeps

int clock_nanosleep(clockid_t clock, int flags, const struct timespec *request, struct timespec *remaining)
{
	if (clock == CLOCK_PROCESS_CPUTIME_ID) {
		return ENOTSUP;
	}

	const bool absolute = flags & TIMER_ABSTIME;

	if (!can_wait_for(clock) || !is_valid(request) || (request->tv_sec < 0 && !absolute)) {
		return EINVAL;
	}

	// How long a relative sleep takes does not depend on somebody setting the clock
	const Deadline time = deadline_at(clock, *request);
	const Deadline deadline = absolute ? time : deadline_after(time.ns);
	pthread_testcancel();

	if (wait_for(nullptr, 0, deadline, Restart::never) == WAIT_TIMED_OUT) {
		return 0;
	}

	pthread_testcancel();

	if (!absolute && remaining) {
		*remaining = to_timespec(std::max<int64_t>(0, deadline.ns - clock_ns(CLOCK_MONOTONIC)));
	}

	return EINTR;
}

int nanosleep(const struct timespec *request, struct timespec *remaining)
{
	const int error = clock_nanosleep(CLOCK_MONOTONIC, 0, request, remaining);
	return error ? fail_with(error) : 0;
}

int usleep(unsigned int microseconds)
{
	const struct timespec request = to_timespec(microseconds * static_cast<int64_t>(1000));
	return nanosleep(&request, nullptr);
}

unsigned int sleep(unsigned int seconds)
{
	const struct timespec request = to_timespec(seconds * NS_PER_S);
	struct timespec remaining {};

	if (nanosleep(&request, &remaining) == 0) {
		return 0;
	}

	return static_cast<unsigned int>(remaining.tv_sec + (remaining.tv_nsec > 0));
}

#ifdef __MINGW32__

// winpthreads has these names since mingw-w64 14, and libstdc++ of GCC 16 calls them. struct _timespec64
// is struct timespec

extern "C" int clock_gettime64(clockid_t clock, struct _timespec64 *now)
{
	return clock_gettime(clock, reinterpret_cast<struct timespec *>(now));
}

extern "C" int nanosleep64(const struct _timespec64 *request, struct _timespec64 *remaining)
{
	return nanosleep(reinterpret_cast<const struct timespec *>(request), reinterpret_cast<struct timespec *>(remaining));
}

extern "C" int pthread_cond_timedwait64(pthread_cond_t *cond, pthread_mutex_t *mutex, const struct _timespec64 *deadline)
{
	return pthread_cond_timedwait(cond, mutex, reinterpret_cast<const struct timespec *>(deadline));
}

#endif
