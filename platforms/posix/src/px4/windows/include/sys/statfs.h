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
 * @file statfs.h
 *
 * <sys/statfs.h> of Linux, on top of statvfs(). Windows has no f_type, so there is none.
 */

#pragma once

#ifdef __GNUC__
#pragma GCC system_header // -Wshadow does not like a function with the name of a struct
#endif

#include <sys/statvfs.h>

struct statfs {
	unsigned long f_bsize;
	fsblkcnt_t f_blocks;
	fsblkcnt_t f_bfree;
	fsblkcnt_t f_bavail;
	fsfilcnt_t f_files;
	fsfilcnt_t f_ffree;
	unsigned long f_namelen;
	unsigned long f_flags;
};

PX4_POSIX_INLINE_BEGIN

PX4_POSIX_INLINE int px4_posix_to_statfs(int result, const struct statvfs *from, struct statfs *to)
{
	if (result == 0) {
		to->f_bsize = from->f_frsize;
		to->f_blocks = from->f_blocks;
		to->f_bfree = from->f_bfree;
		to->f_bavail = from->f_bavail;
		to->f_files = from->f_files;
		to->f_ffree = from->f_ffree;
		to->f_namelen = from->f_namemax;
		to->f_flags = from->f_flag;
	}

	return result;
}

PX4_POSIX_INLINE int statfs(const char *path, struct statfs *status)
{
	struct statvfs values;
	return px4_posix_to_statfs(px4_posix_statvfs(path, &values), &values, status);
}

PX4_POSIX_INLINE int fstatfs(int fd, struct statfs *status)
{
	struct statvfs values;
	return px4_posix_to_statfs(px4_posix_fstatvfs(fd, &values), &values, status);
}

PX4_POSIX_INLINE_END
