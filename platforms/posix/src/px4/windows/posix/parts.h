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
 * @file parts.h
 *
 * The buffers of readv(), writev(), recvmsg() and sendmsg().
 */

#pragma once

#include <errno.h>
#include <limits.h>
#include <sys/types.h>
#include <sys/uio.h>

#include <algorithm>
#include <memory>
#include <new>

namespace px4_posix
{

/**
 * One buffer in place of several. An object transfers one buffer at a time, and what these functions
 * transfer has to stay together: a datagram, or a short write to a pipe.
 */
class Parts
{
public:
	Parts(const struct iovec *parts, int count) : _parts(parts), _count(count) {}

	/** False with errno. `invalid` is errno for a number of parts out of range. */
	bool allocate(int invalid)
	{
		if (_count < 1 || _count > IOV_MAX) {
			errno = invalid;
			return false;
		}

		for (int i = 0; i < _count; ++i) {
			if (_parts[i].iov_len > static_cast<size_t>(SSIZE_MAX) - _size) {
				errno = EINVAL;
				return false;
			}

			_size += _parts[i].iov_len;
		}

		_data.reset(new (std::nothrow) char[_size + 1]);

		if (!_data) {
			errno = ENOMEM;
			return false;
		}

		return true;
	}

	char *data() const { return _data.get(); }
	size_t size() const { return _size; }

	/** Copies the parts to the buffer. */
	void gather()
	{
		char *position = data();

		for (int i = 0; i < _count; ++i) {
			position = std::copy_n(static_cast<const char *>(_parts[i].iov_base), _parts[i].iov_len, position);
		}
	}

	/** Copies the first `length` bytes of the buffer to the parts. */
	void scatter(ssize_t length)
	{
		const char *position = data();

		for (int i = 0; i < _count && length > 0; ++i) {
			const size_t part = std::min(_parts[i].iov_len, static_cast<size_t>(length));
			std::copy_n(position, part, static_cast<char *>(_parts[i].iov_base));
			position += part;
			length -= part;
		}
	}

private:
	const struct iovec *_parts;
	int _count;
	size_t _size{0};
	std::unique_ptr<char[]> _data;
};

} // namespace px4_posix
