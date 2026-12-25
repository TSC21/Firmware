// Everything at once: threads that lock, wait, sleep, create others and send signals are cancelled at any moment and started
// again, one ends while it owns a robust mutex, timers and queued signals arrive all the time. Usage: chaos [SECONDS] [WORKERS]
#include <errno.h>
#include <pthread.h>
#include <semaphore.h>
#include <signal.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <atomic>
static std::atomic<long> failures{0}, operations{0}, cancelled{0}, abandoned{0}, handled{0}, interrupted{0}, sent{0}, received{0}, expired{0};
static std::atomic<bool> stop{false}, all_sent{false};
static std::atomic<long> progress{0};
#define CHECK(c) do { if (!(c)) { if (failures++ < 10) { printf("FAILED line %d: %s (errno %d)\n", __LINE__, #c, errno); fflush(stdout); } } } while (0)
static unsigned next(unsigned &r) { r = r * 1103515245u + 12345u; return r >> 16; }
static timespec in_us(clockid_t clock, long us) { timespec t; clock_gettime(clock, &t); t.tv_nsec += us * 1000; t.tv_sec += t.tv_nsec / 1000000000; t.tv_nsec %= 1000000000; return t; }
static void sleep_us(long us) { timespec t = {0, us * 1000}; nanosleep(&t, nullptr); }

static pthread_mutex_t normal = PTHREAD_MUTEX_INITIALIZER, recursive, checking, robust; static int inside[4]; static long value[4];
struct Guard { // as LockGuard in PX4
	pthread_mutex_t *m; int n; bool owns{false};
	Guard(pthread_mutex_t *mutex, int number, unsigned &r) : m(mutex), n(number)
	{
		int e; if (next(r) % 3 == 0) { const timespec t = in_us(CLOCK_REALTIME, next(r) % 300); e = pthread_mutex_timedlock(m, &t); } else { e = pthread_mutex_lock(m); }
		if (e == EOWNERDEAD) { inside[n] = 0; CHECK(pthread_mutex_consistent(m) == 0); e = 0; }
		CHECK(e == 0 || e == ETIMEDOUT); owns = e == 0; if (owns) { CHECK(inside[n]++ == 0); value[n]++; }
	}
	~Guard() { if (owns) { CHECK(--inside[n] == 0); CHECK(pthread_mutex_unlock(m) == 0); } }
	Guard(const Guard &) = delete;
};
static pthread_mutex_t queue_mutex = PTHREAD_MUTEX_INITIALIZER; static pthread_cond_t filled = PTHREAD_COND_INITIALIZER; static int tokens = 0;
struct Unlock { pthread_mutex_t *m; ~Unlock() { CHECK(pthread_mutex_unlock(m) == 0); } };
static sem_t units; struct Post { sem_t *s; ~Post() { CHECK(sem_post(s) == 0); } };
static pthread_rwlock_t rw = PTHREAD_RWLOCK_INITIALIZER; static long a_value = 0, b_value = 0; struct Release { ~Release() { CHECK(pthread_rwlock_unlock(&rw) == 0); } };
struct Worker { pthread_t id; std::atomic<bool> runs{false}; unsigned seed; }; static Worker workers[32]; static int count = 12;
#ifdef _WIN32 // the layer promises ESRCH for the id of a thread that has been joined, so the test uses such ids
struct Ids { static void join_later(Worker &w) { w.runs = false; } };
#else // glibc does not: no thread is joined while another one uses its id
static pthread_mutex_t ids = PTHREAD_MUTEX_INITIALIZER;
struct Ids { int old; Ids() { pthread_setcancelstate(PTHREAD_CANCEL_DISABLE, &old); pthread_mutex_lock(&ids); } ~Ids() { pthread_mutex_unlock(&ids); pthread_setcancelstate(old, &old); } static void join_later(Worker &w) { const Ids lock; w.runs = false; } };
#endif

