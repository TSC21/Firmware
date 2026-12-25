// A timer whose interval ends after the end of time: does it expire a second time when somebody sets another timer?
#include <signal.h>
#include <stdint.h>
#include <stdio.h>
#include <time.h>
#include <unistd.h>
#include <atomic>
static std::atomic<int> n{0};
int main()
{
	struct sigaction a {}; a.sa_handler = [](int) { n++; }; sigaction(SIGUSR1, &a, nullptr); sigevent e {}; e.sigev_notify = SIGEV_SIGNAL; e.sigev_signo = SIGUSR1; timer_t t, other; timer_create(CLOCK_MONOTONIC, &e, &t); e.sigev_notify = SIGEV_NONE; timer_create(CLOCK_MONOTONIC, &e, &other);
	const itimerspec once_and_never_again {{INT64_MAX, 0}, {0, 10000000}}, later {{0, 0}, {1000, 0}}; timer_settime(t, 0, &once_and_never_again, nullptr); usleep(100000); const int before = n; for (int i = 0; i < 5; i++) { timer_settime(other, 0, &later, nullptr); usleep(20000); }
	printf("expired %d times, and %d times more while another timer was set\n", before, n - before); return n != 1;
}
