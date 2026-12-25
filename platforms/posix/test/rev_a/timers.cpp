// Timers at the limits. Usage: timers
#include <pthread.h>
#include <errno.h>
#include <signal.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <atomic>
static std::atomic<long> n{0};
static void run(const char *name, itimerspec v, int seconds, long least, long most)
{
	timer_t id; sigevent e {}; e.sigev_notify = SIGEV_SIGNAL; e.sigev_signo = SIGUSR1; n = 0;
	struct sigaction a {}; a.sa_handler = [](int) { n++; }; sigaction(SIGUSR1, &a, nullptr);
	timer_create(CLOCK_MONOTONIC, &e, &id); if (timer_settime(id, 0, &v, nullptr) != 0) { printf("%-34s timer_settime: %s\n", name, strerror(errno)); timer_delete(id); return; }
	timespec t0, t1, c0, c1; clock_gettime(CLOCK_MONOTONIC, &t0); clock_gettime(CLOCK_PROCESS_CPUTIME_ID, &c0); do { usleep(20000); clock_gettime(CLOCK_MONOTONIC, &t1); } while (t1.tv_sec - t0.tv_sec < seconds); clock_gettime(CLOCK_PROCESS_CPUTIME_ID, &c1); const long got = n; itimerspec left; timer_gettime(id, &left); timer_delete(id);
	printf("%-34s %8ld signals in %d s, processor %.2f s, next in %lld s %s\n", name, got, seconds, (c1.tv_sec - c0.tv_sec) + (c1.tv_nsec - c0.tv_nsec) * 1e-9, static_cast<long long>(left.it_value.tv_sec), got >= least && got <= most ? "ok" : "WRONG"); fflush(stdout);
}
int main()
{
	run("first after 0.1 s, then never", {{0, 0}, {0, 100000000}}, 2, 1, 1);
	run("then every 292 years", {{INT64_MAX / 1000000000, 0}, {0, 100000000}}, 2, 1, 1);
	run("then every 300 years", {{9500000000, 0}, {0, 100000000}}, 2, 1, 1);
	run("then every INT64_MAX seconds", {{INT64_MAX, 999999999}, {0, 100000000}}, 2, 1, 1);
	run("every 100 us", {{0, 100000}, {0, 100000}}, 2, 100, 20001);
	run("every 1 ns", {{0, 1}, {0, 1}}, 2, 100, 100000000);
	return 0;
}
