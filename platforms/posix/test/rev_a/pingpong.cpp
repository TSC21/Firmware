// Wake-ups that must not get lost: two threads take turns with signals. Usage: pingpong [ROUNDS]
#include <errno.h>
#include <poll.h>
#include <pthread.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/select.h>
#include <time.h>
#include <unistd.h>
#include <atomic>
static std::atomic<long> progress{0}; static int rounds = 100000; static volatile sig_atomic_t came[2]; static pthread_t id[2]; static int way; static std::atomic<int> ready{0};
static void on_first(int) { came[0] = came[0] + 1; } static void on_second(int) { came[1] = came[1] + 1; }
static void wait_for_mine(int me, int until)
{
	sigset_t none; sigemptyset(&none);
	while (came[me] < until) { switch (way) { case 0: sigsuspend(&none); break; case 1: ppoll(nullptr, 0, nullptr, &none); break; case 2: { const timespec t = {5, 0}; if (pselect(0, nullptr, nullptr, nullptr, &t, &none) == 0) { printf("LOST in round %d\n", until); fflush(stdout); _exit(1); } break; } default: { sigset_t s; sigemptyset(&s); sigaddset(&s, me ? SIGUSR2 : SIGUSR1); const timespec t = {5, 0}; if (sigtimedwait(&s, nullptr, &t) < 0) { if (errno == EAGAIN) { printf("LOST in round %d\n", until); fflush(stdout); _exit(1); } } else { came[me] = came[me] + 1; } break; } } }
}
static void *play(void *p)
{
	const int me = static_cast<int>(reinterpret_cast<intptr_t>(p)); ready++; while (ready < 2) { sched_yield(); }
	for (int i = 1; i <= rounds; i++) { if (me == 0) { pthread_kill(id[1], SIGUSR2); wait_for_mine(0, i); } else { wait_for_mine(1, i); pthread_kill(id[0], SIGUSR1); } progress++; }
	return nullptr;
}
int main(int argc, char **argv)
{
	if (argc > 1) { rounds = atoi(argv[1]); }
	sigset_t both; sigemptyset(&both); sigaddset(&both, SIGUSR1); sigaddset(&both, SIGUSR2); pthread_sigmask(SIG_BLOCK, &both, nullptr); struct sigaction a {}; a.sa_handler = on_first; sigaction(SIGUSR1, &a, nullptr); a.sa_handler = on_second; sigaction(SIGUSR2, &a, nullptr);
	pthread_t dog; pthread_create(&dog, nullptr, [](void *) -> void * { for (long seen = -1;; seen = progress) { sleep(6); if (progress == seen) { printf("STUCK in way %d after %ld\n", way, seen); fflush(stdout); _exit(1); } } return nullptr; }, nullptr);
	const char *names[] {"sigsuspend()", "ppoll()", "pselect() with a limit", "sigtimedwait()"};
	for (way = 0; way < 4; way++) { came[0] = came[1] = 0; ready = 0; timespec t0, t1; clock_gettime(CLOCK_MONOTONIC, &t0); id[0] = id[1] = pthread_t{}; pthread_attr_t none; pthread_attr_init(&none); pthread_create(&id[0], &none, play, nullptr); pthread_create(&id[1], &none, play, reinterpret_cast<void *>(static_cast<intptr_t>(1))); pthread_join(id[0], nullptr); pthread_join(id[1], nullptr); clock_gettime(CLOCK_MONOTONIC, &t1); printf("%-24s %d rounds, %.1f us each\n", names[way], rounds, ((t1.tv_sec - t0.tv_sec) * 1e6 + (t1.tv_nsec - t0.tv_nsec) * 1e-3) / rounds); fflush(stdout); }
	return 0;
}
