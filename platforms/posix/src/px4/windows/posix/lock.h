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
 * @file lock.h
 *
 * Locks of the layer. A scope that owns one moves memory or makes a call that does not block.
 */

#pragma once

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

extern "C" BOOLEAN NTAPI RtlDllShutdownInProgress(void); // no header has it

namespace px4_posix
{

/**
 * Whether the calling thread is the last one of a process that ends.
 *
 * Windows first stops all other threads, wherever they are, and then runs the destructors of the static
 * objects in its DLLs. PX4 can be in one of them. A stopped thread may own any lock and may have left
 * any list half changed. But no thread is left to lock out or to wake, so the layer does neither.
 */
inline bool is_alone() { return RtlDllShutdownInProgress(); }

/** Owns a lock until the end of the scope. */
class LockGuard
{
public:
	explicit LockGuard(SRWLOCK &lock)
	{
		if (!is_alone()) {
			AcquireSRWLockExclusive(&lock);
			_lock = &lock;
		}
	}

	~LockGuard()
	{
		if (_lock) {
			ReleaseSRWLockExclusive(_lock);
		}
	}

	LockGuard(const LockGuard &) = delete;
	LockGuard &operator=(const LockGuard &) = delete;

private:
	SRWLOCK *_lock{nullptr};
};

/** The same for a scope that only reads. Several threads can own the lock in this way at once. */
class SharedLockGuard
{
public:
	explicit SharedLockGuard(SRWLOCK &lock)
	{
		if (!is_alone()) {
			AcquireSRWLockShared(&lock);
			_lock = &lock;
		}
	}

	~SharedLockGuard()
	{
		if (_lock) {
			ReleaseSRWLockShared(_lock);
		}
	}

	SharedLockGuard(const SharedLockGuard &) = delete;
	SharedLockGuard &operator=(const SharedLockGuard &) = delete;

private:
	SRWLOCK *_lock{nullptr};
};

} // namespace px4_posix
