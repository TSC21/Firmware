/* What does it cost to hand a message to somebody else and to get one back?
 *
 * One round trip with the sizes of a simulation step (HIL_SENSOR 77 bytes, HIL_ACTUATOR_CONTROLS 93 bytes)
 * between two threads of one process and between two processes, over everything the system offers for it.
 * No PX4 in it: this is the part of a step that a different transport can change.
 *
 *   pingpong [ROUND_TRIPS]          all transports
 *
 * Build: g++ -O2 -std=c++17 -pthread pingpong.cpp     x86_64-w64-mingw32-g++-posix ... -lws2_32 -lsynchronization
 */
#include <algorithm>
#include <atomic>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <functional>
#include <string>
#include <thread>
#include <vector>

#if defined(_WIN32)
#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>
#include <psapi.h>
struct sockaddr_un_ { unsigned short sun_family; char sun_path[108]; }; // afunix.h is missing in old headers
#else
#include <arpa/inet.h>
#include <cerrno>
#include <netinet/in.h>
#include <netinet/tcp.h>
#include <signal.h>
#include <sys/mman.h>
#include <sys/resource.h>
#include <sys/socket.h>
#include <sys/wait.h>
#include <time.h>
#include <unistd.h>
#if defined(__linux__)
#include <linux/futex.h>
#include <sys/syscall.h>
#elif defined(__APPLE__)
#include <Availability.h>
#include <pthread.h>
#if __MAC_OS_X_VERSION_MAX_ALLOWED >= 140400
#include <os/os_sync_wait_on_address.h>
#define HAVE_OS_SYNC 1
#endif
#endif
#endif

constexpr size_t REQUEST = 77, ANSWER = 93;

static double now_us()
{
#if defined(_WIN32)
	LARGE_INTEGER t, f; QueryPerformanceCounter(&t); QueryPerformanceFrequency(&f);
	return 1e6 * static_cast<double>(t.QuadPart) / static_cast<double>(f.QuadPart);
#else
	timespec t; clock_gettime(CLOCK_MONOTONIC, &t); return t.tv_sec * 1e6 + t.tv_nsec * 1e-3;
#endif
}

struct Link { // one side
	std::function<void(const void *, size_t)> send;
	std::function<void(void *, size_t)> receive;
};

static void report(const char *name, std::vector<float> &v)
{
	std::sort(v.begin(), v.end()); const size_t n = v.size();
	printf("%-44s median %6.1f  p10 %6.1f  p90 %6.1f  p99 %6.1f  p99.9 %7.1f  max %8.0f us\n", name, v[n / 2], v[n / 10], v[n * 9 / 10], v[n * 99 / 100], v[n * 999 / 1000], v[n - 1]);
	fflush(stdout);
}

static void answer_until_end(const Link &link, long count)
{
	char in[256], out[256] {};
	for (long i = 0; i < count; i++) { link.receive(in, REQUEST); out[0] = in[0]; link.send(out, ANSWER); }
}

static void ask(const char *name, const Link &link, long count)
{
	char out[256] {}, in[256]; std::vector<float> us; us.reserve(count);
	for (long i = 0; i < count; i++) {
		out[0] = static_cast<char>(i); const double t = now_us();
		link.send(out, REQUEST); link.receive(in, ANSWER);
		if (i >= count / 10) { us.push_back(static_cast<float>(now_us() - t)); }
		if (in[0] != out[0]) { printf("%s: wrong answer\n", name); exit(1); }
	}
	report(name, us);
}

/* ---- memory that both sides see: a flag for each direction ---------------------------------------- */
struct Box { alignas(64) std::atomic<uint32_t> full{0}; alignas(64) char data[256]; };
struct Shared { Box request, answer; };

using Wait = std::function<void(std::atomic<uint32_t> &, uint32_t)>;   // sleep while the value is this one
using Wake = std::function<void(std::atomic<uint32_t> &)>;

static void put(Box &b, const void *p, size_t n, const Wake &wake) { memcpy(b.data, p, n); b.full.store(1, std::memory_order_release); wake(b.full); }
static void get(Box &b, void *p, size_t n, const Wait &wait) { while (b.full.load(std::memory_order_acquire) == 0) { wait(b.full, 0); } memcpy(p, b.data, n); b.full.store(0, std::memory_order_relaxed); }

