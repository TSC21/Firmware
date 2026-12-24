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
 * @file time.h
 *
 * <time.h>: calendar functions of the C runtime, and the clocks, sleeps and timers of POSIX.
 *
 * Limits: processor time moves in steps of about 16 ms. clock_settime() fails with EPERM for every user,
 * because a flight simulation has no business with the clock of the computer.
 */

#pragma once

#include <px4_posix/threads.h> // clockid_t, timer_t

// Before the header of the runtime, because mingw-w64 has one with 32-bit seconds in it. Winsock has
// the same, so a file that needs both headers includes <winsock2.h> first and gets Winsock's type.
#if !defined(_TIMEVAL_DEFINED) && !defined(_WINSOCK2API_) && !defined(_WINSOCKAPI_)
#define _TIMEVAL_DEFINED
struct timeval {
	long long tv_sec;
	long tv_usec;
};
#endif

#define WIN_PTHREADS_TIME_H // leaves out the clocks of winpthreads, which mingw-w64's <time.h> includes

// The runtime declares these names for functions that do something else. While its header is read they
// have other names, so that they are free for the functions below: its clock() is not the time of the
// processor but the time since the start of the program, in 32 bits, and msvcrt.dll has no timespec_get()
#define clock px4_runtime_clock
#define clock_t px4_runtime_clock_t
#define timespec_get px4_runtime_timespec_get

#if defined(_MSC_VER) && !defined(__clang__)
#include <../ucrt/time.h> // cl.exe has no #include_next
#else
#ifdef __GNUC__
#pragma GCC system_header // #include_next is an extension
#endif
#include_next <time.h>
#endif

#undef clock
#undef clock_t
#undef timespec_get
#undef CLOCKS_PER_SEC

typedef long long clock_t;
#define CLOCKS_PER_SEC ((clock_t)1000000)

#ifdef _MSC_VER // mingw-w64 has it together with struct timespec
struct itimerspec {
	struct timespec it_interval;
	struct timespec it_value;
};
#endif

#ifndef TIME_UTC
#define TIME_UTC 1
#endif

#define CLOCK_REALTIME           0
#define CLOCK_MONOTONIC          1
#define CLOCK_PROCESS_CPUTIME_ID 2
#define CLOCK_THREAD_CPUTIME_ID  3

#define TIMER_ABSTIME 1

PX4_POSIX_C_BEGIN

int clock_getcpuclockid(int pid, clockid_t *clock);
int clock_getres(clockid_t clock, struct timespec *resolution);
int clock_gettime(clockid_t clock, struct timespec *now);
int clock_nanosleep(clockid_t clock, int flags, const struct timespec *request, struct timespec *remaining);
int clock_settime(clockid_t clock, const struct timespec *now);
int nanosleep(const struct timespec *request, struct timespec *remaining);

struct sigevent; // <signal.h>
int timer_create(clockid_t clock, struct sigevent *event, timer_t *id);
int timer_delete(timer_t id);
int timer_getoverrun(timer_t id);
int timer_gettime(timer_t id, struct itimerspec *value);
int timer_settime(timer_t id, int flags, const struct itimerspec *value, struct itimerspec *old_value);

clock_t px4_posix_clock(void);

PX4_POSIX_C_END

PX4_POSIX_INLINE_BEGIN

PX4_POSIX_INLINE clock_t clock(void) { return px4_posix_clock(); }

PX4_POSIX_INLINE int timespec_get(struct timespec *now, int base)
{
	return base == TIME_UTC && clock_gettime(CLOCK_REALTIME, now) == 0 ? base : 0;
}

PX4_POSIX_INLINE_END
