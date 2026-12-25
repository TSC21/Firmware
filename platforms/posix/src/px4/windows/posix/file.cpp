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
 * @file file.cpp
 *
 * open(), and everything that a program does with an open file.
 *
 * All files are opened with all share modes, so that other descriptors and other programs can open,
 * rename and remove them meanwhile, as POSIX has it. The kernel's position is the position of the
 * descriptor, because the C runtime and the streams of C++ use the same one.
 */

#include "file.h"
#include "filesystem.h"

#include <px4_posix/files.h>

#include <fcntl.h>
#include <limits.h>
#include <pthread.h>
#include <sys/statvfs.h>
#include <unistd.h>

#include <algorithm>

#include <winioctl.h>

namespace px4_posix
{

namespace
{

/** From this size on a file that grows without content does not get space on the disk. */
constexpr off_t kLargeGap = 1 << 20;

OVERLAPPED at_offset(off_t offset)
{
	OVERLAPPED operation{};
	operation.Offset = static_cast<DWORD>(offset);
	operation.OffsetHigh = static_cast<DWORD>(offset >> 32);
	return operation;
}

/** Writes at an offset, at the end for the offset -1, or at the position without an operation. */
ssize_t write_file(HANDLE handle, const void *buffer, size_t count, OVERLAPPED *operation)
{
	// When the disk is almost full Windows writes all or nothing, and POSIX as much as there is room for
	for (size_t part = count; ; part /= 2) {
		DWORD written = 0;

		if (WriteFile(handle, buffer, static_cast<DWORD>(part), &written, operation)) {
			return static_cast<ssize_t>(written);
		}

		const DWORD error = GetLastError();

		if (error != ERROR_DISK_FULL || part <= 1) {
			// Another program has locked the range. There is no way to wait for that
			return error == ERROR_LOCK_VIOLATION ? fail(EBUSY) : fail_windows(error);
		}
	}
}

ssize_t read_file(HANDLE handle, void *buffer, size_t count, OVERLAPPED *operation)
{
	DWORD length = 0;

	if (ReadFile(handle, buffer, static_cast<DWORD>(count), &length, operation)) {
		return static_cast<ssize_t>(length);
	}

	const DWORD error = GetLastError();
	return error == ERROR_HANDLE_EOF ? 0 : error == ERROR_LOCK_VIOLATION ? fail(EBUSY) : fail_windows(error);
}

off_t size_of(HANDLE handle)
{
	LARGE_INTEGER size;
	return GetFileSizeEx(handle, &size) ? size.QuadPart : 0;
}

/** Lets a file have a large gap without space on the disk. NTFS fills it with zeros otherwise, which takes time. */
void allow_gap(HANDLE handle, off_t new_size)
{
	if (new_size >= kLargeGap && new_size - size_of(handle) >= kLargeGap) {
		DWORD unused;
		DeviceIoControl(handle, FSCTL_SET_SPARSE, nullptr, 0, nullptr, 0, &unused, nullptr); // not on every file system
	}
}

bool set_size(HANDLE handle, off_t size)
{
	FILE_END_OF_FILE_INFO information;
	information.EndOfFile.QuadPart = size;
	return SetFileInformationByHandle(handle, FileEndOfFileInfo, &information, sizeof(information));
}

/** Where the next data begins at or after an offset, and where the hole behind it begins. */
off_t find_data(HANDLE handle, off_t offset, bool wants_hole)
{
	const off_t size = size_of(handle);

	if (offset < 0 || offset >= size) {
		return fail(ENXIO);
	}

	FILE_ALLOCATED_RANGE_BUFFER range;
	range.FileOffset.QuadPart = offset;
	range.Length.QuadPart = size - offset;
	FILE_ALLOCATED_RANGE_BUFFER data;
	DWORD length = 0;

	if (!DeviceIoControl(handle, FSCTL_QUERY_ALLOCATED_RANGES, &range, sizeof(range), &data, sizeof(data), &length, nullptr)
	    && GetLastError() != ERROR_MORE_DATA) {
		return wants_hole ? size : offset; // a file system without holes
	}

	const bool is_found = length >= sizeof(data);
	const off_t begin = is_found ? std::max<off_t>(data.FileOffset.QuadPart, offset) : size;
	const off_t end = is_found ? std::min<off_t>(data.FileOffset.QuadPart + data.Length.QuadPart, size) : size;

	if (wants_hole) {
		return begin > offset ? offset : end;
	}

	return is_found ? begin : fail(ENXIO);
}

} // namespace

class File::PositionKeeper
{
public:
	explicit PositionKeeper(File &file) : _file(file)
	{
		AcquireSRWLockExclusive(&_file._position);
		SetFilePointerEx(_file.handle(), LARGE_INTEGER{}, &_position, FILE_CURRENT);
	}

