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
 * @file descriptor.h
 *
 * The descriptor space of the POSIX layer.
 *
 * POSIX names files, pipes, sockets and terminals with one set of small numbers. Windows has three:
 * the descriptors of the C runtime, HANDLE and SOCKET. The layer uses the numbers of the runtime,
 * because fopen(), fileno() and third-party code live there, and keeps a table that says what a
 * number refers to. So a new descriptor is the lowest free one, two objects never share a number,
 * and code that calls the runtime directly cannot hit the wrong object.
 *
 *
 * What the runtime sees
 *
 * Every descriptor of the layer occupies a slot of the runtime. Object::runtime_handle() decides
 * what is in it:
 *
 *  - A handle. The slot gets a duplicate, and functions of the runtime work on the same object:
 *    fdopen(), or printf() after dup2(fd, 1). Files, pipes and the console do this. PX4 needs it
 *    for pipes, because its shells put one on 1 and 2 (pxh.cpp, mavlink_shell.cpp). The runtime
 *    reads and writes without OVERLAPPED, so the handle has to allow that.
 *  - Nothing, for sockets and serial ports. The slot gets a handle without access rights, and
 *    functions of the runtime fail with EBADF.
 *
 * A descriptor that the runtime has opened itself (0, 1 and 2, fopen()) gets an object when the
 * layer meets it for the first time.
 *
 *
 * Life of an object
 *
 * An Object is what POSIX calls an open file description: all duplicates of a descriptor share it.
 * find() returns a counted reference, which keeps the object alive while a function uses it. When
 * close() removes the last descriptor of an object,
 *
 *  1. Object::close() gives up what others may wait for, for example the port of a socket;
 *  2. threads that wait for the object wake up, and their calls fail with EBADF. POSIX leaves open
 *     what happens to them: on macOS and the BSDs they wake up as well, on Linux they go on waiting;
 *  3. the object goes away with the last reference. A number or a handle that Windows gives out
 *     again never reaches a function that began before the close().
 *
 *
 * Blocking
 *
 * Functions of an object never block, whether O_NONBLOCK is set or not. What they cannot do at once
 * fails with EAGAIN. The callers in descriptor.cpp do the rest for all kinds alike: without
 * O_NONBLOCK they wait until poll() reports the object ready, and try again. The wait also ends with
 * a timeout, a signal, a cancellation or the close() of another thread. Reading and writing a file
 * on a disk does not count as blocking.
 */

#pragma once

#include "error.h"

#include <sys/types.h>

#include <atomic>

#include <windows.h>

namespace px4_posix
{

enum class Kind : unsigned char { file, directory, pipe, socket, serial, console };

/** A thread that waits for an object. Lives in the frame of the function that waits. */
struct Waiter {
	HANDLE event;           ///< manual-reset event of the thread, one for everything it waits for
	short events;           ///< what the thread waits for: POLLIN, POLLOUT, ...
	OVERLAPPED operation{}; ///< for a request that Object::watch() starts
	Waiter *next{nullptr};
};

class Object
{
public:
	/** @param open_flags the flags of open(), of which the access mode and the status flags are kept */
	Object(Kind object_kind, int open_flags);

	Object(const Object &) = delete;
	Object &operator=(const Object &) = delete;

	const Kind kind;

	/** What fcntl(F_GETFL) returns. F_SETFL changes O_APPEND and O_NONBLOCK. */
	std::atomic<int> flags;

	/**
	 * Transfer what is possible now and return the number of bytes, 0 for the end of the data, or
	 * -1 with errno. The caller has checked the access mode, and `count` is neither 0 nor above
	 * INT_MAX. (A socket also gets 0, which is an empty datagram.)
	 */
	virtual ssize_t read(void *buffer, size_t count) = 0;
	virtual ssize_t write(const void *buffer, size_t count) = 0;

	/** The requests of ioctl() that this kind of object knows. Fails with ENOTTY for the others. */
	virtual int ioctl(unsigned long request, void *argument);

	/** The conditions that hold now: those of `events`, and always POLLERR and POLLHUP. */
	virtual short poll(short events) = 0;

