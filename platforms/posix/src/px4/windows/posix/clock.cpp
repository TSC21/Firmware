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
 * Clocks, and the points in time that a wait ends at.
 *
 * CLOCK_MONOTONIC is the performance counter and CLOCK_REALTIME the precise system time. Windows
 * moves its other clocks once per tick, every 15.6 ms unless a program asks for less.
 */

#include "wait.h"

#include <errno.h>
#include <time.h>

#include <atomic>

namespace px4_posix
{

namespace
{

constexpr int64_t NS_PER_S = 1000000000;

int64_t filetime_100ns(const FILETIME &time)
{
	return static_cast<int64_t>(static_cast<uint64_t>(time.dwHighDateTime) << 32 | time.dwLowDateTime);
}

} // namespace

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

	return Deadline{clock, time.tv_sec < INT64_MAX / NS_PER_S ? time.tv_sec *NS_PER_S + time.tv_nsec : INT64_MAX};
}

} // namespace px4_posix

int clock_gettime(clockid_t clock, struct timespec *now)
{
	if (clock < CLOCK_REALTIME || clock > CLOCK_THREAD_CPUTIME_ID) {
		errno = EINVAL;
		return -1;
	}

	const int64_t ns = px4_posix::clock_ns(clock);
	now->tv_sec = ns / px4_posix::NS_PER_S;
	now->tv_nsec = static_cast<long>(ns % px4_posix::NS_PER_S);
	return 0;
}
