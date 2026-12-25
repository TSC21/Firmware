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
 * @file guarded_handle.h
 */

#pragma once

#include "lock.h"

#include <utility>

namespace px4_posix
{

/**
 * A handle that several threads use. close() in one of them waits until the others have ended their
 * call, so that no call reaches a new object to which Windows has given the same number.
 */
class GuardedHandle
{
public:
	explicit GuardedHandle(HANDLE handle = INVALID_HANDLE_VALUE) : _handle(handle) {}
	~GuardedHandle() { close(); }

	GuardedHandle(const GuardedHandle &) = delete;
	GuardedHandle &operator=(const GuardedHandle &) = delete;

	void close() { open(INVALID_HANDLE_VALUE); }

	/** Closes the handle that it had. */
	void open(HANDLE handle)
	{
		const HANDLE previous = exchange(handle);

		if (previous != INVALID_HANDLE_VALUE) {
			CloseHandle(previous);
		}
	}

	/** Hands the handle to the caller. */
	HANDLE take() { return exchange(INVALID_HANDLE_VALUE); }

	/** One call of one thread. The handle is INVALID_HANDLE_VALUE after close(). */
	class Use
	{
	public:
		explicit Use(GuardedHandle &owner) : handle(owner._handle), _guard(owner._lock) {}

		const HANDLE &handle;

	private:
		const LockGuard _guard;
	};

private:
	HANDLE exchange(HANDLE handle)
	{
		const LockGuard guard(_lock);
		return std::exchange(_handle, handle);
	}

	SRWLOCK _lock = SRWLOCK_INIT;
	HANDLE _handle;
};

} // namespace px4_posix
