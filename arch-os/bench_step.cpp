/* One step of an unchanged px4, over different connections. bench_step PX4 ETC WORK_FOLDER KIND COUNT [INSTANCE]
 * KIND: tcp, unix, pipe, shm, spin, inproc (see shim.cpp), plain (TCP without the shim) */
#include <numeric>
#include "loop.hpp"
#include <arpa/inet.h>
#include <netinet/in.h>
#include <netinet/tcp.h>
#include <signal.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <sys/wait.h>

static Link stream(int in, int out)
{
	return {[out](const void *p, size_t n) { return write(out, p, n) == static_cast<ssize_t>(n); },
	[in](void *p, size_t n, int timeout) -> int { pollfd f{in, POLLIN, 0}; if (timeout < 1000 && poll(&f, 1, timeout) == 0) { return 0; } const ssize_t r = read(in, p, n); return r > 0 ? static_cast<int>(r) : -1; }};
}

int main(int argc, char **argv)
{
	if (argc < 6) { return 64; }
	const std::string px4 = argv[1], etc = argv[2], work = argv[3], kind = argv[4], count = argv[5], instance = argc > 6 ? argv[6] : "0", path = work + "/link", file = work + "/shared";
	signal(SIGPIPE, SIG_IGN); (void)!system(("rm -rf '" + work + "'; mkdir -p '" + work + "'").c_str());
	const int f = open(file.c_str(), O_RDWR | O_CREAT | O_TRUNC, 0600); (void)!ftruncate(f, sizeof(Shared));
	Shared *shared = static_cast<Shared *>(mmap(nullptr, sizeof(Shared), PROT_READ | PROT_WRITE, MAP_SHARED, f, 0));
	int listener = -1, yes = 1;
	if (kind == "tcp" || kind == "plain") { listener = socket(AF_INET, SOCK_STREAM | SOCK_CLOEXEC, 0); setsockopt(listener, SOL_SOCKET, SO_REUSEADDR, &yes, sizeof(yes)); sockaddr_in a{}; a.sin_family = AF_INET; a.sin_addr.s_addr = htonl(INADDR_LOOPBACK); a.sin_port = htons(static_cast<uint16_t>(4560 + atoi(instance.c_str()))); if (bind(listener, reinterpret_cast<sockaddr *>(&a), sizeof(a)) || listen(listener, 1)) { perror("bind"); return 1; } }
	if (kind == "unix") { listener = socket(AF_UNIX, SOCK_STREAM | SOCK_CLOEXEC, 0); sockaddr_un a{}; a.sun_family = AF_UNIX; strncpy(a.sun_path, path.c_str(), sizeof(a.sun_path) - 1); if (bind(listener, reinterpret_cast<sockaddr *>(&a), sizeof(a)) || listen(listener, 1)) { perror("bind"); return 1; } }
	if (kind == "pipe") { mkfifo((path + ".in").c_str(), 0600); mkfifo((path + ".out").c_str(), 0600); }

	const pid_t pid = fork();
	if (pid == 0) {
		setenv("PX4_SIM_MODEL", "none_iris", 1); setenv("SHIM", kind.c_str(), 1); setenv("LABEL", kind.c_str(), 1); setenv("SHIM_FILE", file.c_str(), 1); setenv("SHIM_PATH", path.c_str(), 1); setenv("INSTANCE", instance.c_str(), 1); setenv("COUNT", count.c_str(), 1);
		if (!getenv("NETWORK")) { setenv("PX4_ROS2_MIDDLEWARE", "none", 1); }
		if (kind != "plain") { setenv("LD_PRELOAD", getenv("SHIM_LIBRARY"), 1); }
		const int log = kind == "inproc" ? dup(1) : -1; const int out = open((work + "/px4.log").c_str(), O_WRONLY | O_CREAT | O_TRUNC, 0644); (void)log;
		dup2(open("/dev/null", O_RDONLY), 0); if (kind != "inproc") { dup2(out, 1); } dup2(out, 2);
		execl(px4.c_str(), px4.c_str(), "-d", "-i", instance.c_str(), "-w", work.c_str(), etc.c_str(), nullptr); _exit(127);
	}
	int status = 0;
	if (kind == "inproc") { waitpid(pid, &status, 0); return WIFEXITED(status) ? WEXITSTATUS(status) : 1; }
	Link link;
	if (kind == "shm" || kind == "spin") {
		const double spin = kind == "spin" ? 50. : 0.;
		link = {[shared](const void *p, size_t n) { shared->to_px4.write(p, n, true); return true; }, [shared, spin](void *p, size_t n, int t) -> int { return shared->to_program.wait(spin, t, true) ? shared->to_program.read(p, n) : 0; }};
	} else if (kind == "pipe") { const int out = open((path + ".in").c_str(), O_WRONLY), in = open((path + ".out").c_str(), O_RDONLY); link = stream(in, out);
	} else { const int c = accept4(listener, nullptr, nullptr, SOCK_CLOEXEC); if (kind != "unix") { setsockopt(c, IPPROTO_TCP, TCP_NODELAY, &yes, sizeof(yes)); } link = stream(c, c); }
	const int bad = fly(getenv("LABEL") ? getenv("LABEL") : kind.c_str(), link, kind == "plain" ? nullptr : shared, pid, atoi(instance.c_str()), atol(count.c_str()));
	kill(pid, SIGTERM); for (int i = 0; i < 300 && waitpid(pid, &status, WNOHANG) == 0; i++) { usleep(10000); } kill(pid, SIGKILL); waitpid(pid, &status, 0);
	return bad;
}
