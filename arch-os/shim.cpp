/* LD_PRELOAD for an unchanged px4: puts something else in the place of its TCP connection to the simulator, and notes when
 * px4 got the last input and sent its answer. SHIM: tcp, unix, pipe, shm, spin, inproc. SHIM_FILE: the memory of Shared. */
#include <numeric>
#include "loop.hpp"
#include <arpa/inet.h>
#include <dlfcn.h>
#include <mutex>
#include <netinet/in.h>
#include <sys/mman.h>
#include <thread>

template<typename F> static F real(F, const char *name) { return reinterpret_cast<F>(dlsym(RTLD_NEXT, name)); }
#define REAL(f) static const auto real_##f = real(&f, #f)

static Shared *shared; static int link_fd = -1, write_fd = -1; static std::string kind; static double spin_us; static bool in_memory, across;
static std::mutex sending;

static void start()
{
	kind = getenv("SHIM") ? getenv("SHIM") : "tcp"; in_memory = kind == "shm" || kind == "spin" || kind == "inproc"; across = kind != "inproc"; spin_us = kind == "spin" ? 50. : 0.;
	const int f = open(getenv("SHIM_FILE"), O_RDWR); shared = static_cast<Shared *>(mmap(nullptr, sizeof(Shared), PROT_READ | PROT_WRITE, MAP_SHARED, f, 0)); close(f);
}

extern "C" int connect(int fd, const sockaddr *a, socklen_t n)
{
	REAL(connect); const int port = 4560 + atoi(getenv("INSTANCE") ? getenv("INSTANCE") : "0");
	if (a->sa_family != AF_INET || ntohs(reinterpret_cast<const sockaddr_in *>(a)->sin_port) != port) { return real_connect(fd, a, n); }
	start(); const char *path = getenv("SHIM_PATH");
	if (kind == "tcp") { const int r = real_connect(fd, a, n); if (r == 0) { link_fd = fd; } return r; }
	if (kind == "unix") { const int u = socket(AF_UNIX, SOCK_STREAM, 0); sockaddr_un s{}; s.sun_family = AF_UNIX; strncpy(s.sun_path, path, sizeof(s.sun_path) - 1); if (real_connect(u, reinterpret_cast<sockaddr *>(&s), sizeof(s))) { close(u); return -1; } dup2(u, fd); close(u); }
	if (kind == "pipe") { const int r = open((std::string(path) + ".in").c_str(), O_RDONLY); write_fd = open((std::string(path) + ".out").c_str(), O_WRONLY); dup2(r, fd); close(r); }
	link_fd = fd;
	if (kind == "inproc") {
		std::thread([] {
			pthread_setname_np(pthread_self(), "program");
			const Link link{[](const void *p, size_t n) { shared->to_px4.write(p, n, false); return true; }, [](void *p, size_t n, int t) -> int { return shared->to_program.wait(0., t, false) ? shared->to_program.read(p, n) : 0; }};
			const int r = fly(getenv("LABEL"), link, shared, 0, atoi(getenv("INSTANCE")), atol(getenv("COUNT"))); _exit(r);
		}).detach();
	}
	return 0;
}

extern "C" int poll(pollfd *fds, nfds_t n, int timeout)
{
	REAL(poll);
	if (n == 1 && fds[0].fd == link_fd && link_fd >= 0) {
		shared->idle = now_us();
		if (in_memory) { const bool ready = shared->to_px4.wait(spin_us, timeout, across); fds[0].revents = ready ? POLLIN : 0; return ready; }
	}
	return real_poll(fds, n, timeout);
}

extern "C" ssize_t recvfrom(int fd, void *p, size_t n, int flags, sockaddr *a, socklen_t *l)
{
	REAL(recvfrom);
	if (fd != link_fd || fd < 0) { return real_recvfrom(fd, p, n, flags, a, l); }
	const ssize_t r = in_memory ? shared->to_px4.read(p, n) : kind != "tcp" ? read(fd, p, n) : real_recvfrom(fd, p, n, flags, a, l); // px4 has no room for the address of a UNIX socket
	shared->received = now_us(); return r;
}

extern "C" ssize_t send(int fd, const void *p, size_t n, int flags)
{
	REAL(send);
	if (fd != link_fd || fd < 0) { return real_send(fd, p, n, flags); }
	const std::lock_guard<std::mutex> lock(sending);
	shared->sending = now_us();
	if (in_memory) { shared->to_program.write(p, n, across); return n; }
	return kind == "pipe" ? write(write_fd, p, n) : real_send(fd, p, n, flags);
}
