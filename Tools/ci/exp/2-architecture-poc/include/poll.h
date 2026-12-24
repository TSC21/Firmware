#pragma once
#include <px4_posix_abi.h>
typedef unsigned long nfds_t;
struct pollfd { int fd; short events; short revents; };
#define POLLIN   0x0001
#define POLLPRI  0x0002
#define POLLOUT  0x0004
#define POLLERR  0x0008
#define POLLHUP  0x0010
#define POLLNVAL 0x0020
PX4_POSIX_API_BEGIN
PX4_POSIX_FN int poll(struct pollfd *fds, nfds_t nfds, int timeout) { return px4_posix_poll(fds, nfds, timeout); }
PX4_POSIX_API_END
