// The same assertions run against the host's libc on Linux (which proves the test) and against the layer on
// Windows and Wine. No Windows header and no #ifdef: this file is what PX4 code looks like.
#include <errno.h>
#include <fcntl.h>
#include <netinet/in.h>
#include <poll.h>
#include <pthread.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <time.h>
#include <unistd.h>

#include <condition_variable>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <functional>
#include <mutex>
#include <string>
#include <thread>
#include <vector>

int third_party_uses_winsock(); // a source file that includes <winsock2.h> itself; a stub on Linux

static int failures = 0, checks = 0;
#define EXPECT(cond) do { checks++; errno_seen = errno; if (!(cond)) { failures++; printf("FAIL %s:%d %s (errno %d)\n", __func__, __LINE__, #cond, errno_seen); } } while (0)
static int errno_seen;
static double now_ms() { timespec t; clock_gettime(CLOCK_MONOTONIC, &t); return t.tv_sec * 1e3 + t.tv_nsec / 1e6; }
static void sleep_ms(long ms) { timespec t{ms / 1000, (ms % 1000) * 1000000}; nanosleep(&t, nullptr); }

// a class like PX4's CDev, whose members are called open, close, read, write and poll
struct Device {
	int open(int v) { return v + 1; }
	int close() { return 2; }
	long read(char *, size_t) { return 3; }
	long write(const char *, size_t) { return 4; }
	int poll(int) { return 5; }
	int bind() { return ::close(-1) == -1 ? 6 : 0; }
};

