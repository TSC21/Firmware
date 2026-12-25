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
 * <sys/time.h>: time with microseconds.
 */

#pragma once

#include <px4_posix/linkage.h>
#include <sys/types.h>

#include <time.h> // struct timeval

#include <sys/select.h>

PX4_POSIX_C_BEGIN

int px4_posix_gettimeofday(struct timeval *now);
int px4_posix_utimensat(int directory, const char *path, const struct timespec times[2], int flags); // of <sys/stat.h>

PX4_POSIX_C_END

PX4_POSIX_INLINE_BEGIN

// Not in POSIX any more, but in every system. Not a function with this name in the layer: the libstdc++ of a GCC with
// the thread model win32 calls that of mingw-w64, whose struct timeval has 32-bit numbers
PX4_POSIX_INLINE int gettimeofday(struct timeval *now, void *time_zone)
{
	(void)time_zone; // has no effect
	return px4_posix_gettimeofday(now);
}

PX4_POSIX_INLINE int utimes(const char *path, const struct timeval times[2])
{
	struct timespec converted[2];

	for (int i = 0; times && i < 2; i++) {
		converted[i].tv_sec = times[i].tv_sec;
		converted[i].tv_nsec = times[i].tv_usec * 1000;
	}

	return px4_posix_utimensat(-100 /* AT_FDCWD */, path, times ? converted : 0, 0);
}

PX4_POSIX_INLINE_END
