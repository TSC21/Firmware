// Probe of #27297's POSIX layer (head 3e6b570ed22), linked unmodified, against what POSIX requires.
// Every line prints: id | what POSIX requires | what happened | OK or DEVIATES.
// Build: see README.md. Child modes (argv[1]) are used by the tests that need a second process.
#include <unistd.h>
#include <fcntl.h>
#include <poll.h>
#include <dirent.h>
#include <libgen.h>
#include <termios.h>
#include <signal.h>
#include <pwd.h>
#include <sys/file.h>
#include <sys/ioctl.h>
#include <sys/mman.h>
#include <sys/socket.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <net/if.h>
#include <cerrno>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <thread>
#include <vector>

extern "C" int kill(pid_t pid, int sig); // defined by posix/proc/sched.cpp, declared by no header

static int deviations = 0;
static void row(const char *id, const char *need, const std::string &got, bool ok)
{
	if (!ok) { deviations++; }

	printf("%-26s | %-58s | %-46s | %s\n", id, need, got.c_str(), ok ? "OK" : "DEVIATES");
	fflush(stdout);
}
static std::string num(long long v) { return std::to_string(v); }
static std::string res(long long r) { return num(r) + " errno " + num(errno); }
static double ms_since(std::chrono::steady_clock::time_point t)
{
	return std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t).count();
}
static DWORD run_child(const std::string &args, bool wait = true, DWORD *pid = nullptr, HANDLE *h = nullptr)
{
	char exe[MAX_PATH];
	GetModuleFileNameA(nullptr, exe, sizeof(exe));
	std::string cmd = std::string("\"") + exe + "\" " + args;
	STARTUPINFOA si{}; si.cb = sizeof(si);
	PROCESS_INFORMATION pi{};

	if (!CreateProcessA(nullptr, &cmd[0], nullptr, nullptr, FALSE, 0, nullptr, nullptr, &si, &pi)) { return 0xdead; }

	CloseHandle(pi.hThread);

	if (pid) { *pid = pi.dwProcessId; }

	DWORD code = 0;

	if (wait) { WaitForSingleObject(pi.hProcess, 20000); GetExitCodeProcess(pi.hProcess, &code); }

	if (h) { *h = pi.hProcess; } else { CloseHandle(pi.hProcess); }

	return code;
}
static sockaddr_in loopback(unsigned short port = 0)
{
	sockaddr_in a{};
	a.sin_family = AF_INET; a.sin_addr.s_addr = htonl(INADDR_LOOPBACK); a.sin_port = htons(port);
	return a;
}
static int udp_bound(sockaddr_in &a)
{
	int s = (int)socket(AF_INET, SOCK_DGRAM, 0);
	bind(s, (sockaddr *)&a, sizeof(a));
	socklen_t l = sizeof(a);
	getsockname(s, (sockaddr *)&a, &l);
	return s;
}

