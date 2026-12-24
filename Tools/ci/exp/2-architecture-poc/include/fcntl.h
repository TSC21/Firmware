#pragma once
#include <px4_posix_abi.h>
#include <stdarg.h>
#include <sys/types.h>
#define O_RDONLY    0x0000000
#define O_WRONLY    0x0000001
#define O_RDWR      0x0000002
#define O_ACCMODE   0x0000003
#define O_APPEND    0x0000008
#define O_CREAT     0x0000100
#define O_TRUNC     0x0000200
#define O_EXCL      0x0000400
#define O_NONBLOCK  0x0100000 /* above every flag of the C runtime */
#define O_CLOEXEC   0x0200000
#define O_DIRECTORY 0x0400000
#define F_GETFD 1
#define F_SETFD 2
#define F_GETFL 3
#define F_SETFL 4
#define FD_CLOEXEC 1
PX4_POSIX_API_BEGIN
PX4_POSIX_FN int open(const char *path, int flags, ...)
{
	int mode = 0;

	if (flags & O_CREAT) { va_list ap; va_start(ap, flags); mode = va_arg(ap, int); va_end(ap); }

	return px4_posix_open(path, flags, mode);
}
PX4_POSIX_FN int fcntl(int fd, int cmd, ...)
{
	long long arg = 0;

	if (cmd == F_SETFD || cmd == F_SETFL) { va_list ap; va_start(ap, cmd); arg = va_arg(ap, int); va_end(ap); }

	return px4_posix_fcntl(fd, cmd, arg);
}
PX4_POSIX_API_END
