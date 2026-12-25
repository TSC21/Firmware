/*
 * Copyright (c) 2026 PX4 Development Team. All rights reserved.
 * SPDX-License-Identifier: BSD-3-Clause
 */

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
 *
 * The layer keeps data for each thread that calls it. Windows ends them with the fiber that made the
 * first call, so a host that runs its jobs in fibers calls PX4 from one that lives as long as the thread.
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
