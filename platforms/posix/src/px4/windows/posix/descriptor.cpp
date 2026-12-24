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
 * @file descriptor.cpp
 *
 * The table of descriptors, and the functions that work on every kind of descriptor.
 */

#include "descriptor.h"

#include <fcntl.h>
#include <limits.h>
#include <pthread.h>
#include <sys/ioctl.h>
#include <sys/uio.h>

#include <io.h>
#include <winternl.h>

#include <algorithm>
#include <bitset>
#include <memory>
#include <new>

namespace px4_posix
{

/**
 * What the numbers refer to.
 *
 * Which number is free is up to the C runtime, so an entry follows its slot there. The runtime locks
 * a slot while a thread is inside printf() or fgets() with it, and whoever closes or replaces the
 * slot waits for that thread. So no function that changes a slot is called with the lock of the
 * table held: that would stop every other thread as well. claim() keeps two threads from changing
 * the same slot, and publish() ends that.
 */
class Table
{
public:
	static constexpr int SIZE = 8192; // the runtime has no more numbers

	static Reference<Object> find(int fd);
	static int install(Object *object, bool close_on_exec, int lowest);
	static int duplicate(int fd, bool close_on_exec, int lowest);
	static int duplicate_to(int fd, int wanted, bool close_on_exec);
	static int close(int fd);
	static void forget(int fd);

	static bool close_on_exec(int fd);
	static void set_close_on_exec(int fd, bool value);

private:
	struct Entry {
		Object *object; ///< null if the number is free, or if the layer has not met it yet
		intptr_t slot;  ///< what the slot holds. It changes if the runtime closes the descriptor itself
		bool claimed;
		bool close_on_exec;
	};

	static Reference<Object> adopt(int fd);
	static Object *share(int fd);
	static void claim(int fd);
	static void publish(int fd, Object *object, bool close_on_exec);
	static void release_claim(int fd);

