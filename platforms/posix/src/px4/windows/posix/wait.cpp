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
 * @file wait.cpp
 *
 * Every thread that waits has one high-resolution timer. It carries the timeout, and it is what an
 * interruption signals, so one more object in WaitForMultipleObjects() is enough for both.
 */

#include "wait.h"

#include <errno.h>
#include <time.h>

#include <algorithm>

#ifndef CREATE_WAITABLE_TIMER_HIGH_RESOLUTION
#define CREATE_WAITABLE_TIMER_HIGH_RESOLUTION 0x00000002 // Windows 10 1803. Wine accepts and ignores it
#endif

namespace px4_posix
{

namespace
{

void WINAPI close_timer(void *timer) { CloseHandle(timer); }

HANDLE this_threads_timer()
{
	static const DWORD slot = FlsAlloc(close_timer);
	HANDLE timer = FlsGetValue(slot);

	if (!timer) {
		timer = CreateWaitableTimerExW(nullptr, nullptr, CREATE_WAITABLE_TIMER_HIGH_RESOLUTION, TIMER_ALL_ACCESS);
		FlsSetValue(slot, timer);
	}

	return timer;
}

} // namespace

int wait_for(const HANDLE *objects, DWORD count, const Deadline &deadline, Restart)
{
	HANDLE all[MAXIMUM_WAIT_OBJECTS];
	std::copy(objects, objects + count, all);
	all[count] = this_threads_timer();

	for (;;) {
		int64_t left = INT64_MAX;

		if (deadline.ns != INT64_MAX) {
			left = deadline.ns - clock_ns(deadline.clock);

			if (left > 0) {
				// nobody tells a waiting thread that the system time was set: look again every second
				const int64_t limit = deadline.clock == CLOCK_REALTIME ? 1000000000 : left;
				LARGE_INTEGER due;
				due.QuadPart = -(((left < limit ? left : limit) + 99) / 100);
				SetWaitableTimer(all[count], &due, 0, nullptr, nullptr, FALSE);
			}
		}

		const DWORD objects_waited_for = left > 0 ? count + 1 : count;
		const DWORD result = objects_waited_for
				     ? WaitForMultipleObjects(objects_waited_for, all, FALSE, left > 0 ? INFINITE : 0)
				     : WAIT_TIMEOUT;

		if (result < WAIT_OBJECT_0 + count) {
			return static_cast<int>(result - WAIT_OBJECT_0);
		}

		if (result == WAIT_FAILED) {
			return WAIT_BROKEN;
		}

		if (left <= 0) {
			return WAIT_TIMED_OUT;
		}
	}
}

int interrupted()
{
	errno = EINTR;
	return -1;
}

} // namespace px4_posix