static Link program_side(Shared &s, Wait wait, Wake wake) { return {[&s, wake](const void *p, size_t n) { put(s.request, p, n, wake); }, [&s, wait](void *p, size_t n) { get(s.answer, p, n, wait); }}; }
static Link px4_side(Shared &s, Wait wait, Wake wake) { return {[&s, wake](const void *p, size_t n) { put(s.answer, p, n, wake); }, [&s, wait](void *p, size_t n) { get(s.request, p, n, wait); }}; }

static void pause_cpu()
{
#if defined(__x86_64__) || defined(_M_X64)
	__builtin_ia32_pause();
#elif defined(__aarch64__)
	__asm__ volatile("yield");
#endif
}
static const Wait spin = [](std::atomic<uint32_t> &, uint32_t) { pause_cpu(); };
static const Wake no_wake = [](std::atomic<uint32_t> &) {};

static void threads(const char *name, long count, Wait wait, Wake wake)
{
	static Shared s; s.request.full = 0; s.answer.full = 0;
	std::thread t([&] { answer_until_end(px4_side(s, wait, wake), count); });
	ask(name, program_side(s, wait, wake), count); t.join();
}

#if defined(__linux__)
static Wait futex_wait(int flag) { return [flag](std::atomic<uint32_t> &a, uint32_t v) { syscall(SYS_futex, &a, FUTEX_WAIT | flag, v, nullptr, nullptr, 0); }; }
static Wake futex_wake(int flag) { return [flag](std::atomic<uint32_t> &a) { syscall(SYS_futex, &a, FUTEX_WAKE | flag, 1, nullptr, nullptr, 0); }; }
/* first look for a while, then sleep */
static Wait spin_then(Wait wait, double limit_us) { return [wait, limit_us](std::atomic<uint32_t> &a, uint32_t v) { const double end = now_us() + limit_us; do { for (int i = 0; i < 50; i++) { if (a.load(std::memory_order_acquire) != v) { return; } pause_cpu(); } } while (now_us() < end); wait(a, v); }; }
#endif

#if !defined(_WIN32)
struct ReadyToWait { pthread_mutex_t lock; pthread_cond_t cond; };
static void write_all(int fd, const void *p, size_t n) { if (write(fd, p, n) != static_cast<ssize_t>(n)) { perror("write"); _exit(1); } }
static void read_all(int fd, void *p, size_t n) { size_t have = 0; while (have < n) { const ssize_t r = read(fd, static_cast<char *>(p) + have, n - have); if (r <= 0) { _exit(1); } have += static_cast<size_t>(r); } }
static Link descriptors(int in, int out) { return {[out](const void *p, size_t n) { write_all(out, p, n); }, [in](void *p, size_t n) { read_all(in, p, n); }}; }

static long switches(int who) { rusage r; getrusage(who, &r); return r.ru_nvcsw + r.ru_nivcsw; }
static double cpu(int who) { rusage r; getrusage(who, &r); return (r.ru_utime.tv_sec + r.ru_stime.tv_sec) * 1e6 + r.ru_utime.tv_usec + r.ru_stime.tv_usec; }

static void processes(const char *name, long count, const std::function<Link()> &child, const std::function<Link()> &parent)
{
	const long s0 = switches(RUSAGE_SELF) + switches(RUSAGE_CHILDREN); const double c0 = cpu(RUSAGE_SELF) + cpu(RUSAGE_CHILDREN);
	const pid_t pid = fork();
	if (pid == 0) { answer_until_end(child(), count); _exit(0); }
	ask(name, parent(), count); int status; waitpid(pid, &status, 0);
	printf("%-44s %.1f context switches and %.1f us of CPU time for one round trip, both sides\n", "", double(switches(RUSAGE_SELF) + switches(RUSAGE_CHILDREN) - s0) / count, (cpu(RUSAGE_SELF) + cpu(RUSAGE_CHILDREN) - c0) / count);
}

