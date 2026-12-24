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
 * @file descriptors.h
 *
 * What the headers for descriptors, sockets and terminals forward to. The types need no definition
 * here, so that the implementation can include this file next to the headers of Windows.
 */

#pragma once

#include <px4_posix/linkage.h>
#include <sys/types.h>

struct iovec;
struct pollfd;
struct termios;
struct timespec;
struct winsize;

PX4_POSIX_C_BEGIN

// <unistd.h>, <fcntl.h>, <sys/ioctl.h>, <sys/uio.h>
int px4_posix_close(int fd);
int px4_posix_dup(int fd);
int px4_posix_dup2(int fd, int wanted);
int px4_posix_dup3(int fd, int wanted, int flags);
int px4_posix_fcntl(int fd, int command, int argument);
int px4_posix_ioctl(int fd, unsigned long request, void *argument);
int px4_posix_isatty(int fd);
ssize_t px4_posix_read(int fd, void *buffer, size_t count);
ssize_t px4_posix_readv(int fd, const struct iovec *parts, int count);
ssize_t px4_posix_write(int fd, const void *buffer, size_t count);
ssize_t px4_posix_writev(int fd, const struct iovec *parts, int count);

// <poll.h>, <sys/select.h>
int px4_posix_poll(struct pollfd *entries, unsigned long count, int timeout_ms);
int px4_posix_ppoll(struct pollfd *entries, unsigned long count, const struct timespec *timeout, const sigset_t *mask);
int px4_posix_select(int count, uint64_t *readable, uint64_t *writable, uint64_t *exceptional,
		     const struct timespec *timeout, const sigset_t *mask);

// <termios.h>
int px4_posix_tcdrain(int fd);
int px4_posix_tcflow(int fd, int action);
int px4_posix_tcflush(int fd, int queue);
int px4_posix_tcgetattr(int fd, struct termios *attributes);
int px4_posix_tcgetwinsize(int fd, struct winsize *size);
int px4_posix_tcsendbreak(int fd, int duration);
int px4_posix_tcsetattr(int fd, int action, const struct termios *attributes);
int px4_posix_tcsetwinsize(int fd, const struct winsize *size);

PX4_POSIX_C_END