	~PositionKeeper()
	{
		SetFilePointerEx(_file.handle(), _position, nullptr, FILE_BEGIN);
		ReleaseSRWLockExclusive(&_file._position);
	}

private:
	File &_file;
	LARGE_INTEGER _position{};
};

ssize_t File::read(void *buffer, size_t count)
{
	AcquireSRWLockExclusive(&_position);
	const ssize_t result = read_file(handle(), buffer, count, nullptr);
	ReleaseSRWLockExclusive(&_position);
	return result;
}

ssize_t File::write(const void *buffer, size_t count)
{
	const bool appends = flags & O_APPEND;
	const bool needs_guard = appends && is_wine(); // it looks for the end and writes there in two steps
	OVERLAPPED at_end = at_offset(-1); // Windows finds the end itself, so that several writers do not meet
	OVERLAPPED guard = at_offset(kAppendGuard);
	AcquireSRWLockExclusive(&_position);

	if (needs_guard) {
		LockFileEx(handle(), LOCKFILE_EXCLUSIVE_LOCK, 0, 1, 0, &guard);
	}

	const ssize_t result = write_file(handle(), buffer, count, appends ? &at_end : nullptr);

	if (needs_guard) {
		UnlockFileEx(handle(), 0, 1, 0, &guard);
	}

	ReleaseSRWLockExclusive(&_position);
	return result;
}

ssize_t File::read_at(void *buffer, size_t count, off_t offset)
{
	const PositionKeeper keeper(*this);
	OVERLAPPED operation = at_offset(offset);
	return read_file(handle(), buffer, count, &operation);
}

ssize_t File::write_at(const void *buffer, size_t count, off_t offset)
{
	const PositionKeeper keeper(*this);
	OVERLAPPED operation = at_offset(offset);
	allow_gap(handle(), offset);
	return write_file(handle(), buffer, count, &operation);
}

off_t File::seek(off_t offset, int whence)
{
	static_assert(SEEK_SET == FILE_BEGIN && SEEK_CUR == FILE_CURRENT && SEEK_END == FILE_END, "the numbers are the same");
	LARGE_INTEGER result{};
	AcquireSRWLockExclusive(&_position);

	if (whence == SEEK_DATA || whence == SEEK_HOLE) {
		result.QuadPart = find_data(handle(), offset, whence == SEEK_HOLE);
		offset = result.QuadPart;
		whence = SEEK_SET;
	}

	if (result.QuadPart != -1) {
		LARGE_INTEGER distance;
		distance.QuadPart = offset;

		if (!SetFilePointerEx(handle(), distance, &result, static_cast<DWORD>(whence))) {
			result.QuadPart = fail_windows();

		} else if ((flags & O_ACCMODE) != O_RDONLY) {
			allow_gap(handle(), result.QuadPart); // for a write at this position
		}
	}

	ReleaseSRWLockExclusive(&_position);
	return result.QuadPart;
}

void File::close() { release_locks(handle()); }

} // namespace px4_posix

using namespace px4_posix;