int main(int argc, char **argv)
{
	const long count = argc > 1 ? atol(argv[1]) : 100000;
	signal(SIGPIPE, SIG_IGN);

	{ // threads, the way C++ programs do it
		static pthread_mutex_t m = PTHREAD_MUTEX_INITIALIZER; static pthread_cond_t c = PTHREAD_COND_INITIALIZER;
		threads("2 threads, mutex and condition variable", count,
		[](std::atomic<uint32_t> &a, uint32_t v) { pthread_mutex_lock(&m); while (a.load() == v) { pthread_cond_wait(&c, &m); } pthread_mutex_unlock(&m); },
		[](std::atomic<uint32_t> &) { pthread_mutex_lock(&m); pthread_cond_broadcast(&c); pthread_mutex_unlock(&m); });
	}
#if defined(__linux__)
	threads("2 threads, futex", count, futex_wait(FUTEX_PRIVATE_FLAG), futex_wake(FUTEX_PRIVATE_FLAG));
#elif defined(HAVE_OS_SYNC)
	if (__builtin_available(macOS 14.4, *)) {
		threads("2 threads, os_sync_wait_on_address", count, [](std::atomic<uint32_t> &a, uint32_t v) { os_sync_wait_on_address(&a, v, 4, OS_SYNC_WAIT_ON_ADDRESS_NONE); }, [](std::atomic<uint32_t> &a) { os_sync_wake_by_address_any(&a, 4, OS_SYNC_WAKE_BY_ADDRESS_NONE); });
	}
#endif
	threads("2 threads, busy waiting", count, spin, no_wake);

	Shared &s = *new (mmap(nullptr, sizeof(Shared), PROT_READ | PROT_WRITE, MAP_SHARED | MAP_ANONYMOUS, -1, 0)) Shared;
#if defined(__linux__)
	processes("2 processes, shared memory and futex", count, [&] { return px4_side(s, futex_wait(0), futex_wake(0)); }, [&] { return program_side(s, futex_wait(0), futex_wake(0)); });
	processes("2 processes, the same, 20 us of looking first", count, [&] { return px4_side(s, spin_then(futex_wait(0), 20), futex_wake(0)); }, [&] { return program_side(s, spin_then(futex_wait(0), 20), futex_wake(0)); });
#elif defined(HAVE_OS_SYNC)
	if (__builtin_available(macOS 14.4, *)) {
		const Wait wait = [](std::atomic<uint32_t> &a, uint32_t v) { os_sync_wait_on_address(&a, v, 4, OS_SYNC_WAIT_ON_ADDRESS_SHARED); };
		const Wake wake = [](std::atomic<uint32_t> &a) { os_sync_wake_by_address_any(&a, 4, OS_SYNC_WAKE_BY_ADDRESS_SHARED); };
		processes("2 processes, shared memory, os_sync_wait", count, [&] { return px4_side(s, wait, wake); }, [&] { return program_side(s, wait, wake); });
	}
#endif
	processes("2 processes, shared memory, busy waiting", count, [&] { return px4_side(s, spin, no_wake); }, [&] { return program_side(s, spin, no_wake); });
	{ int a[2], b[2]; if (pipe(a) || pipe(b)) { return 1; } processes("2 processes, two pipes", count, [&] { return descriptors(a[0], b[1]); }, [&] { return descriptors(b[0], a[1]); }); }
	{ int a[2]; if (socketpair(AF_UNIX, SOCK_STREAM, 0, a)) { return 1; } processes("2 processes, socketpair (AF_UNIX stream)", count, [&] { return descriptors(a[1], a[1]); }, [&] { return descriptors(a[0], a[0]); }); }
	{
		const int l = socket(AF_INET, SOCK_STREAM, 0); int yes = 1; sockaddr_in a{}; a.sin_family = AF_INET; a.sin_addr.s_addr = htonl(INADDR_LOOPBACK); socklen_t n = sizeof(a);
		if (bind(l, reinterpret_cast<sockaddr *>(&a), sizeof(a)) || listen(l, 1) || getsockname(l, reinterpret_cast<sockaddr *>(&a), &n)) { return 1; }
		processes("2 processes, TCP on 127.0.0.1", count,
		[&] { const int c = socket(AF_INET, SOCK_STREAM, 0); setsockopt(c, IPPROTO_TCP, TCP_NODELAY, &yes, sizeof(yes)); if (connect(c, reinterpret_cast<sockaddr *>(&a), sizeof(a))) { _exit(1); } return descriptors(c, c); },
		[&] { const int c = accept(l, nullptr, nullptr); setsockopt(c, IPPROTO_TCP, TCP_NODELAY, &yes, sizeof(yes)); return descriptors(c, c); });
	}
}
#else /* Windows */
#define CHECK(x) do { if (!(x)) { printf("%s failed: %lu\n", #x, GetLastError()); exit(1); } } while (0)
static void write_all(HANDLE h, const void *p, size_t n) { DWORD w; CHECK(WriteFile(h, p, static_cast<DWORD>(n), &w, nullptr) && w == n); }
static void read_all(HANDLE h, void *p, size_t n) { size_t have = 0; while (have < n) { DWORD r; if (!ReadFile(h, static_cast<char *>(p) + have, static_cast<DWORD>(n - have), &r, nullptr) || r == 0) { exit(1); } have += r; } }
static Link handles(HANDLE in, HANDLE out) { return {[out](const void *p, size_t n) { write_all(out, p, n); }, [in](void *p, size_t n) { read_all(in, p, n); }}; }
static Link sockets(SOCKET s) { return {[s](const void *p, size_t n) { CHECK(send(s, static_cast<const char *>(p), static_cast<int>(n), 0) == static_cast<int>(n)); }, [s](void *p, size_t n) { size_t have = 0; while (have < n) { const int r = recv(s, static_cast<char *>(p) + have, static_cast<int>(n - have), 0); if (r <= 0) { exit(1); } have += static_cast<size_t>(r); } }}; }