int main(int argc, char **argv)
{
	if (argc > 1) {
		const std::string mode = argv[1];

		if (mode == "close-1") { errno = 0; int r = close(-1); return (r == -1 && errno == EBADF) ? 42 : 43; }

		if (mode == "sleep") { Sleep(5000); return 0; }

		if (mode == "exit7") { return 7; }

		if (mode == "access-x") { errno = 0; int r = access(".", X_OK); return r == 0 ? 42 : 43; }

		return 1;
	}

	setvbuf(stdout, nullptr, _IONBF, 0);
	printf("sizeof(off_t) %d, sizeof(long) %d, wine %d\n", (int)sizeof(off_t), (int)sizeof(long),
	       GetProcAddress(GetModuleHandleA("ntdll.dll"), "wine_get_version") != nullptr);
	const char *F = "probe.tmp";
	const char *G = "probe2.tmp";
	auto put = [](const char *p, const char *text) { int fd = open(p, O_CREAT | O_TRUNC | O_RDWR | O_BINARY, 0600); (void)!write(fd, text, (unsigned)strlen(text)); close(fd); };
	auto get = [](const char *p) { std::string s(64, 0); int fd = open(p, O_RDONLY | O_BINARY); int n = fd < 0 ? 0 : read(fd, &s[0], 64); if (fd >= 0) { close(fd); } s.resize(n > 0 ? n : 0); return s; };

	// descriptors
	DWORD code = run_child("close-1");
	char hex[32]; snprintf(hex, sizeof(hex), "child exit 0x%lx", (unsigned long)code);
	row("close(-1)", "-1 with EBADF, the process goes on", hex, code == 42);
	code = run_child("access-x");
	snprintf(hex, sizeof(hex), "child exit 0x%lx", (unsigned long)code);
	row("access(X_OK)", "0 for a directory, the process goes on", hex, code == 42);
	{
		int fd = open(F, O_CREAT | O_TRUNC | O_RDWR | O_NONBLOCK, 0600);
		(void)!write(fd, "a\nb\n", 4); close(fd);
		struct stat st{}; stat(F, &st);
		row("open(O_NONBLOCK)", "writes 4 bytes for \"a\\nb\\n\"", num(st.st_size) + " bytes, O_NONBLOCK 0x" + [] { char b[16]; snprintf(b, sizeof(b), "%x", O_NONBLOCK); return std::string(b); }(), st.st_size == 4);
	}
	row("off_t", "64-bit, as on Linux", num(sizeof(off_t)) + " bytes", sizeof(off_t) == 8);
	{
		int fd = open(F, O_RDONLY); int stale = fd; close(fd);
		errno = 0; int r = fcntl(stale, F_GETFD);
		row("fcntl(F_GETFD) closed fd", "-1 with EBADF", res(r), r == -1);
		fd = open(F, O_RDONLY); errno = 0; r = fcntl(fd, F_GETFL);
		int w = open(F, O_WRONLY); int rw = fcntl(w, F_GETFL);
		row("fcntl(F_GETFL)", "access mode differs for O_RDONLY and O_WRONLY", num(r) + " and " + num(rw), r != rw);
		errno = 0; r = fsync(fd);
		row("fsync(O_RDONLY fd)", "0", res(r), r == 0);
		errno = 0; int spare = open(G, O_CREAT | O_RDWR, 0600); r = dup2(fd, spare);
		row("dup2", "returns the new descriptor", num(r) + " for " + num(spare), r == spare);
		close(fd); close(w); close(spare);
	}
	{
		int p[2]; pipe2(p, O_NONBLOCK);
		std::string got = "still blocked after 300 ms"; volatile bool done = false; int r = 0, e = 0;
		std::thread t([&] { char c; errno = 0; r = read(p[0], &c, 1); e = errno; done = true; });
		Sleep(300); bool returned = done;

		if (!returned) { (void)!write(p[1], "x", 1); }

		t.join();
		row("pipe2(O_NONBLOCK) read", "-1 with EAGAIN at once", returned ? num(r) + " errno " + num(e) : got, returned && r == -1 && e == EAGAIN);
		(void)!write(p[1], "12345", 5); int n = 0; errno = 0; r = ioctl(p[0], FIONREAD, &n);
		row("ioctl(FIONREAD) on a pipe", "0 and 5 bytes (MAVLink console)", res(r) + ", n=" + num(n), r == 0 && n == 5);
		close(p[1]); close(p[0]);
		pipe(p); close(p[0]); errno = 0; r = write(p[1], "x", 1);
		row("write() without reader", "-1 with EPIPE (32)", res(r), r == -1 && errno == EPIPE);
		close(p[1]);
	}
	// files
	{
		put(F, "hello"); int fd = open(F, O_RDONLY); errno = 0; int r = unlink(F);
		row("unlink() of an open file", "0, the name is gone", res(r), r == 0); close(fd); unlink(F);
		put(F, "new"); put(G, "old"); errno = 0; r = rename(F, G);
		row("rename() onto a file", "0, target replaced", res(r) + " \"" + get(G) + "\"", r == 0 && get(G) == "new");
		put(F, "target"); put(G, "precious"); errno = 0; r = symlink(F, G);
		row("symlink() onto a file", "-1 with EEXIST, file untouched", res(r) + " \"" + get(G) + "\"", r == -1 && errno == EEXIST && get(G) == "precious");
		unlink(G); errno = 0; r = symlink(F, G); char b[600] = {}; int n = r == 0 ? (int)readlink(G, b, sizeof(b) - 1) : -1;
		struct stat st{}; lstat(G, &st);
		row("readlink()", "the text \"probe.tmp\"", n < 0 ? "symlink " + res(r) : "\"" + std::string(b, n).substr(0, 40) + "\"", n >= 0 && std::string(b, n) == F);
		row("lstat() of a link", "S_ISLNK", num(st.st_mode & S_IFMT) + ", S_ISLNK " + num(S_ISLNK(st.st_mode)), S_ISLNK(st.st_mode)); unlink(G);
		put(F, "plain"); errno = 0; n = (int)readlink(F, b, sizeof(b));
		row("readlink() of a file", "-1 with EINVAL", res(n), n == -1 && errno == EINVAL);
		put(F, "original"); fd = open(F, O_RDWR); char *m = (char *)mmap(nullptr, 8, PROT_READ | PROT_WRITE, MAP_PRIVATE, fd, 0);

		if (m != MAP_FAILED) { m[0] = 'X'; munmap(m, 8); }

		close(fd);
		row("mmap(MAP_PRIVATE) write", "the file keeps \"original\"", "\"" + get(F) + "\"", get(F) == "original");
		errno = 0; DIR *d = opendir(F);
		row("opendir() of a file", "null with ENOTDIR (20)", (d ? "stream" : "null") + std::string(" errno ") + num(errno), !d && errno == ENOTDIR);

		if (d) { closedir(d); }

		errno = 0; d = opendir("");
		row("opendir(\"\")", "null with ENOENT", (d ? "stream of the drive root" : "null") + std::string(" errno ") + num(errno), !d && errno == ENOENT);

		if (d) { closedir(d); }

		fd = open(F, O_RDWR); errno = 0; r = flock(fd, LOCK_EX | LOCK_NB); int r2 = flock(fd, LOCK_EX | LOCK_NB);
		row("flock() twice on one fd", "0 and 0", num(r) + " and " + res(r2), r == 0 && r2 == 0); close(fd);
	}
	{
		char a[] = "/usr/lib/"; char *s = basename(a);
		row("basename(\"/usr/lib/\")", "\"lib\"", std::string("\"") + s + "\"", !strcmp(s, "lib"));
		char c[] = "/usr/lib/"; s = dirname(c);
		row("dirname(\"/usr/lib/\")", "\"/usr\"", std::string("\"") + s + "\"", !strcmp(s, "/usr"));
	}
	// environment, users, processes
	{
		setenv("PROBE_EMPTY", "", 1); const char *v = getenv("PROBE_EMPTY");
		row("setenv(name, \"\")", "getenv() returns an empty text", v ? "\"" + std::string(v) + "\"" : "null, the variable is gone", v && !*v);
		struct passwd *pw = getpwuid(4242);
		row("getpwuid(4242)", "null for an unknown user", pw ? std::string("user ") + "(name hidden)" + " uid " + num(pw->pw_uid) : "null", pw == nullptr);
		DWORD pid = 0; HANDLE h = nullptr; run_child("sleep", false, &pid, &h); errno = 0; int r = kill((pid_t)pid, SIGCONT); Sleep(300);
		DWORD c = 0; GetExitCodeProcess(h, &c);
		row("kill(child, SIGCONT)", "the child goes on", res(r) + (c == STILL_ACTIVE ? ", alive" : ", child ended with " + num(c)), c == STILL_ACTIVE);
		TerminateProcess(h, 0); CloseHandle(h);
		run_child("exit7", true, &pid); Sleep(200); int st = -1; errno = 0; r = (int)waitpid((pid_t)pid, &st, 0);
		row("waitpid() of a finished child", "its pid and exit status 7", res(r) + " status " + num(st), r == (int)pid && WEXITSTATUS(st) == 7);
	}
	// serial
	{
		struct termios t{}; errno = 0; int r = tcgetattr(999, &t); int e = errno; int r2 = tcsetattr(999, TCSANOW, &t);
		row("tcgetattr/tcsetattr(999)", "-1 with EBADF", num(r) + " errno " + num(e) + " and " + num(r2), r == -1 && r2 == -1);
	}
	// sockets
	{
		sockaddr_in a = loopback(); int s = udp_bound(a); int c = (int)socket(AF_INET, SOCK_DGRAM, 0);
		row("socket()", "the lowest free descriptor", "values " + num(s) + " and " + num(c), s < 16);
		sendto(c, "peek", 4, 0, (sockaddr *)&a, sizeof(a)); Sleep(50);
		char b[16] = {}; iovec iov{b, sizeof(b)}; msghdr m{}; m.msg_iov = &iov; m.msg_iovlen = 1;
		int r = (int)recvmsg(s, &m, MSG_PEEK); u_long left = 0; ioctlsocket(s, FIONREAD, &left);
		row("recvmsg(MSG_PEEK)", "the datagram stays queued", num(r) + " read, " + num(left) + " left", left > 0);

		if (left) { recv(s, b, sizeof(b), 0); }

		sendto(c, "0123456789", 10, 0, (sockaddr *)&a, sizeof(a)); Sleep(50); errno = 0; r = (int)recv(s, b, 4, 0);
		row("recv() into a short buffer", "4, the rest of the datagram is dropped", res(r), r == 4);
		struct timeval tv = {0, 50000}; setsockopt(s, SOL_SOCKET, SO_RCVTIMEO, (const char *)&tv, sizeof(tv));
		std::thread t([&] { Sleep(600); sendto(c, "late", 4, 0, (sockaddr *)&a, sizeof(a)); });
		auto t0 = std::chrono::steady_clock::now(); errno = 0; r = (int)recv(s, b, sizeof(b), 0); double el = ms_since(t0); int e = errno;
		t.join(); char txt[96]; snprintf(txt, sizeof(txt), "%d errno %d after %.0f ms", r, e, el);
		row("SO_RCVTIMEO {0, 50000}", "-1 with EAGAIN after 50 ms", txt, r == -1 && el > 45 && el < 200);
		errno = 0; r = (int)read(s, b, 1);
		// a read() that reached the socket would block or return data; a CRT error is the deviation
		row("read() on a socket", "works like recv() (EAGAIN or data)", res(r), r >= 0 || errno == EAGAIN);
		errno = 0; r = close(s); e = errno; sockaddr_in again = a; int s2 = (int)socket(AF_INET, SOCK_DGRAM, 0);
		int rb = bind(s2, (sockaddr *)&again, sizeof(again));
		row("close() of a UDP socket", "0, and the port can be bound again", num(r) + " errno " + num(e) + ", bind again " + num(rb), r == 0 && rb == 0);
		closesocket(s2); closesocket(c);
		int l = (int)socket(AF_INET, SOCK_STREAM, 0); sockaddr_in la = loopback(); bind(l, (sockaddr *)&la, sizeof(la)); listen(l, 1);
		socklen_t n = sizeof(la); getsockname(l, (sockaddr *)&la, &n); int k = (int)socket(AF_INET, SOCK_STREAM, 0);
		u_long nb = 1; ioctlsocket(k, FIONBIO, &nb); errno = 0; r = connect(k, (sockaddr *)&la, sizeof(la));
		row("connect() non-blocking", "0, or -1 with EINPROGRESS", res(r), r == 0 || errno == EINPROGRESS);
		int srv = (int)accept(l, nullptr, nullptr); nb = 0; ioctlsocket(k, FIONBIO, &nb); shutdown(k, SHUT_WR); errno = 0; r = (int)send(k, "x", 1, 0);
		row("send() after SHUT_WR", "-1 with EPIPE (32)", res(r), r == -1 && errno == EPIPE);
		closesocket(srv); closesocket(k); closesocket(l);
		in_addr ia{}; r = inet_aton("127.1", &ia);
		row("inet_aton(\"127.1\")", "1, 127.0.0.1", num(r), r == 1);
		int bad = 0, all = 0; struct if_nameindex *list = if_nameindex();

		for (struct if_nameindex *i = list; i && i->if_name; i++) { all++; if (if_nametoindex(i->if_name) != i->if_index || i->if_index == 0) { bad++; } }

		row("if_nameindex round trip", "every name maps back to its index", num(bad) + " of " + num(all) + " do not", bad == 0);
		row("MSG_DONTWAIT", "a flag, not 0", num(MSG_DONTWAIT), MSG_DONTWAIT != 0);
	}
	// poll timing on a mixed set
	{
		int p[2]; pipe(p); double least = 1e9; int early = 0;

		for (int i = 0; i < 150; i++) {
			struct pollfd pf{}; pf.fd = p[0]; pf.events = POLLIN; Sleep(i % 7);
			auto t0 = std::chrono::steady_clock::now(); poll(&pf, 1, 20); double el = ms_since(t0);

			if (el < least) { least = el; }

			if (el < 20) { early++; }
		}

		char txt[96]; snprintf(txt, sizeof(txt), "%d of 150 early, shortest %.2f ms", early, least);
		row("poll(pipe, 20 ms)", "never shorter than 20 ms", txt, early == 0); close(p[0]); close(p[1]);
	}
	// one number, two objects: a CRT descriptor that equals an open SOCKET
	{
		sockaddr_in a = loopback(); int s = udp_bound(a); std::vector<int> fds; int hit = -1;

		for (int i = 0; i < 2000 && hit < 0; i++) { int fd = open(F, O_RDONLY); if (fd < 0) { break; } fds.push_back(fd); if (fd == s) { hit = fd; } if (fd > s) { break; } }

		if (hit >= 0) {
			struct pollfd pf{}; pf.fd = hit; pf.events = POLLIN; int r = poll(&pf, 1, 0);
			row("fd number equals a SOCKET", "a regular file polls readable (1)", "descriptor " + num(hit) + " is a file and a socket, poll " + num(r), r == 1);

		} else { row("fd number equals a SOCKET", "never", "socket " + num(s) + ", files up to " + num(fds.empty() ? -1 : fds.back()), true); }

		for (int fd : fds) { close(fd); }

		closesocket(s);
	}
	unlink(F); unlink(G);
	printf("%d deviations\n", deviations);
	return 0;
}
