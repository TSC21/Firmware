/****************************************************************************
 *
 *   Copyright (c) 2026 PX4 Development Team. All rights reserved.
 *
 *   Redistribution and use in source and binary forms, with or without
 *   modification, are permitted provided that the following conditions
 *   are met:
 *
 *   1. Redistributions of source code must retain the above copyright
 *      notice, this list of conditions and the following disclaimer.
 *   2. Redistributions in binary form must reproduce the above copyright
 *      notice, this list of conditions and the following disclaimer in
 *      the documentation and/or other materials provided with the
 *      distribution.
 *   3. Neither the name PX4 nor the names of its contributors may be
 *      used to endorse or promote products derived from this software
 *      without specific prior written permission.
 *
 *   THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS
 *   "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT
 *   LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS
 *   FOR A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE
 *   COPYRIGHT OWNER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT,
 *   INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING,
 *   BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS
 *   OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED
 *   AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT
 *   LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN
 *   ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE
 *   POSSIBILITY OF SUCH DAMAGE.
 *
 ****************************************************************************/

/**
 * @file clocks.h
 *
 * Points in time for functions that take a deadline.
 */

#pragma once

#include "conformance.h"

#include <time.h>

namespace conformance
{

/** A number that names no clock on any system. macOS has an enumeration of 32 values here. */
constexpr clockid_t kNoClock = static_cast<clockid_t>(29);

inline timespec now(clockid_t clock)
{
	timespec time{};
	EXPECT_EQ(clock_gettime(clock, &time), 0);
	return time;
}

inline long long nanoseconds(const timespec &time)
{
	return static_cast<long long>(time.tv_sec) * 1000000000LL + time.tv_nsec;
}

inline timespec from_nanoseconds(long long value)
{
	timespec time{};
	time.tv_sec = static_cast<time_t>(value / 1000000000LL);
	time.tv_nsec = static_cast<long>(value % 1000000000LL);
	return time;
}

/** The time on a clock some milliseconds from now, or before now. */
inline timespec in_ms(clockid_t clock, double ms)
{
	return from_nanoseconds(nanoseconds(now(clock)) + static_cast<long long>(ms * 1e6));
}

/** Whether a clock has reached a deadline: a wait that times out earlier is wrong. */
inline bool reached(clockid_t clock, const timespec &deadline)
{
	return nanoseconds(now(clock)) >= nanoseconds(deadline);
}

} // namespace conformance
