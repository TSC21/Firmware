// sendcost: what does the question for Wine cost a send() on Windows? With the layer
#include <arpa/inet.h>
#include <netinet/in.h>
#include <stdio.h>
#include <sys/socket.h>
#include <time.h>
#include <unistd.h>
#include <thread>
namespace px4_posix { bool is_wine(); }
static double now() { timespec t; clock_gettime(CLOCK_MONOTONIC, &t); return static_cast<double>(t.tv_sec) * 1e9 + static_cast<double>(t.tv_nsec); }
int main()
{
	volatile int yes = 0; const long calls = 200000000; double t = now();
	for (long i = 0; i < calls; i++) { if (px4_posix::is_wine()) { yes = yes + 1; } }
	printf("is_wine(): %.2f ns for each call, it is %d\n", (now() - t) / static_cast<double>(calls), yes != 0);
	const int l = socket(AF_INET, SOCK_STREAM, 0); sockaddr_in a{}; a.sin_family = AF_INET; a.sin_addr.s_addr = htonl(INADDR_LOOPBACK); socklen_t n = sizeof(a);
	bind(l, reinterpret_cast<sockaddr *>(&a), sizeof(a)); listen(l, 1); getsockname(l, reinterpret_cast<sockaddr *>(&a), &n);
	const int c = socket(AF_INET, SOCK_STREAM, 0); connect(c, reinterpret_cast<sockaddr *>(&a), sizeof(a)); const int s = accept(l, nullptr, nullptr);
	std::thread reader([&] { static char b[1 << 16]; while (read(s, b, sizeof(b)) > 0) {} });
	char data[280] {}; const int sends = 200000;
	for (int round = 0; round < 5; round++) { t = now(); for (int i = 0; i < sends; i++) { if (write(c, data, sizeof(data)) != sizeof(data)) { printf("short\n"); } } printf("write() of 280 bytes on TCP: %.0f ns\n", (now() - t) / sends); }
	shutdown(c, SHUT_WR); reader.join(); close(c); close(s); close(l); return 0;
}
