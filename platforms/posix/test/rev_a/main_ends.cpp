// A signal for the process while the main thread is busy and then ends, or blocks the signal. Usage: main_ends exit|block|timer
#include <pthread.h>
#include <semaphore.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <atomic>
static std::atomic<int> handled{0};
static void handler(int) { handled++; }
static double now() { timespec t; clock_gettime(CLOCK_MONOTONIC, &t); return t.tv_sec + t.tv_nsec * 1e-9; }
static void compute(double s) { const double t0 = now(); while (now() - t0 < s) {} }
static void *other(void *mode)
{
	if (!strcmp(static_cast<char *>(mode), "block")) {
		sigset_t set; sigemptyset(&set); sigaddset(&set, SIGUSR1); timespec limit = {2, 0};
		const int n = sigtimedwait(&set, nullptr, &limit);
		printf("the thread that waits for the signal got %d\n", n); fflush(stdout); _exit(n != SIGUSR1);
	}
	for (int i = 0; i < 20; i++) { usleep(100000); }
	printf("handled %d times in 2 s\n", handled.load()); fflush(stdout);
	_exit(handled == 0);
}
static void *sender(void *) { usleep(100000); kill(getpid(), SIGUSR1); return nullptr; }
int main(int, char **argv)
{
	struct sigaction a {}; a.sa_handler = handler; sigaction(SIGUSR1, &a, nullptr);
	sigset_t set, old; sigemptyset(&set); sigaddset(&set, SIGUSR1);
	pthread_t t, s;
	pthread_sigmask(SIG_BLOCK, &set, &old);
	pthread_create(&s, nullptr, !strcmp(argv[1], "timer") ? [](void *) -> void * { return nullptr; } : sender, nullptr); // both block the signal, or only the sender
	if (strcmp(argv[1], "block")) { pthread_sigmask(SIG_SETMASK, &old, nullptr); }
	pthread_create(&t, nullptr, other, argv[1]);
	if (!strcmp(argv[1], "timer")) { timer_t id; sigevent e {}; e.sigev_notify = SIGEV_SIGNAL; e.sigev_signo = SIGUSR1; timer_create(CLOCK_MONOTONIC, &e, &id); itimerspec every {{0, 100000000}, {0, 100000000}}; timer_settime(id, 0, &every, nullptr); compute(0.25); pthread_exit(nullptr); }
	if (!strcmp(argv[1], "exit")) { compute(0.3); pthread_exit(nullptr); }
	pthread_sigmask(SIG_UNBLOCK, &set, nullptr); compute(0.3); pthread_sigmask(SIG_BLOCK, &set, nullptr); // the signal came in between
	pthread_exit(nullptr);
}