	// Constant from the start, so that constructors of global objects can use descriptors
	static Entry _entries[SIZE];
	static SRWLOCK _lock;
	static CONDITION_VARIABLE _claim_ended;
};

Table::Entry Table::_entries[Table::SIZE];
SRWLOCK Table::_lock = SRWLOCK_INIT;
CONDITION_VARIABLE Table::_claim_ended = CONDITION_VARIABLE_INIT;

namespace
{

/** O_RDONLY, O_WRONLY or O_RDWR for a handle that somebody else has opened. */
int access_mode(HANDLE handle)
{
	using Query = NTSTATUS(NTAPI *)(HANDLE, OBJECT_INFORMATION_CLASS, PVOID, ULONG, PULONG);
	void *const function = reinterpret_cast<void *>(GetProcAddress(GetModuleHandleW(L"ntdll.dll"), "NtQueryObject"));
	PUBLIC_OBJECT_BASIC_INFORMATION information{};
	reinterpret_cast<Query>(function)(handle, ObjectBasicInformation, &information, sizeof(information), nullptr);

	const bool reads = information.GrantedAccess & FILE_READ_DATA;
	const bool writes = information.GrantedAccess & (FILE_WRITE_DATA | FILE_APPEND_DATA);
	return reads == writes ? O_RDWR : reads ? O_RDONLY : O_WRONLY;
}

/** A handle that the runtime can own and close: a duplicate, or one that allows nothing. */
HANDLE handle_for_slot(HANDLE handle)
{
	if (!handle) {
		handle = CreateFileW(L"NUL", 0, FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr, OPEN_EXISTING, 0, nullptr);
		return handle == INVALID_HANDLE_VALUE ? nullptr : handle;
	}

	const HANDLE process = GetCurrentProcess();
	HANDLE duplicate = nullptr;
	return DuplicateHandle(process, handle, process, &duplicate, 0, FALSE, DUPLICATE_SAME_ACCESS) ? duplicate : nullptr;
}

/** Puts a handle for an object into the lowest free slot that is not below `lowest`. */
int occupy_slot(const Object &object, int lowest)
{
	const int mode = _O_BINARY | _O_NOINHERIT | ((object.flags & O_APPEND) ? _O_APPEND : 0);
	std::bitset<Table::SIZE> too_low; // stay occupied until the search has ended
	int fd;

	for (;;) {
		const HANDLE handle = handle_for_slot(object.runtime_handle());

		if (!handle) {
			fd = fail_windows();
			break;
		}

		fd = _open_osfhandle(reinterpret_cast<intptr_t>(handle), mode);

		if (fd < 0) {
			CloseHandle(handle);
			errno = EMFILE;
			break;
		}

		if (fd >= lowest) {
			break;
		}

		too_low.set(fd);
	}

	const int error = errno;

	for (int number = 0; number < lowest; ++number) {
		if (too_low.test(number)) {
			_close(number);
		}
	}

	errno = error;
	return fd;
}

} // namespace

Reference<Object> Table::find(int fd)
{
	if (fd < 0 || fd >= SIZE) {
		errno = EBADF;
		return Reference<Object>();
	}

	Reference<Object> object;
	AcquireSRWLockShared(&_lock);
	const Entry &entry = _entries[fd];

	// While dup2() replaces a slot, the number refers to its previous object
	if (entry.object && (entry.claimed || entry.slot == _get_osfhandle(fd))) {
		object = entry.object->reference();
	}

	ReleaseSRWLockShared(&_lock);
	return object ? std::move(object) : adopt(fd);
}

/** Makes an object for a descriptor that the runtime has opened itself. */
Reference<Object> Table::adopt(int fd)
{
	const intptr_t slot = _get_osfhandle(fd);

	if (slot == -1 || slot == -2) { // -2 is a standard stream that the program was started without
		errno = EBADF;
		return Reference<Object>();
	}

	// These ask the kernel about the handle, which may take time, so they come before the lock
	const HANDLE handle = reinterpret_cast<HANDLE>(slot);
	const int flags = access_mode(handle);
	Object *object = adopt_console(handle, flags);

	if (!object && !(object = px4_posix::adopt(handle, flags))) {
		return Reference<Object>();
	}

	claim(fd);
	AcquireSRWLockShared(&_lock);
	const Entry &entry = _entries[fd];
	const bool changed = _get_osfhandle(fd) != slot || (entry.object && entry.slot == slot);
	ReleaseSRWLockShared(&_lock);

	if (changed) {
		// Another thread has closed the descriptor, or has met it first
		release_claim(fd);
		object->leave_descriptor();
		return find(fd);
	}

	Reference<Object> result = object->reference();
	publish(fd, object, false);
	return result;
}

/**
 * The object of a descriptor with one more descriptor, which the caller has to install or to give back.
 *
 * The caller has claimed the number, so no close() in another thread can take the last descriptor away.
 */
Object *Table::share(int fd)
{
	AcquireSRWLockShared(&_lock);
	Object *const object = _entries[fd].object;

	if (object) {
		object->_references.fetch_add(1);
		object->_descriptors.fetch_add(1);
	}

	ReleaseSRWLockShared(&_lock);

	if (!object) {
		errno = EBADF;
	}

	return object;
}

/** Waits until no other thread changes the slot of a number. After that the caller may. */
void Table::claim(int fd)
{
	AcquireSRWLockExclusive(&_lock);

	while (_entries[fd].claimed) {
		SleepConditionVariableSRW(&_claim_ended, &_lock, INFINITE, 0);
	}

	_entries[fd].claimed = true;
	ReleaseSRWLockExclusive(&_lock);
}

/** Ends a claim and says what the number refers to: an object, whose descriptor this is, or nothing. */
void Table::publish(int fd, Object *object, bool close_on_exec)
{
	AcquireSRWLockExclusive(&_lock);
	Object *const previous = _entries[fd].object;
	_entries[fd] = Entry{object, object ? _get_osfhandle(fd) : 0, false, close_on_exec};
	ReleaseSRWLockExclusive(&_lock);
	WakeAllConditionVariable(&_claim_ended);

	if (previous) {
		previous->leave_descriptor();
	}
}

/** Ends a claim without a change. */
void Table::release_claim(int fd)
{
	AcquireSRWLockExclusive(&_lock);
	_entries[fd].claimed = false;
	ReleaseSRWLockExclusive(&_lock);
	WakeAllConditionVariable(&_claim_ended);
}

int Table::install(Object *object, bool close_on_exec, int lowest)
{
	const int fd = occupy_slot(*object, lowest);

	if (fd < 0) {
		const int error = errno;
		object->leave_descriptor();
		return fail(error);
	}

	claim(fd);
	publish(fd, object, close_on_exec);
	return fd;
}

int Table::duplicate(int fd, bool close_on_exec, int lowest)
{
	if (!find(fd)) {
		return -1;
	}

	claim(fd);
	Object *const object = share(fd);
	release_claim(fd);
	return object ? install(object, close_on_exec, lowest) : -1;
}

int Table::duplicate_to(int fd, int wanted, bool close_on_exec)
{
	if (!find(fd)) {
		return -1;
	}

	if (wanted < 0 || wanted >= SIZE) {
		return fail(EBADF);
	}

	if (fd == wanted) {
		return wanted;
	}

	// In the same order in every thread, so that two of them cannot wait for each other
	claim(std::min(fd, wanted));
	claim(std::max(fd, wanted));
	Object *const object = share(fd);
	const int result = object ? _dup2(fd, wanted) : -1;
	const int error = errno;
	release_claim(fd);

	if (result != 0) {
		release_claim(wanted);

		if (object) {
			object->leave_descriptor();
		}

		return fail(error);
	}

	// _dup2() makes the new handle inheritable
	SetHandleInformation(reinterpret_cast<HANDLE>(_get_osfhandle(wanted)), HANDLE_FLAG_INHERIT, 0);
	publish(wanted, object, close_on_exec);
	return wanted;
}

int Table::close(int fd)
{
	if (fd < 0 || fd >= SIZE) {
		return fail(EBADF);
	}

	claim(fd);
	AcquireSRWLockExclusive(&_lock);
	Object *const object = _entries[fd].object;
	_entries[fd].object = nullptr; // from here on the number is closed for other threads
	ReleaseSRWLockExclusive(&_lock);

	const int result = _close(fd); // fails if the number is not open
	publish(fd, nullptr, false);

	if (object) {
		object->leave_descriptor();
	}

	return result;
}

void Table::forget(int fd)
{
	if (fd >= 0 && fd < SIZE) {
		claim(fd);
		publish(fd, nullptr, false);
	}
}

bool Table::close_on_exec(int fd)
{
	AcquireSRWLockShared(&_lock);
	const bool value = _entries[fd].close_on_exec;
	ReleaseSRWLockShared(&_lock);
	return value;
}

void Table::set_close_on_exec(int fd, bool value)
{
	AcquireSRWLockExclusive(&_lock);
	_entries[fd].close_on_exec = value;
	ReleaseSRWLockExclusive(&_lock);
}

Object::Object(Kind object_kind, int open_flags) :
	kind(object_kind),
	flags(open_flags & (O_ACCMODE | O_APPEND | O_NONBLOCK | O_SYNC))
{
}

int Object::ioctl(unsigned long, void *)
{
	return fail(ENOTTY);
}

int64_t Object::patience(short) const
{
	return -1;
}

void Object::release()
{
	if (_references.fetch_sub(1) == 1) {
		delete this;
	}
}

/** One descriptor less, together with the reference that it had. The last one closes the object. */
void Object::leave_descriptor()
{
	if (_descriptors.fetch_sub(1) == 1) {
		close();
		_closed = true;
		wake();
	}

	release();
}

Reference<Object> find(int fd)
{
	return Table::find(fd);
}

int install(Object *object, int flags)
{
	return Table::install(object, flags & O_CLOEXEC, 0);
}

void forget(int fd)
{
	Table::forget(fd);
}

bool is_inherited(int fd)
{
	return find(fd) && !Table::close_on_exec(fd);
}

namespace
{

bool is_blocking(const Object &object)
{
	return !(object.flags & O_NONBLOCK);
}

/** One transfer never has more bytes than this, because the functions of Windows count with 32 bits. */
size_t limited(size_t count)
{
	return std::min<size_t>(count, INT_MAX);
}

ssize_t read_from(int fd, void *buffer, size_t count)
{
	const Reference<Object> object = find(fd);

	if (!object) {
		return -1;
	}

	if ((object->flags & O_ACCMODE) == O_WRONLY) {
		return fail(EBADF);
	}

	if (count == 0 && object->kind != Kind::socket) {
		return 0;
	}

	return retry(*object, READABLE, is_blocking(*object), [&] { return object->read(buffer, limited(count)); });
}

ssize_t write_to(int fd, const void *buffer, size_t count)
{
	const Reference<Object> object = find(fd);

	if (!object) {
		return -1;
	}

	if ((object->flags & O_ACCMODE) == O_RDONLY) {
		return fail(EBADF);
	}

	if (count == 0 && object->kind != Kind::socket) {
		return 0;
	}

	const char *const data = static_cast<const char *>(buffer);
	const bool blocking = is_blocking(*object);
	size_t written = 0;

	// A blocking write() returns when everything is written, others after the first transfer
	for (;;) {
		const ssize_t result = retry(*object, WRITABLE, blocking, [&] {
			return object->write(data + written, limited(count - written));
		});

		if (result < 0) {
			return written ? static_cast<ssize_t>(written) : result;
		}

		written += result;

		if (written >= count || !blocking) {
			return static_cast<ssize_t>(written);
		}
	}
}

/** The bytes of several buffers in one, because an object transfers one buffer at a time. */
class Parts
{
public:
	Parts(const struct iovec *parts, int count) : _parts(parts), _count(count) {}

