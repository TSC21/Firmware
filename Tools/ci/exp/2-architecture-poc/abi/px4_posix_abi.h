/* The only bridge between the POSIX headers and the implementation: neutral types, C symbols
 * with a prefix, so nothing can collide with the C runtime, Winsock, libstdc++ or winpthreads. */
#pragma once
#include <stddef.h>
#ifdef __cplusplus
extern "C" {
#endif
int px4_posix_open(const char *path, int flags, int mode);
int px4_posix_close(int fd);
long long px4_posix_read(int fd, void *buf, size_t count);
long long px4_posix_write(int fd, const void *buf, size_t count);
int px4_posix_dup(int fd, int wanted);
int px4_posix_pipe(int fds[2], int flags);
int px4_posix_fcntl(int fd, int cmd, long long arg);
int px4_posix_unlink(const char *path);
int px4_posix_poll(void *fds, unsigned long count, int timeout);
int px4_posix_socket(int domain, int type, int protocol);
int px4_posix_bind(int fd, const void *addr, unsigned len);
int px4_posix_connect(int fd, const void *addr, unsigned len);
int px4_posix_getsockname(int fd, void *addr, unsigned *len);
int px4_posix_setsockopt(int fd, int level, int name, const void *value, unsigned len);
long long px4_posix_sendto(int fd, const void *buf, size_t len, int flags, const void *to, unsigned tolen);
long long px4_posix_recvfrom(int fd, void *buf, size_t len, int flags, void *from, unsigned *fromlen);
#ifdef __cplusplus
}
/* inline with C++ linkage: one mangled definition per program, usable as &read, invisible to C code
 * that defines or imports the same name; extern "C++" also holds inside a caller's extern "C" block */
#define PX4_POSIX_API_BEGIN extern "C++" {
#define PX4_POSIX_API_END }
#define PX4_POSIX_FN inline
#else
#define PX4_POSIX_API_BEGIN
#define PX4_POSIX_API_END
#define PX4_POSIX_FN static inline
#endif
