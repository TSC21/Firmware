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
 * @file host.h
 *
 * For px4 as a library inside another program, the host.
 *
 * The working directory, the environment, the standard streams and the end of the process belong to
 * the host then. After px4_posix_set_host() the layer leaves them alone:
 *
 *  - chdir() and setenv() have an effect on the functions of this layer only. The working directory
 *    may have any length.
 *  - What the library writes to stdout and stderr, or to the descriptors 1 and 2, goes to a function
 *    of the host. dup2() on them does not change those of the process.
 *  - exit() calls a function of the host.
 */

#pragma once

#include <px4_posix/linkage.h>

#include <stddef.h>

struct px4_posix_host {
	void *context; // for the functions below

	/** Gets what is written to stdout (1) or stderr (2), as it would have reached the descriptor. */
	void (*write)(void *context, int fd, const char *data, size_t size);

	/** Must not return. It can end the calling thread. */
	void (*exit)(void *context, int status);
};

PX4_POSIX_C_BEGIN

/** Has to come before the first use of the working directory, the environment and the streams. The host stays valid for good. */
void px4_posix_set_host(const struct px4_posix_host *host);

/** The host, or null if this is a program of its own. */
const struct px4_posix_host *px4_posix_get_host(void);

PX4_POSIX_C_END
