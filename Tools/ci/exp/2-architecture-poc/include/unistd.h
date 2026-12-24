#pragma once
#include <px4_posix_abi.h>
#include <sys/types.h>
PX4_POSIX_API_BEGIN
PX4_POSIX_FN int close(int fd) { return px4_posix_close(fd); }
PX4_POSIX_FN ssize_t read(int fd, void *buf, size_t count) { return px4_posix_read(fd, buf, count); }
PX4_POSIX_FN ssize_t write(int fd, const void *buf, size_t count) { return px4_posix_write(fd, buf, count); }
PX4_POSIX_FN int dup(int fd) { return px4_posix_dup(fd, -1); }
PX4_POSIX_FN int dup2(int fd, int wanted) { return px4_posix_dup(fd, wanted); }
PX4_POSIX_FN int pipe(int fds[2]) { return px4_posix_pipe(fds, 0); }
PX4_POSIX_FN int pipe2(int fds[2], int flags) { return px4_posix_pipe(fds, flags); }
PX4_POSIX_FN int unlink(const char *path) { return px4_posix_unlink(path); }
PX4_POSIX_API_END
