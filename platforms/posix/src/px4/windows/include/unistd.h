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
 * @file unistd.h
 *
 * <unistd.h>. Functions for descriptors are here. The other owners of the layer declare theirs in
 * their own files: names and contents of files, processes and ids in px4_posix/files.h, sleeping
 * in px4_posix/threads.h.
 */

#pragma once

#include <px4_posix/descriptors.h>
#include <px4_posix/files.h>
#include <px4_posix/threads.h>

#include <stddef.h>
#include <stdint.h>
#include <sys/types.h>

#define STDIN_FILENO 0
#define STDOUT_FILENO 1
#define STDERR_FILENO 2

PX4_POSIX_INLINE_BEGIN

PX4_POSIX_INLINE int close(int fd) { return px4_posix_close(fd); }
PX4_POSIX_INLINE int dup(int fd) { return px4_posix_dup(fd); }
PX4_POSIX_INLINE int dup2(int fd, int wanted) { return px4_posix_dup2(fd, wanted, 0); }
PX4_POSIX_INLINE ssize_t read(int fd, void *buffer, size_t count) { return px4_posix_read(fd, buffer, count); }
PX4_POSIX_INLINE ssize_t write(int fd, const void *buffer, size_t count) { return px4_posix_write(fd, buffer, count); }
PX4_POSIX_INLINE int isatty(int fd) { return px4_posix_isatty(fd); }

PX4_POSIX_INLINE_END
