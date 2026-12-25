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
 * @file pwd.h
 *
 * <pwd.h>: the accounts of Windows as POSIX users.
 *
 * A uid is the last part of the account's SID. Windows does not guarantee that it is unique, so an
 * account of the computer and one of a domain can have the same. A uid is looked up among the
 * accounts of the domain that the caller belongs to. No uid is 0, because Windows has no user whose
 * access is not checked.
 *
 * pw_passwd is "*". Windows has no function to list all users for getpwent().
 */

#pragma once

#include <px4_posix/linkage.h>

#include <sys/types.h>

struct passwd {
	char *pw_name;
	char *pw_passwd;
	uid_t pw_uid;
	gid_t pw_gid;
	char *pw_gecos;
	char *pw_dir;
	char *pw_shell;
};

PX4_POSIX_C_BEGIN

struct passwd *px4_posix_getpwnam(const char *name);
int px4_posix_getpwnam_r(const char *name, struct passwd *entry, char *buffer, size_t size, struct passwd **result);
struct passwd *px4_posix_getpwuid(uid_t uid);
int px4_posix_getpwuid_r(uid_t uid, struct passwd *entry, char *buffer, size_t size, struct passwd **result);

PX4_POSIX_C_END

PX4_POSIX_INLINE_BEGIN

PX4_POSIX_INLINE struct passwd *getpwnam(const char *name) { return px4_posix_getpwnam(name); }

PX4_POSIX_INLINE int getpwnam_r(const char *name, struct passwd *entry, char *buffer, size_t size, struct passwd **result)
{
	return px4_posix_getpwnam_r(name, entry, buffer, size, result);
}

PX4_POSIX_INLINE struct passwd *getpwuid(uid_t uid) { return px4_posix_getpwuid(uid); }

PX4_POSIX_INLINE int getpwuid_r(uid_t uid, struct passwd *entry, char *buffer, size_t size, struct passwd **result)
{
	return px4_posix_getpwuid_r(uid, entry, buffer, size, result);
}

PX4_POSIX_INLINE_END