static void names()
{
	Device d; char c;
	EXPECT(d.open(0) + d.close() + d.read(&c, 1) + d.write(&c, 1) + d.poll(0) + d.bind() == 21);
	ssize_t (*r)(int, void *, size_t) = &::read;
	EXPECT(r(-1, &c, 1) == -1 && errno == EBADF);
	EXPECT(std::bind([](int a, int b) { return a - b; }, 5, std::placeholders::_1)(2) == 3);
}
static void files()
{
	const char *p = "poc_\xc3\xa9\xe6\x97\xa5.tmp"; // a name outside every ANSI code page
	int fd = open(p, O_CREAT | O_TRUNC | O_RDWR | O_NONBLOCK, 0600);
	EXPECT(fd >= 3);
	EXPECT(write(fd, "a\nb\n", 4) == 4);
	EXPECT((fcntl(fd, F_GETFL) & (O_ACCMODE | O_NONBLOCK)) == (O_RDWR | O_NONBLOCK));
	int ro = open(p, O_RDONLY); char b[16];
	EXPECT(read(ro, b, sizeof(b)) == 4 && memcmp(b, "a\nb\n", 4) == 0);
	EXPECT(write(ro, "x", 1) == -1 && errno == EBADF);
	EXPECT(open(p, O_CREAT | O_EXCL | O_RDWR, 0600) == -1 && errno == EEXIST);
	EXPECT(unlink(p) == 0);                        // while two descriptors have it open
	EXPECT(open(p, O_RDONLY) == -1 && errno == ENOENT);
	EXPECT(write(fd, "c", 1) == 1);
	int d = dup(ro);
	EXPECT(d > ro && close(ro) == 0 && read(d, b, sizeof(b)) == 1);
	EXPECT(dup2(d, fd) == fd && dup2(fd, fd) == fd);
	EXPECT(close(d) == 0 && close(fd) == 0 && close(fd) == -1 && errno == EBADF);
	EXPECT(close(-1) == -1 && errno == EBADF);
	EXPECT(fcntl(fd, F_GETFD) == -1 && errno == EBADF); // mavlink_main.cpp asks this about 0, 1 and 2
	fd = open("/dev/null", O_WRONLY);
	EXPECT(fd >= 0 && write(fd, "x", 1) == 1 && close(fd) == 0);
	{ std::ofstream f("poc.txt"); f << "stl"; }
	EXPECT(std::filesystem::file_size("poc.txt") == 3 && unlink("poc.txt") == 0);
}
static void pipes()
{
	int p[2]; char b[8];
	EXPECT(pipe2(p, O_NONBLOCK) == 0);
	EXPECT(read(p[0], b, 1) == -1 && errno == EAGAIN);
	EXPECT(fcntl(p[0], F_SETFL, fcntl(p[0], F_GETFL) & ~O_NONBLOCK) == 0 && !(fcntl(p[0], F_GETFL) & O_NONBLOCK));
	std::thread t([&] { sleep_ms(50); (void)!write(p[1], "hi", 2); });
	EXPECT(read(p[0], b, sizeof(b)) == 2);
	t.join();
	EXPECT(close(p[1]) == 0 && read(p[0], b, 1) == 0);
	EXPECT(close(p[0]) == 0);
}
static int udp(sockaddr_in &a, int type = SOCK_DGRAM)
{
	int s = socket(AF_INET, type, 0);
	memset(&a, 0, sizeof(a)); a.sin_family = AF_INET; a.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
	EXPECT(bind(s, (sockaddr *)&a, sizeof(a)) == 0);
	socklen_t l = sizeof(a);
	EXPECT(getsockname(s, (sockaddr *)&a, &l) == 0 && l == sizeof(a));
	return s;
}
static void sockets()
{
	sockaddr_in a, c; char b[16];
	int s = udp(a), k = udp(c);
	EXPECT(s >= 3 && s < 64 && k == s + 1);                    // small numbers, lowest first
	EXPECT(sendto(k, "0123456789", 10, 0, (sockaddr *)&a, sizeof(a)) == 10);
	pollfd f{s, POLLIN, 0};
	EXPECT(poll(&f, 1, 1000) == 1 && f.revents == POLLIN);
	EXPECT(recv(s, b, 4, MSG_PEEK) == 4 && recv(s, b, 4, 0) == 4); // the excess is dropped, not an error
	EXPECT(recv(s, b, 4, MSG_DONTWAIT) == -1 && errno == EAGAIN);
	timeval tv{0, 50000};
	EXPECT(setsockopt(s, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof(tv)) == 0);
	double t0 = now_ms();
	EXPECT(recv(s, b, 1, 0) == -1 && errno == EAGAIN);
	EXPECT(now_ms() - t0 >= 49 && now_ms() - t0 < 250);
	// the MAVLink start-up case: the ground station's port is still closed
	sockaddr_in gone; int g = udp(gone); EXPECT(close(g) == 0);
	EXPECT(sendto(s, "hb", 2, 0, (sockaddr *)&gone, sizeof(gone)) == 2);
	f.revents = 0;
	EXPECT(poll(&f, 1, 100) == 0 && f.revents == 0);
	EXPECT(sendto(k, "ok", 2, 0, (sockaddr *)&a, sizeof(a)) == 2);
	EXPECT(read(s, b, sizeof(b)) == 2);                        // read() works on a socket
	int d = dup(s);
	EXPECT(d >= 0 && close(s) == 0);
	EXPECT(sendto(k, "dup", 3, 0, (sockaddr *)&a, sizeof(a)) == 3 && recv(d, b, sizeof(b), 0) == 3);
	EXPECT(close(d) == 0);
	int again = socket(AF_INET, SOCK_DGRAM | SOCK_NONBLOCK, 0);
	EXPECT(bind(again, (sockaddr *)&a, sizeof(a)) == 0);       // close() really closed the port
	EXPECT(recv(again, b, 1, 0) == -1 && errno == EAGAIN);
	int p[2]; EXPECT(pipe(p) == 0);
	pollfd mix[4] = {{-1, POLLIN, 7}, {again, POLLIN, 0}, {p[0], POLLIN, 0}, {4000, POLLIN, 0}};
	EXPECT(poll(mix, 4, 0) == 1 && mix[0].revents == 0 && mix[3].revents == POLLNVAL);
	std::thread w([&] { sleep_ms(30); (void)!write(p[1], "x", 1); });
	EXPECT(poll(mix, 3, 2000) == 1 && mix[2].revents == POLLIN);
	w.join();
	close(again); close(k); close(p[0]); close(p[1]);
	EXPECT(recv(again, b, 1, 0) == -1 && errno == EBADF);
	int early = 0;
	EXPECT(pipe(p) == 0);

	for (int i = 0; i < 40; i++) { pollfd q{p[0], POLLIN, 0}; double t = now_ms(); poll(&q, 1, 10); early += now_ms() - t < 10; }

	EXPECT(early == 0);
	close(p[0]); close(p[1]);
	EXPECT(third_party_uses_winsock() == 0);
}
static void threads()
{
	// C++ and pthread synchronisation in one program: std::mutex is pthread_mutex_t on MinGW
	std::mutex m; std::condition_variable cv; int turn = 0; long sum = 0;
	std::vector<std::thread> v;

	for (int i = 0; i < 8; i++) { v.emplace_back([&, i] { for (int n = 0; n < 20000; n++) { std::lock_guard<std::mutex> l(m); sum += i; } }); }

	for (auto &t : v) { t.join(); }

	EXPECT(sum == 28L * 20000);
	std::thread pong([&] { for (int n = 0; n < 5000; n++) { std::unique_lock<std::mutex> l(m); cv.wait(l, [&] { return turn == 1; }); turn = 0; cv.notify_one(); } });

	for (int n = 0; n < 5000; n++) { std::unique_lock<std::mutex> l(m); cv.wait(l, [&] { return turn == 0; }); turn = 1; cv.notify_one(); }

	pong.join();
	std::unique_lock<std::mutex> l(m);
	double t0 = now_ms();
	EXPECT(cv.wait_for(l, std::chrono::milliseconds(20), [] { return false; }) == false && now_ms() - t0 >= 19.9);
	static std::once_flag once; int calls = 0;
	std::call_once(once, [&] { calls++; }); std::call_once(once, [&] { calls++; });
	EXPECT(calls == 1);
	// pthread's own rules
	pthread_mutexattr_t a; pthread_mutex_t r, e, n = PTHREAD_MUTEX_INITIALIZER;
	pthread_mutexattr_init(&a); EXPECT(pthread_mutexattr_settype(&a, 99) == EINVAL);
	pthread_mutexattr_settype(&a, PTHREAD_MUTEX_RECURSIVE); pthread_mutex_init(&r, &a);
	EXPECT(!pthread_mutex_lock(&r) && !pthread_mutex_lock(&r) && !pthread_mutex_unlock(&r));
	std::thread([&] { EXPECT(pthread_mutex_trylock(&r) == EBUSY && pthread_mutex_unlock(&r) == EPERM); }).join();
	EXPECT(!pthread_mutex_unlock(&r));
	pthread_mutexattr_settype(&a, PTHREAD_MUTEX_ERRORCHECK); pthread_mutex_init(&e, &a);
	EXPECT(!pthread_mutex_lock(&e) && pthread_mutex_lock(&e) == EDEADLK && !pthread_mutex_unlock(&e) && pthread_mutex_unlock(&e) == EPERM);
	EXPECT(!pthread_mutex_lock(&n) && pthread_mutex_trylock(&n) == EBUSY && !pthread_mutex_unlock(&n));
	// px4_sem.cpp waits on CLOCK_MONOTONIC
	pthread_condattr_t ca; pthread_cond_t c; pthread_condattr_init(&ca); EXPECT(!pthread_condattr_setclock(&ca, CLOCK_MONOTONIC));
	pthread_cond_init(&c, &ca); timespec t; clock_gettime(CLOCK_MONOTONIC, &t); t.tv_nsec += 30000000;

	if (t.tv_nsec >= 1000000000) { t.tv_sec++; t.tv_nsec -= 1000000000; }

	t0 = now_ms(); pthread_mutex_lock(&n); int rc = 0;

	while (rc == 0) { rc = pthread_cond_timedwait(&c, &n, &t); }

	double waited = now_ms() - t0; pthread_mutex_unlock(&n);
	EXPECT(rc == ETIMEDOUT && waited > 28 && waited < 200);
	pthread_t th; void *res = nullptr;
	pthread_create(&th, nullptr, [](void *x) -> void * { return (char *)x + 1; }, (void *)0x123456789abcLL);
	EXPECT(!pthread_join(th, &res) && res == (void *)0x123456789abdLL);
}
int main()
{
	names(); files(); pipes(); sockets(); threads();
	printf("%d checks, %d failures\n", checks, failures);
	return failures != 0;
}