static int open_file(const Path &file, int flags, mode_t mode)
{
	const bool creates = flags & O_CREAT;
	const int access_mode = flags & O_ACCMODE;
	const bool is_device = file.name.compare(0, 4, L"\\\\.\\") == 0;

	if (creates && (file.is_folder || (is_device && (flags & O_EXCL)))) {
		const DWORD attributes = GetFileAttributesW(file.name.c_str());

		if (attributes == INVALID_FILE_ATTRIBUTES) {
			return is_device ? fail(EEXIST) : fail_path(file);
		}

		return fail(flags & O_EXCL ? EEXIST : attributes & FILE_ATTRIBUTE_DIRECTORY ? EISDIR : ENOTDIR);
	}

	if (flags & O_NOFOLLOW) {
		const Handle link = open_existing(file.name, 0, false);
		std::string target;

		if (link && link_target(link.get(), target)) {
			return fail(ELOOP);
		}
	}

	DWORD access = access_mode == O_RDONLY ? GENERIC_READ : access_mode == O_WRONLY ? GENERIC_WRITE : GENERIC_READ | GENERIC_WRITE;
	DWORD attributes = FILE_FLAG_BACKUP_SEMANTICS; // opens folders too
	DWORD disposition = OPEN_EXISTING;

	if (flags & O_TRUNC) {
		access |= GENERIC_WRITE;
	}

	if (creates) {
		disposition = flags & O_EXCL ? CREATE_NEW : OPEN_ALWAYS;
		attributes |= is_created_writable(mode) ? FILE_ATTRIBUTE_NORMAL : FILE_ATTRIBUTE_READONLY;
	}

	if (creates && (flags & O_EXCL)) {
		attributes |= FILE_FLAG_OPEN_REPARSE_POINT; // a link is an existing file, wherever it leads
	}

	if (flags & (O_SYNC | O_DSYNC)) {
		attributes |= FILE_FLAG_WRITE_THROUGH;
	}

	HANDLE handle;

	for (int attempt = 0; ; attempt++) {
		handle = CreateFileW(file.name.c_str(), access, kShareAll, nullptr, disposition, attributes, nullptr);

		if (handle != INVALID_HANDLE_VALUE || !is_worth_another_try(attempt)) {
			break;
		}
	}

	Handle opened(handle);

	if (!opened) {
		return fail_path(file);
	}

	FILE_BASIC_INFO information{};
	const bool is_folder = !is_device && GetFileInformationByHandleEx(handle, FileBasicInfo, &information, sizeof(information))
			       && (information.FileAttributes & FILE_ATTRIBUTE_DIRECTORY);

	if (is_folder) {
		if (creates || access_mode != O_RDONLY || (flags & O_TRUNC)) {
			return fail(EISDIR);
		}

		return install(new Folder(opened.take(), flags, file.name), flags);
	}

	if (file.is_folder || (flags & O_DIRECTORY)) {
		return fail(ENOTDIR);
	}

	// Not with CREATE_ALWAYS or TRUNCATE_EXISTING, which would also change the attributes of the file
	if ((flags & O_TRUNC) && size_of(handle) > 0 && !set_size(handle, 0)) {
		return fail_windows();
	}

	return install(new File(opened.take(), flags), flags);
}

int px4_posix_open(int folder, const char *path, int flags, mode_t mode)
{
	pthread_testcancel();
	Path file;

	if ((flags & O_ACCMODE) == O_ACCMODE || ((flags & O_CREAT) && (flags & O_DIRECTORY))) {
		return fail(EINVAL);
	}

	if (path != nullptr) {
		const int error = errno;
		const int device = open_device(path, flags);

		if (device != -1 || errno != 0) {
			return device;
		}

		errno = error;
	}

	return translate(folder, path, file, flags & O_CREAT ? Purpose::create : Purpose::lookup) ? open_file(file, flags, mode) : -1;
}

/** The file of a descriptor. Pipes, sockets and terminals have no position and no size: `error`. */
static Reference<File> find_file(int fd, int error)
{
	const Reference<Object> object = find(fd);
	return object && object->kind == Kind::directory ? find<File>(fd, error == ESPIPE ? EISDIR : error) : find<File>(fd, error);
}

off_t px4_posix_lseek(int fd, off_t offset, int whence)
{
	const Reference<Object> object = find(fd);

	if (!object) {
		return -1;
	}

	if (whence < SEEK_SET || whence > SEEK_HOLE) {
		return fail(EINVAL);
	}

	if (object->kind == Kind::directory) {
		Folder &folder = static_cast<Folder &>(*object);

		if (offset == 0 && whence == SEEK_SET) {
			folder.rewind();

		} else if (whence == SEEK_SET) {
			folder.set_position(static_cast<long>(offset));

		} else if (offset != 0 || whence != SEEK_CUR) {
			return fail(EINVAL);
		}

		return folder.position();
	}

	return object->kind == Kind::file ? static_cast<File &>(*object).seek(offset, whence) : fail(ESPIPE);
}

ssize_t px4_posix_pread(int fd, void *buffer, size_t count, off_t offset)
{
	pthread_testcancel();
	const Reference<File> file = find_file(fd, ESPIPE);

	if (!file) {
		return -1;
	}

	if ((file->flags & O_ACCMODE) == O_WRONLY) {
		return fail(EBADF);
	}

	return offset < 0 ? fail(EINVAL) : file->read_at(buffer, std::min<size_t>(count, INT_MAX), offset);
}

ssize_t px4_posix_pwrite(int fd, const void *buffer, size_t count, off_t offset)
{
	pthread_testcancel();
	const Reference<File> file = find_file(fd, ESPIPE);

	if (!file) {
		return -1;
	}

	if ((file->flags & O_ACCMODE) == O_RDONLY) {
		return fail(EBADF);
	}

	return offset < 0 ? fail(EINVAL) : file->write_at(buffer, std::min<size_t>(count, INT_MAX), offset);
}

