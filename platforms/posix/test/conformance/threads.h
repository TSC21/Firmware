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
 * @file threads.h
 *
 * Threads and locks for tests. The threads come from pthread_create(), because std::thread does not use it with
 * every compiler.
 */

#pragma once

#include "conformance.h"

#include <pthread.h>

#include <functional>
#include <memory>
#include <thread>

namespace conformance
{

/** A thread that runs a function and is joined at the end of the scope. */
class Thread
{
public:
	explicit Thread(std::function<void()> function) : _function(new std::function<void()>(std::move(function)))
	{
		const int error = pthread_create(&_id, nullptr, run, _function.get());
		EXPECT_EQ(error, 0);
		_joinable = error == 0;
	}

	Thread(Thread &&other) noexcept : _function(std::move(other._function)), _id(other._id), _joinable(other._joinable)
	{
		other._joinable = false;
	}

	~Thread() { join(); }

	pthread_t id() const { return _id; }

	void *join()
	{
		void *result = nullptr;

		if (_joinable) {
			_joinable = false;
			EXPECT_EQ(pthread_join(_id, &result), 0);
		}

		return result;
	}

private:
	static void *run(void *function)
	{
		(*static_cast<std::function<void()> *>(function))();
		return nullptr;
	}

	std::unique_ptr<std::function<void()>> _function;
	pthread_t _id{};
	bool _joinable{false};
};

} // namespace conformance
