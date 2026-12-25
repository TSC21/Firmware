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
 * @file grp.h
 *
 * <grp.h>: the groups of Windows. For the numbers see <pwd.h>. gr_mem is always empty: who belongs to
 * a group of a domain can only be asked at its server.
 */

#pragma once

#include <px4_posix/linkage.h>

#include <sys/types.h>

struct group {
	char *gr_name;
	char *gr_passwd;
	gid_t gr_gid;
	char **gr_mem;
};

PX4_POSIX_C_BEGIN

struct group *px4_posix_getgrgid(gid_t gid);
int px4_posix_getgrgid_r(gid_t gid, struct group *entry, char *buffer, size_t size, struct group **result);
struct group *px4_posix_getgrnam(const char *name);
int px4_posix_getgrnam_r(const char *name, struct group *entry, char *buffer, size_t size, struct group **result);

PX4_POSIX_C_END

PX4_POSIX_INLINE_BEGIN

PX4_POSIX_INLINE struct group *getgrgid(gid_t gid) { return px4_posix_getgrgid(gid); }

PX4_POSIX_INLINE int getgrgid_r(gid_t gid, struct group *entry, char *buffer, size_t size, struct group **result)
{
	return px4_posix_getgrgid_r(gid, entry, buffer, size, result);
}

PX4_POSIX_INLINE struct group *getgrnam(const char *name) { return px4_posix_getgrnam(name); }

PX4_POSIX_INLINE int getgrnam_r(const char *name, struct group *entry, char *buffer, size_t size, struct group **result)
{
	return px4_posix_getgrnam_r(name, entry, buffer, size, result);
}

PX4_POSIX_INLINE_END