struct Mapping { Shared *shared; HANDLE request, answer; };
static Mapping mapping(const std::string &name)
{
	HANDLE m = CreateFileMappingA(INVALID_HANDLE_VALUE, nullptr, PAGE_READWRITE, 0, sizeof(Shared), (name + "-memory").c_str()); CHECK(m);
	return {static_cast<Shared *>(MapViewOfFile(m, FILE_MAP_ALL_ACCESS, 0, 0, sizeof(Shared))), CreateEventA(nullptr, FALSE, FALSE, (name + "-request").c_str()), CreateEventA(nullptr, FALSE, FALSE, (name + "-answer").c_str())};
}
static Link with_events(const Mapping &m, bool program)
{
	Box &out = program ? m.shared->request : m.shared->answer, &in = program ? m.shared->answer : m.shared->request;
	const HANDLE out_event = program ? m.request : m.answer, in_event = program ? m.answer : m.request;
	return {[&out, out_event](const void *p, size_t n) { put(out, p, n, [out_event](std::atomic<uint32_t> &) { SetEvent(out_event); }); }, [&in, in_event](void *p, size_t n) { get(in, p, n, [in_event](std::atomic<uint32_t> &, uint32_t) { WaitForSingleObject(in_event, INFINITE); }); }};
}
static SOCKET unix_socket(const std::string &path, bool server)
{
	const SOCKET s = socket(AF_UNIX, SOCK_STREAM, 0); if (s == INVALID_SOCKET) { return s; }
	sockaddr_un_ a{}; a.sun_family = AF_UNIX; strncpy(a.sun_path, path.c_str(), sizeof(a.sun_path) - 1);
	if (server) { DeleteFileA(path.c_str()); CHECK(bind(s, reinterpret_cast<sockaddr *>(&a), sizeof(a)) == 0 && listen(s, 1) == 0); return s; }
	CHECK(connect(s, reinterpret_cast<sockaddr *>(&a), sizeof(a)) == 0); return s;
}

static Link child_side(const std::string &kind, const std::string &name)
{
	if (kind == "events") { return with_events(mapping(name), false); }
	if (kind == "spin") { return px4_side(*mapping(name).shared, spin, no_wake); }
	if (kind == "pipe") { return handles(GetStdHandle(STD_INPUT_HANDLE), GetStdHandle(STD_OUTPUT_HANDLE)); }
	if (kind == "named") { const HANDLE h = CreateFileA(name.c_str(), GENERIC_READ | GENERIC_WRITE, 0, nullptr, OPEN_EXISTING, 0, nullptr); CHECK(h != INVALID_HANDLE_VALUE); return handles(h, h); }
	if (kind == "unix") { return sockets(unix_socket(name, false)); }
	const SOCKET s = socket(AF_INET, SOCK_STREAM, 0); int yes = 1; setsockopt(s, IPPROTO_TCP, TCP_NODELAY, reinterpret_cast<char *>(&yes), sizeof(yes));
	sockaddr_in a{}; a.sin_family = AF_INET; a.sin_addr.s_addr = htonl(INADDR_LOOPBACK); a.sin_port = htons(static_cast<unsigned short>(atoi(name.c_str())));
	CHECK(connect(s, reinterpret_cast<sockaddr *>(&a), sizeof(a)) == 0); return sockets(s);
}

static void processes(const char *title, const char *kind, const std::string &name, long count, const std::function<Link()> &parent, HANDLE in = nullptr, HANDLE out = nullptr)
{
	char self[MAX_PATH]; GetModuleFileNameA(nullptr, self, sizeof(self));
	std::string line = std::string("\"") + self + "\" child " + kind + " " + name + " " + std::to_string(count);
	STARTUPINFOA start{}; start.cb = sizeof(start); PROCESS_INFORMATION child{};
	if (in) { start.dwFlags = STARTF_USESTDHANDLES; start.hStdInput = in; start.hStdOutput = out; start.hStdError = GetStdHandle(STD_ERROR_HANDLE); }
	CHECK(CreateProcessA(nullptr, &line[0], nullptr, nullptr, in != nullptr, 0, nullptr, nullptr, &start, &child));
	ask(title, parent(), count); WaitForSingleObject(child.hProcess, 10000); CloseHandle(child.hProcess); CloseHandle(child.hThread);
}

