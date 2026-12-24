#pragma once
#include <px4_posix_abi.h>
#include <sys/time.h>
#include <sys/types.h>
typedef unsigned int socklen_t;
typedef unsigned short sa_family_t;
struct sockaddr { sa_family_t sa_family; char sa_data[14]; };
#define AF_INET 2
#define SOCK_STREAM 1
#define SOCK_DGRAM 2
#define SOCK_NONBLOCK 0x0100000
#define SOCK_CLOEXEC  0x0200000
#define SOL_SOCKET 0xffff
#define SO_REUSEADDR 0x0004
#define SO_SNDTIMEO 0x1005
#define SO_RCVTIMEO 0x1006
#define MSG_PEEK 0x2
#define MSG_DONTWAIT 0x100000
PX4_POSIX_API_BEGIN
PX4_POSIX_FN int socket(int domain, int type, int protocol) { return px4_posix_socket(domain, type, protocol); }
PX4_POSIX_FN int bind(int fd, const struct sockaddr *a, socklen_t l) { return px4_posix_bind(fd, a, l); }
PX4_POSIX_FN int connect(int fd, const struct sockaddr *a, socklen_t l) { return px4_posix_connect(fd, a, l); }
PX4_POSIX_FN int getsockname(int fd, struct sockaddr *a, socklen_t *l) { return px4_posix_getsockname(fd, a, l); }
PX4_POSIX_FN int setsockopt(int fd, int level, int name, const void *v, socklen_t l) { return px4_posix_setsockopt(fd, level, name, v, l); }
PX4_POSIX_FN ssize_t sendto(int fd, const void *b, size_t n, int f, const struct sockaddr *a, socklen_t l) { return px4_posix_sendto(fd, b, n, f, a, l); }
PX4_POSIX_FN ssize_t recvfrom(int fd, void *b, size_t n, int f, struct sockaddr *a, socklen_t *l) { return px4_posix_recvfrom(fd, b, n, f, a, l); }
PX4_POSIX_FN ssize_t recv(int fd, void *b, size_t n, int f) { return px4_posix_recvfrom(fd, b, n, f, 0, 0); }
PX4_POSIX_API_END
