// N threads wait in sigwaitinfo(), N signals for the process: each thread has to get one
#include <pthread.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <atomic>
static std::atomic<int> got{0}, sum{0};
static void *wait_one(void *)
{
	sigset_t set; sigemptyset(&set); sigaddset(&set, SIGRTMIN); siginfo_t info;
	if (sigwaitinfo(&set, &info) == SIGRTMIN) { got++; sum += info.si_value.sival_int; }
	return nullptr;
}
int main()
{
	sigset_t set; sigemptyset(&set); sigaddset(&set, SIGRTMIN); pthread_sigmask(SIG_BLOCK, &set, nullptr);
	const int n = 4; pthread_t t[n]; int stuck = 0, left = 0;
	for (int round = 0; round < 50; round++) {
		got = sum = 0;
		for (pthread_t &x : t) { pthread_create(&x, nullptr, wait_one, nullptr); }
		usleep(20000); // all of them wait
		for (int i = 0; i < n; i++) { sigval v; v.sival_int = 1 << i; sigqueue(getpid(), SIGRTMIN, v); }
		for (int i = 0; i < 100 && got < n; i++) { usleep(1000); }
		if (got < n) { stuck++; if (stuck == 1) { printf("round %d: %d signals for the process, %d of %d waiting threads got one after 100 ms\n", round, n, got.load(), n); } sigset_t pending; sigpending(&pending); left += sigismember(&pending, SIGRTMIN); for (pthread_t x : t) { pthread_kill(x, 0) == 0 && got < n ? (void)pthread_cancel(x) : (void)0; } }
		for (pthread_t &x : t) { pthread_join(x, nullptr); }
		timespec no {0, 0}; siginfo_t i; while (sigtimedwait(&set, &i, &no) == SIGRTMIN) {} // what is left
	}
	printf("%d of 50 rounds left a thread waiting although a signal was pending for the process, sigpending() saw it %d times\n", stuck, left);
	return stuck != 0;
}
