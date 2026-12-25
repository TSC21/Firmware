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
 * @file host.cpp
 */

#define PX4_POSIX_RUNTIME_STDLIB // <stdlib.h> declares the exit() of the runtime in this file,
#define PX4_POSIX_RUNTIME_STDIO  // and so does <stdio.h>, because perror() is in both

#include "descriptor.h"

#include <px4_posix/host.h>

#include <fcntl.h>
#include <stdlib.h>

extern "C" [[noreturn]] void px4_posix_exit(int status);
extern "C" int px4_posix_chdir(const char *path);

static const struct px4_posix_host *present_host = nullptr;

namespace
{

/**
 * Descriptors 0, 1 and 2 of a library: an empty input, and the function of the host. The runtime can be the one that
 * the host uses, so PX4 must not close or replace those that are open there. Its shells for MAVLink do (pxh.cpp).
 */
class HostStream final : public px4_posix::Object
{
public:
	explicit HostStream(int fd) : Object(px4_posix::Kind::host, fd == 0 ? O_RDONLY : O_WRONLY), _fd(fd) {}

	ssize_t read(void *, size_t) override { return 0; }
	ssize_t write(const void *data, size_t count) override
	{
		present_host->write(present_host->context, _fd, static_cast<const char *>(data), count);
		return static_cast<ssize_t>(count);
	}

	short poll(short events) override { return events & (px4_posix::READABLE | px4_posix::WRITABLE); }
	HANDLE handle() const override { return nullptr; }

private:
	const int _fd;
};

} // namespace

const struct px4_posix_host *px4_posix_get_host(void) { return present_host; }

void px4_posix_set_host(const struct px4_posix_host *host)
{
	present_host = host;

	for (int fd = 0; fd <= 2; fd++) {
		px4_posix::replace_standard_descriptor(fd, new HostStream(fd));
	}

	px4_posix_chdir("."); // from now on the layer remembers the directory itself
}

void px4_posix_exit(int status)
{
	if (present_host != nullptr) {
		present_host->exit(present_host->context, status);
	}

	exit(status);
}
