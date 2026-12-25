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
 * @file conformance.h
 *
 * What the conformance tests share: assertions on errno, a temporary folder, time and child processes.
 */

#pragma once

// These two come first, because GoogleTest's header uses names that they declare
#include <stdio.h>
#include <unistd.h>

#include <gtest/gtest.h>

#include <errno.h>
#include <sys/types.h>

#include <chrono>
#include <initializer_list>
#include <string>
#include <vector>

/** Expects that a call returns -1 and sets errno to one of the given values: a number or {EPERM, EACCES}. */
#define EXPECT_ERRNO(call, ...) \
	do { \
		errno = 0; \
		const conformance::Outcome outcome{static_cast<long long>(call), errno}; \
		EXPECT_TRUE(outcome.failed_with(__VA_ARGS__)) << #call; \
	} while (false)

/**
 * Expects the error of POSIX, or one of those that a reference system gives instead. The layer has to give that of
 * POSIX. Where POSIX allows several errors, EXPECT_ERRNO() lists them.
 */
#ifdef _WIN32
#define EXPECT_POSIX_ERRNO(call, posix, ...) EXPECT_ERRNO(call, posix)
#else
#define EXPECT_POSIX_ERRNO(call, posix, ...) EXPECT_ERRNO(call, {posix, __VA_ARGS__})
#endif

/** Like EXPECT_ERRNO(), for calls that return a null pointer. */
#define EXPECT_NULL_ERRNO(call, ...) \
	do { \
		errno = 0; \
		const conformance::Outcome outcome{(call) == nullptr ? -1 : 0, errno}; \
		EXPECT_TRUE(outcome.failed_with(__VA_ARGS__)) << #call; \
	} while (false)

/** Defines a function that a test runs in a process of its own with conformance::spawn(). */
#define CHILD(name) \
	static int child_##name(const std::vector<std::string> &args); \
	static const conformance::Child child_entry_##name{#name, child_##name}; \
	static int child_##name([[maybe_unused]] const std::vector<std::string> &args)

namespace conformance
{

/** The largest amount of memory that this process has used at once, in KiB. */
long memory_kb();

/** What a call returned and left in errno. The braces of the macros above guarantee the order. */
struct Outcome {
	long long result;
	int error;

	testing::AssertionResult failed_with(std::initializer_list<int> expected) const;
	testing::AssertionResult failed_with(int expected) const { return failed_with({expected}); }
};

/** A folder of its own for each test, removed with everything in it. */
class TempFolder : public testing::Test
{
protected:
	TempFolder();
	~TempFolder() override;

	/** The path of a name inside the folder. */
	std::string path(const std::string &name) const { return _folder + "/" + name; }

	const std::string &folder() const { return _folder; }

private:
	std::string _folder;
};

/** Closes a descriptor at the end of the scope. */
class Fd
{
public:
	explicit Fd(int fd = -1) : _fd(fd) {}
	Fd(Fd &&other) noexcept : _fd(other.release()) {}
	Fd &operator=(Fd &&other) noexcept { reset(other.release()); return *this; }
	~Fd() { reset(); }

	operator int() const { return _fd; }

	int release()
	{
		const int fd = _fd;
		_fd = -1;
		return fd;
	}

	void reset(int fd = -1)
	{
		if (_fd >= 0) {
			close(_fd);
		}

		_fd = fd;
	}

private:
	int _fd;
};

struct Pipe {
	Pipe()
	{
		int fds[2] {-1, -1};
		EXPECT_EQ(pipe(fds), 0);
		reader.reset(fds[0]);
		writer.reset(fds[1]);
	}

	Fd reader;
	Fd writer;
};

/** Time since the construction. */
class Stopwatch
{
public:
	double seconds() const { return static_cast<double>(nanoseconds()) / 1e9; }
	double ms() const { return static_cast<double>(nanoseconds()) / 1e6; }

private:
	long long nanoseconds() const
	{
		return std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::steady_clock::now() - _start).count();
	}

	std::chrono::steady_clock::time_point _start{std::chrono::steady_clock::now()};
};

/** Lets a time pass that is shorter than any sleep. */
inline void spin(double ms)
{
	for (const Stopwatch time; time.ms() < ms;) {}
}

using ChildFunction = int (*)(const std::vector<std::string> &args);

struct Child {
	Child(const char *name, ChildFunction function);
};

/** The major version of Wine, or 0 anywhere else. */
int wine_version();

/** The path of this program, to start it again. */
const std::string &program();

/** Writes to a pipe or socket until nothing more fits, and leaves it in non-blocking mode. */
size_t fill(int fd);

} // namespace conformance