	/** False with errno if there are too many parts or bytes. */
	bool allocate()
	{
		if (_count < 1 || _count > IOV_MAX) {
			errno = EINVAL;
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
		}

		return static_cast<bool>(_data);
	}

	char *data() const { return _data.get(); }
	size_t size() const { return _size; }

	void gather()
	{
		char *position = data();

		for (int i = 0; i < _count; ++i) {
			position = std::copy_n(static_cast<const char *>(_parts[i].iov_base), _parts[i].iov_len, position);
		}
	}

	void scatter(ssize_t length)
	{
		const char *position = data();

		for (int i = 0; i < _count && length > 0; ++i) {
			const size_t part = std::min<size_t>(_parts[i].iov_len, length);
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

ssize_t finish(ssize_t result)
{
	return result == INTERRUPTED ? interrupted() : result;
}

} // namespace

} // namespace px4_posix

using namespace px4_posix;

int px4_posix_close(int fd)
{
	pthread_testcancel();
	return Table::close(fd);
}

int px4_posix_dup(int fd)
{
	return Table::duplicate(fd, false, 0);
}

int px4_posix_dup2(int fd, int wanted)
{
	return Table::duplicate_to(fd, wanted, false);
}

int px4_posix_dup3(int fd, int wanted, int flags)
{
	if (fd == wanted || (flags & ~O_CLOEXEC)) {
		return fail(EINVAL);
	}

	return Table::duplicate_to(fd, wanted, flags & O_CLOEXEC);
}

int px4_posix_fcntl(int fd, int command, int argument)
{
	const Reference<Object> object = find(fd);

	if (!object) {
		return -1;
	}

	switch (command) {
	case F_DUPFD:
	case F_DUPFD_CLOEXEC:
		if (argument < 0 || argument >= Table::SIZE) {
			return fail(EINVAL);
		}

		return Table::duplicate(fd, command == F_DUPFD_CLOEXEC, argument);

	case F_GETFD:
		return Table::close_on_exec(fd) ? FD_CLOEXEC : 0;

	case F_SETFD:
		Table::set_close_on_exec(fd, argument & FD_CLOEXEC);
		return 0;

	case F_GETFL:
		return object->flags;

	case F_SETFL: {
			constexpr int CHANGEABLE = O_APPEND | O_NONBLOCK;
			int flags = object->flags;

			while (!object->flags.compare_exchange_weak(flags, (flags & ~CHANGEABLE) | (argument & CHANGEABLE))) {}

			return 0;
		}

	default:
		return fail(EINVAL);
	}
}

int px4_posix_ioctl(int fd, unsigned long request, void *argument)
{
	const Reference<Object> object = find(fd);

	if (!object) {
		return -1;
	}

	if (request == FIONBIO) {
		if (*static_cast<const int *>(argument)) {
			object->flags |= O_NONBLOCK;

		} else {
			object->flags &= ~O_NONBLOCK;
		}

		return 0;
	}

	if (request == FIONREAD && object->kind == Kind::pipe) {
		DWORD available = 0;

		// Without a writer there is nothing to read, which is no error
		if (!PeekNamedPipe(object->handle(), nullptr, 0, nullptr, &available, nullptr) && GetLastError() != ERROR_BROKEN_PIPE) {
			return fail_windows();
		}

		*static_cast<int *>(argument) = static_cast<int>(available);
		return 0;
	}

	return object->ioctl(request, argument);
}

int px4_posix_isatty(int fd)
{
	const Reference<Object> object = find(fd);

	if (!object) {
		return 0;
	}

	if (object->kind != Kind::console && object->kind != Kind::serial) {
		errno = ENOTTY;
		return 0;
	}

	return 1;
}

ssize_t px4_posix_read(int fd, void *buffer, size_t count)
{
	pthread_testcancel();
	return finish(read_from(fd, buffer, count));
}

ssize_t px4_posix_write(int fd, const void *buffer, size_t count)
{
	pthread_testcancel();
	return finish(write_to(fd, buffer, count));
}

ssize_t px4_posix_readv(int fd, const struct iovec *parts, int count)
{
	pthread_testcancel();
	ssize_t result;
	{
		Parts buffer(parts, count);
		result = buffer.allocate() ? read_from(fd, buffer.data(), buffer.size()) : -1;
		buffer.scatter(result);
	}
	return finish(result);
}

ssize_t px4_posix_writev(int fd, const struct iovec *parts, int count)
{
	pthread_testcancel();
	ssize_t result = -1;
	{
		Parts buffer(parts, count);

		if (buffer.allocate()) {
			buffer.gather();
			result = write_to(fd, buffer.data(), buffer.size());
		}
	}
	return finish(result);
}