static void one(unsigned &r)
{
	switch (next(r) % 12) {
	case 0: { Guard g(&normal, 0, r); if (g.owns && next(r) % 4 == 0) { sleep_us(next(r) % 100); } break; }
	case 1: { Guard g(&recursive, 1, r); if (g.owns) { CHECK(pthread_mutex_lock(&recursive) == 0); Unlock u{&recursive}; if (next(r) % 4 == 0) { sleep_us(next(r) % 100); } } break; }
	case 2: { Guard g(&checking, 2, r); if (g.owns) { CHECK(pthread_mutex_lock(&checking) == EDEADLK); } break; }
	case 3: { Guard g(&robust, 3, r); if (g.owns && next(r) % 64 == 0) { g.owns = false; abandoned++; pthread_exit(nullptr); } break; }
	case 4: { CHECK(pthread_mutex_lock(&queue_mutex) == 0); Unlock u{&queue_mutex}; tokens++; next(r) % 2 ? pthread_cond_signal(&filled) : pthread_cond_broadcast(&filled); break; }
	case 5: { CHECK(pthread_mutex_lock(&queue_mutex) == 0); Unlock u{&queue_mutex}; const timespec t = in_us(CLOCK_REALTIME, next(r) % 1000); int e = 0; while (tokens == 0 && e == 0) { e = pthread_cond_timedwait(&filled, &queue_mutex, &t); } CHECK(e == 0 || e == ETIMEDOUT); if (tokens > 0) { tokens--; } break; }
	case 6: { const timespec t = in_us(CLOCK_REALTIME, next(r) % 1000); if (sem_timedwait(&units, &t) == 0) { Post p{&units}; if (next(r) % 2) { sleep_us(next(r) % 200); } } else { CHECK(errno == ETIMEDOUT || errno == EINTR); interrupted += errno == EINTR; } break; }
	case 7: { CHECK(pthread_rwlock_rdlock(&rw) == 0); Release x; CHECK(a_value == b_value); if (next(r) % 8 == 0) { sleep_us(50); } break; }
	case 8: { CHECK(pthread_rwlock_wrlock(&rw) == 0); Release x; CHECK(a_value == b_value); if (next(r) % 8 == 0) { sleep_us(50); } a_value++; sched_yield(); b_value++; break; }
	case 9: { const int other = static_cast<int>(next(r)) % count; const Ids lock{}; if (workers[other].runs) { const int e = pthread_kill(workers[other].id, SIGUSR1); CHECK(e == 0 || e == ESRCH); } break; }
	case 10: { sigval v; v.sival_int = 1; int old; pthread_setcancelstate(PTHREAD_CANCEL_DISABLE, &old); if (sent - received < 20) { if (sigqueue(getpid(), SIGRTMIN, v) == 0) { sent++; } else { CHECK(errno == EAGAIN); } } pthread_setcancelstate(old, &old); break; }
	default: { int old; pthread_setcancelstate(PTHREAD_CANCEL_DISABLE, &old); pthread_t t; if (pthread_create(&t, nullptr, [](void *p) -> void * { sched_yield(); return p; }, &r) == 0) { void *p; CHECK(pthread_join(t, &p) == 0 && p == &r); } pthread_setcancelstate(old, &old); break; }
	}
	operations++; progress++;
}
static void *work(void *p) { Worker &w = *static_cast<Worker *>(p); unsigned r = w.seed; while (!stop) { one(r); pthread_testcancel(); } return nullptr; }
static void *take_signals(void *) { sigset_t set; sigemptyset(&set); sigaddset(&set, SIGRTMIN); siginfo_t i; while (!all_sent || sent > received) { const timespec t = {0, 10000000}; if (sigtimedwait(&set, &i, &t) == SIGRTMIN) { CHECK(i.si_value.sival_int == 1); received++; } else { CHECK(errno == EAGAIN || errno == EINTR); } } return nullptr; }
int main(int argc, char **argv)
{
	const int seconds = argc > 1 ? atoi(argv[1]) : 20; count = argc > 2 ? atoi(argv[2]) : 12; unsigned r = 1;
	sigset_t set; sigemptyset(&set); sigaddset(&set, SIGRTMIN); pthread_sigmask(SIG_BLOCK, &set, nullptr);
	struct sigaction a {}; a.sa_handler = [](int) { handled++; }; sigaction(SIGUSR1, &a, nullptr); a.sa_handler = [](int) { expired++; }; a.sa_flags = SA_RESTART; sigaction(SIGALRM, &a, nullptr);
	pthread_mutexattr_t m; pthread_mutexattr_init(&m); pthread_mutexattr_settype(&m, PTHREAD_MUTEX_RECURSIVE); pthread_mutex_init(&recursive, &m); pthread_mutexattr_settype(&m, PTHREAD_MUTEX_ERRORCHECK); pthread_mutex_init(&checking, &m); pthread_mutexattr_settype(&m, PTHREAD_MUTEX_NORMAL); pthread_mutexattr_setrobust(&m, PTHREAD_MUTEX_ROBUST); pthread_mutex_init(&robust, &m);
	sem_init(&units, 0, 3); pthread_t taker, dog; pthread_create(&taker, nullptr, take_signals, nullptr);
	pthread_create(&dog, nullptr, [](void *) -> void * { sigset_t all; sigfillset(&all); pthread_sigmask(SIG_BLOCK, &all, nullptr); for (long seen = -1; ; seen = progress) { for (int i = 0; i < 150; i++) { usleep(100000); if (progress != seen) { break; } } if (progress == seen) { printf("STUCK after %ld operations: inside %d %d %d %d, tokens %d, sent %ld, received %ld\n", operations.load(), inside[0], inside[1], inside[2], inside[3], tokens, sent.load(), received.load()); fflush(stdout); _exit(3); } usleep(100000); } return nullptr; }, nullptr);
	timer_t timer; timer_create(CLOCK_MONOTONIC, nullptr, &timer); const itimerspec every {{0, 700000}, {0, 700000}}; timer_settime(timer, 0, &every, nullptr);
	const auto start = [&](Worker &w) { w.seed = next(r) * 65536 + next(r); CHECK(pthread_create(&w.id, nullptr, work, &w) == 0); w.runs = true; };
	for (int i = 0; i < count; i++) { start(workers[i]); }
	timespec t0, t; clock_gettime(CLOCK_MONOTONIC, &t0); t = t0;
	while (t.tv_sec - t0.tv_sec < seconds) { sleep_us(next(r) % 1000); Worker &w = workers[next(r) % static_cast<unsigned>(count)]; if (next(r) % 8) { CHECK(pthread_cancel(w.id) == 0); } void *result; if (next(r) % 8) { Ids::join_later(w); } else { Ids::join_later(w); pthread_cancel(w.id); } CHECK(pthread_cancel(w.id) == 0); CHECK(pthread_join(w.id, &result) == 0); cancelled += result == PTHREAD_CANCELED; start(w); progress++; clock_gettime(CLOCK_MONOTONIC, &t); }
	stop = true; for (int i = 0; i < count; i++) { CHECK(pthread_join(workers[i].id, nullptr) == 0); progress++; } all_sent = true; pthread_join(taker, nullptr); timer_delete(timer);
	int n = -1; sem_getvalue(&units, &n); CHECK(n == 3); CHECK(sent == received); for (int i = 0; i < 3; i++) { CHECK(inside[i] == 0); } CHECK(a_value == b_value); CHECK(pthread_mutex_lock(&normal) == 0 && pthread_mutex_lock(&recursive) == 0 && pthread_mutex_lock(&checking) == 0); const int e = pthread_mutex_lock(&robust); CHECK(e == 0 || e == EOWNERDEAD);
	CHECK(inside[3] == (e == EOWNERDEAD)); if (e == EOWNERDEAD) { printf("the last owner of the robust mutex had ended with it\n"); } // nobody has repaired it since then
	printf("%d s, %d threads: %ld operations, %ld cancelled, %ld ended with a robust mutex, %ld handlers, %ld EINTR, %ld timer signals, %ld queued signals; %ld failures\n", seconds, count, operations.load(), cancelled.load(), abandoned.load(), handled.load(), interrupted.load(), expired.load(), sent.load(), failures.load());
	return failures != 0;
}
