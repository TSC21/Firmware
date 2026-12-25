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
 * How a thread blocks and how others end that, see wait.h and Bell in thread.h.
 */

#include "thread.h"

#include <errno.h>
#include <time.h>

#include <algorithm>

#ifndef CREATE_WAITABLE_TIMER_HIGH_RESOLUTION
#define CREATE_WAITABLE_TIMER_HIGH_RESOLUTION 0x00000002 // Windows 10 1803
#endif

namespace px4_posix
{

namespace threads
{

Bell::~Bell()
{
	if (_timer) {
		CloseHandle(_timer);
		_timer = nullptr; // the one of `last_thread` may be used once more
	}
}

void Bell::ring()
{
	_news.fetch_add(1);

	if (is_alone()) {
		return;
	}

	if (_on_timer.load()) {
		// A time in the past, so the timer expires at once. A relative time would wait for the next tick
		LARGE_INTEGER past;
		past.QuadPart = 0;
		SetWaitableTimer(_timer, &past, 0, nullptr, nullptr, FALSE);

	} else {
		WakeByAddressSingle(&_news);
	}
}

DWORD Bell::wait(uint32_t seen, const Deadline &deadline, const HANDLE *objects, DWORD count)
{
	if (count == 0 && deadline.ns == NEVER.ns) {
		if (is_alone()) { // this wait has no end
			TerminateProcess(GetCurrentProcess(), EXIT_BY_SIGNAL | SIGABRT);
		}

		WaitOnAddress(&_news, &seen, sizeof(seen), INFINITE);
		return count;
	}

	if (!_timer) {
		// Wine accepts the flag and ignores it, its timers are precise anyway
		_timer = CreateWaitableTimerExW(nullptr, nullptr, CREATE_WAITABLE_TIMER_HIGH_RESOLUTION, TIMER_ALL_ACCESS);

		if (!_timer) { // Windows is out of memory: look again every millisecond
			Sleep(1);
			const DWORD result = count ? WaitForMultipleObjects(count, objects, FALSE, 0) : WAIT_TIMEOUT;
			return result == WAIT_TIMEOUT ? count : result;
		}
	}

	if (deadline.ns != NEVER.ns) {
		const int64_t left = deadline.ns - clock_ns(deadline.clock);

		if (left <= 0) {
			return count;
		}

		// Nobody tells a waiting thread that the system time was set: look again every second
		const int64_t limit = deadline.clock == CLOCK_REALTIME ? 1000000000 : INT64_MAX - 100;
		LARGE_INTEGER due;
		due.QuadPart = -((std::min(left, limit) + 99) / 100);
		SetWaitableTimer(_timer, &due, 0, nullptr, nullptr, FALSE);
	}

	HANDLE all[MAXIMUM_WAIT_OBJECTS];
	std::copy(objects, objects + count, all);
	all[count] = _timer;
	DWORD result = count;
	_on_timer.store(true);

	if (_news.load() == seen) {
		result = WaitForMultipleObjects(count + 1, all, FALSE, INFINITE);
	}

	_on_timer.store(false);
	return result;
}

} // namespace threads

using namespace threads;

namespace
{

/** Blocks other signals than usual until the end of the scope. */
class Mask
{
public:
	Mask(Thread &self, const sigset_t *mask) : _self(self), _blocked(self.blocked)
	{
		if (mask) {
			_self.blocked = *mask;
		}
	}

	~Mask() { _self.blocked = _blocked; }

	Mask(const Mask &) = delete;
	Mask &operator=(const Mask &) = delete;

private:
	Thread &_self;
	const sigset_t _blocked;
};

} // namespace

int wait_for(const HANDLE *objects, DWORD count, const Deadline &deadline, Restart restart, const sigset_t *mask)
{
	Thread &self = current();
	const Mask during_the_wait(self, mask);

	for (;;) {
		const uint32_t seen = self.bell.news();
		const Handled handled = is_cancelled(self) ? Handled::interrupting : run_signal_handlers(self);
		int end = 0;

		if (handled == Handled::interrupting || (handled == Handled::restartable && restart == Restart::never)) {
			end = WAIT_INTERRUPTED;

		} else if (has_passed(deadline)) {
			end = WAIT_TIMED_OUT;
		}

		// The objects come first: they are looked at once more before the wait ends for another reason
		const DWORD result = !end ? self.bell.wait(seen, deadline, objects, count)
				     : count ? WaitForMultipleObjects(count, objects, FALSE, 0) : WAIT_TIMEOUT;

		if (result < count) {
			return static_cast<int>(result);
		}

		if (result == WAIT_FAILED) {
			return WAIT_BROKEN;
		}

		if (end) {
			return end;
		}
	}
}

int interrupted()
{
	pthread_testcancel();
	errno = EINTR;
	return -1;
}

} // namespace px4_posix
