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
 * @file wait.h
 *
 * <sys/wait.h>: the end of a child process. Children are what posix_spawn(), popen() and system() have
 * started. There are no process groups, so 0 stands for any child, like -1.
 */

#pragma once

#include <px4_posix/linkage.h>
#include <px4_posix/status.h>

#include <signal.h>
#include <sys/types.h>

#define WEXITED  4
#define WSTOPPED WUNTRACED
#define WNOWAIT  0x01000000

typedef enum { P_ALL, P_PID, P_PGID } idtype_t;

PX4_POSIX_C_BEGIN

int px4_posix_waitid(int kind, id_t id, siginfo_t *information, int options);
pid_t px4_posix_waitpid(pid_t pid, int *status, int options);

PX4_POSIX_C_END

PX4_POSIX_INLINE_BEGIN

PX4_POSIX_INLINE pid_t wait(int *status) { return px4_posix_waitpid(-1, status, 0); }

PX4_POSIX_INLINE int waitid(idtype_t kind, id_t id, siginfo_t *information, int options)
{
	return px4_posix_waitid(kind, id, information, options);
}

PX4_POSIX_INLINE pid_t waitpid(pid_t pid, int *status, int options) { return px4_posix_waitpid(pid, status, options); }

PX4_POSIX_INLINE_END
