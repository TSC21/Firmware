/****************************************************************************
 *
 *   Copyright (c) 2026 PX4 Development Team. All rights reserved.
 *
 *   Redistribution and use in source and binary forms, with or without
 *   modification, are permitted provided that the following conditions
 *   are met:
 *
 *   1. Redistributions of source code must retain the above copyright
 *      notice, this list of conditions and the following disclaimer.
 *   2. Redistributions in binary form must reproduce the above copyright
 *      notice, this list of conditions and the following disclaimer in
 *      the documentation and/or other materials provided with the
 *      distribution.
 *   3. Neither the name PX4 nor the names of its contributors may be
 *      used to endorse or promote products derived from this software
 *      without specific prior written permission.
 *
 *   THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS
 *   "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT
 *   LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS
 *   FOR A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE
 *   COPYRIGHT OWNER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT,
 *   INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING,
 *   BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS
 *   OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED
 *   AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT
 *   LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN
 *   ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE
 *   POSSIBILITY OF SUCH DAMAGE.
 *
 ****************************************************************************/

/**
 * @file signals.h
 *
 * Handlers for tests that are put back at the end of the scope.
 */

#pragma once

#include "conformance.h"

#include <pthread.h>
#include <signal.h>

#include <atomic>

namespace conformance
{

/** Installs a handler for a signal, by default one that counts, and puts the old one back at the end. */
class Handler
{
public:
	explicit Handler(int number, int flags = 0, void (*function)(int) = nullptr) : _number(number)
	{
		struct sigaction action {};
		action.sa_handler = function ? function : count;
		action.sa_flags = flags;
		EXPECT_EQ(sigemptyset(&action.sa_mask), 0);
		EXPECT_EQ(sigaction(number, &action, &_saved), 0);
		calls = 0;
	}

	~Handler() { EXPECT_EQ(sigaction(_number, &_saved, nullptr), 0); }

	/** Calls of the counting handler since the construction, and the thread of the last one. */
	static inline std::atomic<int> calls{0};
	static inline std::atomic<pthread_t> thread{};

private:
	static void count(int)
	{
		thread = pthread_self();
		calls++;
	}

	const int _number;
	struct sigaction _saved {};
};

inline sigset_t set_of(std::initializer_list<int> numbers)
{
	sigset_t set;
	EXPECT_EQ(sigemptyset(&set), 0);

	for (int number : numbers) {
		EXPECT_EQ(sigaddset(&set, number), 0);
	}

	return set;
}

/** Blocks signals for the calling thread until the end of the scope. */
class Blocked
{
public:
	explicit Blocked(std::initializer_list<int> numbers)
	{
		const sigset_t set = set_of(numbers);
		EXPECT_EQ(pthread_sigmask(SIG_BLOCK, &set, &_saved), 0);
	}

	~Blocked() { EXPECT_EQ(pthread_sigmask(SIG_SETMASK, &_saved, nullptr), 0); }

private:
	sigset_t _saved;
};

} // namespace conformance