int px4_posix_ftruncate(int fd, off_t length)
{
	const Reference<File> file = find_file(fd, EINVAL);

	if (!file) {
		return -1;
	}

	if (length < 0 || (file->flags & O_ACCMODE) == O_RDONLY) {
		return fail(EINVAL);
	}

	allow_gap(file->handle(), length);
	return set_size(file->handle(), length) ? 0 : fail_windows();
}

int px4_posix_truncate(const char *path, off_t length)
{
	const int fd = px4_posix_open(AT_FDCWD, path, O_WRONLY | O_CLOEXEC, 0);

	if (fd == -1) {
		return -1;
	}

	const int result = px4_posix_ftruncate(fd, length);
	const int error = errno;
	px4_posix_close(fd);
	errno = error;
	return result;
}

int px4_posix_fsync(int fd)
{
	pthread_testcancel();
	const Reference<Object> object = find(fd);

	if (!object) {
		return -1;
	}

	if (object->kind != Kind::file && object->kind != Kind::directory) {
		return fail(EINVAL);
	}

	if (FlushFileBuffers(object->handle())) {
		return 0;
	}

	// Windows flushes only through a handle that can write. What this one cannot reach, another
	// descriptor or program has written, and it is up to them if this user has no right to do it
	const Handle writer = reopen(object->handle(), GENERIC_WRITE);
	return !writer || FlushFileBuffers(writer.get()) || GetLastError() == ERROR_INVALID_FUNCTION ? 0 : fail_windows();
}

void px4_posix_sync(void)
{
	// Only an administrator can flush a whole volume, so these are the files of this process
	const int error = errno;
	const int count = static_cast<int>(px4_posix_sysconf(_SC_OPEN_MAX));

	for (int fd = 0; fd < count; fd++) {
		const Reference<Object> object = find(fd);

		if (object && object->kind == Kind::file) {
			FlushFileBuffers(object->handle());
		}
	}

	errno = error;
}

int px4_posix_fadvise(int fd, off_t offset, off_t length, int advice)
{
	(void)offset;
	const int error = errno; // the result says it all
	const bool is_file = static_cast<bool>(find_file(fd, ESPIPE));
	const int reason = errno;
	errno = error;

	// Windows takes such advice only when it opens a file, and finds out how it is read by itself
	return !is_file ? reason : length < 0 || advice < POSIX_FADV_NORMAL || advice > POSIX_FADV_NOREUSE ? EINVAL : 0;
}

/** Gives a file with holes space for a range: writes back a byte of every block in it. */
static bool fill_holes(File &file, off_t offset, off_t end)
{
	constexpr off_t kBlock = 4096;

	for (off_t next = offset; next < end; next = (next / kBlock + 1) * kBlock) {
		char byte = 0;

		if (file.read_at(&byte, 1, next) == -1 || file.write_at(&byte, 1, next) == -1) {
			return false;
		}
	}

	return true;
}

int px4_posix_fallocate(int fd, off_t offset, off_t length)
{
	const int error = errno;
	const Reference<File> file = find_file(fd, ESPIPE);

	if (!file || (file->flags & O_ACCMODE) == O_RDONLY) {
		const int reason = file ? EBADF : errno;
		errno = error;
		return reason;
	}

	if (offset < 0 || length <= 0) {
		return EINVAL;
	}

	if (offset > INT64_MAX - length) {
		return EFBIG;
	}

	FILE_BASIC_INFO information{};
	GetFileInformationByHandleEx(file->handle(), FileBasicInfo, &information, sizeof(information));
	const bool can_have_holes = (information.FileAttributes & FILE_ATTRIBUTE_SPARSE_FILE) || is_wine(); // a file of the host
	const off_t end = offset + length;
	const off_t size = size_of(file->handle());
	struct statvfs volume;

	if (can_have_holes && px4_posix_fstatvfs(fd, &volume) == 0 && static_cast<uint64_t>(length) / volume.f_frsize > volume.f_bavail) {
		errno = error;
		return ENOSPC;
	}

	if (end > size) {
		FILE_ALLOCATION_INFO allocation;
		allocation.AllocationSize.QuadPart = end;

		// Wine does not know this request
		if (!(is_wine() || SetFileInformationByHandle(file->handle(), FileAllocationInfo, &allocation, sizeof(allocation)))
		    || !set_size(file->handle(), end)) {
			return GetLastError() == ERROR_INVALID_PARAMETER ? EFBIG : errno_from_windows(GetLastError());
		}
	}

	if (can_have_holes && !fill_holes(*file, offset, end)) {
		const int reason = errno;
		set_size(file->handle(), size);
		errno = error;
		return reason;
	}

	return 0;
}