int main(int argc, char **argv)
{
	WSADATA data; WSAStartup(MAKEWORD(2, 2), &data);
	if (argc == 5) { answer_until_end(child_side(argv[2], argv[3]), atol(argv[4])); return 0; }
	const long count = argc > 1 ? atol(argv[1]) : 100000; const std::string id = "px4-pingpong-" + std::to_string(GetCurrentProcessId());

	{ static SRWLOCK lock = SRWLOCK_INIT; static CONDITION_VARIABLE cond = CONDITION_VARIABLE_INIT;
	  threads("2 threads, SRWLOCK and CONDITION_VARIABLE", count, [](std::atomic<uint32_t> &a, uint32_t v) { AcquireSRWLockExclusive(&lock); while (a.load() == v) { SleepConditionVariableSRW(&cond, &lock, INFINITE, 0); } ReleaseSRWLockExclusive(&lock); }, [](std::atomic<uint32_t> &) { AcquireSRWLockExclusive(&lock); ReleaseSRWLockExclusive(&lock); WakeAllConditionVariable(&cond); }); }
	threads("2 threads, WaitOnAddress", count, [](std::atomic<uint32_t> &a, uint32_t v) { WaitOnAddress(&a, &v, sizeof(v), INFINITE); }, [](std::atomic<uint32_t> &a) { WakeByAddressSingle(&a); });
	threads("2 threads, busy waiting", count, spin, no_wake);
	{ const Mapping m = mapping(id); processes("2 processes, shared memory and two events", "events", id, count, [&] { return with_events(m, true); }); }
	{ const Mapping m = mapping(id + "s"); processes("2 processes, shared memory, busy waiting", "spin", id + "s", count, [&] { return program_side(*m.shared, spin, no_wake); }); }
	{ HANDLE r1, w1, r2, w2; SECURITY_ATTRIBUTES inherit{sizeof(inherit), nullptr, TRUE}; CHECK(CreatePipe(&r1, &w1, &inherit, 0) && CreatePipe(&r2, &w2, &inherit, 0));
	  SetHandleInformation(w1, HANDLE_FLAG_INHERIT, 0); SetHandleInformation(r2, HANDLE_FLAG_INHERIT, 0);
	  processes("2 processes, two anonymous pipes", "pipe", "-", count, [&] { return handles(r2, w1); }, r1, w2); }
	{ const std::string name = "\\\\.\\pipe\\" + id; const HANDLE p = CreateNamedPipeA(name.c_str(), PIPE_ACCESS_DUPLEX, PIPE_TYPE_BYTE, 1, 65536, 65536, 0, nullptr); CHECK(p != INVALID_HANDLE_VALUE);
	  processes("2 processes, one named pipe, both ways", "named", name, count, [&] { ConnectNamedPipe(p, nullptr); return handles(p, p); }); }
	{ char temp[MAX_PATH]; GetTempPathA(sizeof(temp), temp); const std::string path = std::string(temp) + id + ".sock"; const SOCKET l = unix_socket(path, true);
	  if (l == INVALID_SOCKET) { printf("%-44s not there: %d\n", "2 processes, AF_UNIX stream", WSAGetLastError()); }
	  else { processes("2 processes, AF_UNIX stream", "unix", path, count, [&] { return sockets(accept(l, nullptr, nullptr)); }); closesocket(l); DeleteFileA(path.c_str()); } }
	{ const SOCKET l = socket(AF_INET, SOCK_STREAM, 0); sockaddr_in a{}; a.sin_family = AF_INET; a.sin_addr.s_addr = htonl(INADDR_LOOPBACK); int n = sizeof(a), yes = 1;
	  CHECK(bind(l, reinterpret_cast<sockaddr *>(&a), sizeof(a)) == 0 && listen(l, 1) == 0 && getsockname(l, reinterpret_cast<sockaddr *>(&a), &n) == 0);
	  processes("2 processes, TCP on 127.0.0.1", "tcp", std::to_string(ntohs(a.sin_port)), count, [&] { const SOCKET c = accept(l, nullptr, nullptr); setsockopt(c, IPPROTO_TCP, TCP_NODELAY, reinterpret_cast<char *>(&yes), sizeof(yes)); return sockets(c); }); }
}
#endif
