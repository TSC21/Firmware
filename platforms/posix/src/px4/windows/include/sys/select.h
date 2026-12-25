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
 * @file select.h
 *
 * <sys/select.h>: sets of descriptors, one bit for each number.
 */

#pragma once

#include <px4_posix/descriptors.h>

#include <sys/time.h>
#include <time.h>

#ifndef WSADESCRIPTION_LEN // both versions of Winsock have an fd_set. <windows.h> includes the first one

#ifndef _WINSOCKAPI_
#define _WINSOCKAPI_ // a <windows.h> that comes later leaves it out
#endif

#define FD_SETSIZE 8192 // every descriptor that the C runtime can give out

typedef struct fd_set {
	uint64_t fds_bits[FD_SETSIZE / 64];
} fd_set;

PX4_POSIX_INLINE_BEGIN

PX4_POSIX_INLINE void FD_CLR(int fd, fd_set *set) { set->fds_bits[fd / 64] &= ~((uint64_t)1 << (fd % 64)); }
PX4_POSIX_INLINE int FD_ISSET(int fd, const fd_set *set) { return (int)(set->fds_bits[fd / 64] >> (fd % 64) & 1); }
PX4_POSIX_INLINE void FD_SET(int fd, fd_set *set) { set->fds_bits[fd / 64] |= (uint64_t)1 << (fd % 64); }

PX4_POSIX_INLINE void FD_ZERO(fd_set *set)
{
	for (int i = 0; i < FD_SETSIZE / 64; ++i) {
		set->fds_bits[i] = 0;
	}
}

PX4_POSIX_INLINE int pselect(int count, fd_set *readable, fd_set *writable, fd_set *exceptional,
			     const struct timespec *timeout, const sigset_t *mask)
{
	return px4_posix_select(count, readable ? readable->fds_bits : 0, writable ? writable->fds_bits : 0,
				exceptional ? exceptional->fds_bits : 0, timeout, mask);
}

PX4_POSIX_INLINE int select(int count, fd_set *readable, fd_set *writable, fd_set *exceptional, struct timeval *timeout)
{
	struct timespec time;

	if (timeout) {
		time.tv_sec = timeout->tv_sec;
		time.tv_nsec = timeout->tv_usec * 1000;
	}

	return pselect(count, readable, writable, exceptional, timeout ? &time : 0, 0);
}

PX4_POSIX_INLINE_END

#endif // WSADESCRIPTION_LEN