	/**
	 * Has Windows set waiter.event as soon as one of `events` may have come true.
	 *
	 * The caller asks poll() before and once more after this call, so a change in between is not
	 * lost. One waiter at a time is watched for, with the events of all waiters. When it leaves,
	 * the others wake up and one of them takes its place.
	 *
	 * @return milliseconds after which the caller has to look again because Windows does not
	 *         report the change, INFINITE if it always does
	 */
	virtual DWORD watch(Waiter &waiter, short events);

	/** Ends what watch() began. Windows must not touch waiter.operation afterwards. */
	virtual void unwatch(Waiter &waiter);

	/** Wakes the threads that wait for this object, after a change that Windows does not report. */
	void wake();

	/** The last descriptor is gone. A function that is called later must fail with EBADF. */
	virtual void close() {}

	/** The kernel's handle: for functions of one kind of object, and for the streams of a child process. */
	virtual HANDLE handle() const = 0;

	/** What the C runtime may use, or null, see above. */
	virtual HANDLE runtime_handle() const { return handle(); }

protected:
	virtual ~Object() = default;

private:
	friend class Table;
	friend class Wait;
	template<class T> friend class Reference;

	void release();

	std::atomic<int> _references{1};
	int _descriptors{0}; ///< guarded by the lock of the table

	SRWLOCK _lock = SRWLOCK_INIT; ///< guards the members below
	Waiter *_waiters{nullptr};
	bool _closed{false};
};

/** Keeps an object alive. Empty if there is none. */
template<class T>
class Reference
{
public:
	/** Takes over a reference that the caller owns. */
	explicit Reference(T *object = nullptr) : _object(object) {}

	Reference(Reference &&other) : _object(other.take()) {}
	Reference &operator=(Reference &&) = delete;

	~Reference()
	{
		if (_object) {
			const int error = errno; // the result of the function that ends here
			static_cast<Object *>(_object)->release();
			errno = error;
		}
	}

	explicit operator bool() const { return _object != nullptr; }
	T *operator->() const { return _object; }
	T &operator*() const { return *_object; }

	/** Hands the reference to the caller. */
	T *take()
	{
		T *object = _object;
		_object = nullptr;
		return object;
	}

private:
	T *_object;
};

/** The object of a descriptor. Empty with errno EBADF if the number is not open. */
Reference<Object> find(int fd);

/**
 * The object of a descriptor that has to be of the kind T::object_kind.
 *
 * @param error errno if it is of another kind, for example ENOTSOCK, ENOTTY, ENOTDIR or ESPIPE
 */
template<class T>
Reference<T> find(int fd, int error)
{
	Reference<Object> object = find(fd);

	if (object && object->kind != T::object_kind) {
		errno = error;
		return Reference<T>();
	}

	return Reference<T>(static_cast<T *>(object.take()));
}

/**
 * Gives a new object the lowest free descriptor.
 *
 * The descriptor takes over the reference of the caller. If there is none left, the object goes
 * away. Of `flags`, O_CLOEXEC counts here, because it belongs to the descriptor.
 *
 * @return the descriptor, or -1 with errno EMFILE
 */
int install(Object *object, int flags);

/** Forgets a descriptor that the C runtime is about to close itself, as fclose() does. */
void forget(int fd);

/**
 * True if a child process gets the descriptor, that is, if FD_CLOEXEC is not set. No handle of the
 * layer is inheritable. A function that starts a process passes on what this function allows.
 */
bool is_inherited(int fd);

/**
 * Opens a serial port (COM3, /dev/ttyS2, ...) or the console (/dev/tty).
 *
 * open() calls this first. The result is -1 with errno 0 if `path` is not the name of a device. Then
 * open() goes on with the file system.
 */
int open_device(const char *path, int flags);

/** True if `path` is the name of a device that exists. access() and stat() call this first. */
bool is_device(const char *path);

/**
 * Makes an object for a file, a pipe or the null device that the layer has not opened, for example
 * a redirected standard stream. Defined in file.cpp.
 *
 * @param handle stays the caller's, the object has a duplicate
 * @param flags the access mode
 * @return null with errno if that fails
 */
Object *adopt(HANDLE handle, int flags);

} // namespace px4_posix
