// Stress for each primitive with plain data under its protection: a missing release or acquire in the layer shows as
// a data race between two threads that hold the same lock. Usage: stress SECONDS THREADS
#ifndef STRESS_SECONDS
#define STRESS_SECONDS 5
#endif
#include <pthread.h>
#include <semaphore.h>
#include <time.h>
#include <atomic>
#include <cerrno>
#include <cstdio>
#include <cstdlib>
#include <functional>
#include <random>
#include <string>
#include <vector>
struct Real; Real *start(std::function<void()> f); void join(Real *r); // real threads, in threads.cpp
void *thread_record(); void interrupt(void *record); void still_alive(); // for a watchdog
static std::atomic<bool> stop; static std::atomic<long> failures{0};
static double now() { struct timespec t; clock_gettime(CLOCK_MONOTONIC, &t); return t.tv_sec + t.tv_nsec * 1e-9; }
static struct timespec in_us(long us) { struct timespec t; clock_gettime(CLOCK_MONOTONIC, &t); t.tv_nsec += us * 1000; t.tv_sec += t.tv_nsec / 1000000000; t.tv_nsec %= 1000000000; return t; }
#define CHECK(c) do { if (!(c)) { if (failures++ < 10) { printf("FAILED line %d: %s\n", __LINE__, #c); } } } while (0)
static void run(const char *name, double seconds, int threads, std::function<long(int, std::minstd_rand &)> body)
{
	stop = false; std::atomic<long> n{0}; std::vector<Real *> t; const double t0 = now(); std::vector<std::atomic<void *>> records(static_cast<size_t>(threads));
	for (int i = 0; i < threads; i++) { t.push_back(start([&, i] { records[static_cast<size_t>(i)] = thread_record(); std::minstd_rand r(static_cast<unsigned>(i + 1)); long k = 0; while (!stop) { k += body(i, r); } n += k; })); }
	std::minstd_rand r(99);
	while (now() - t0 < seconds) { struct timespec p = {0, 200000}; nanosleep(&p, nullptr); if (void *record = records[r() % records.size()]) { interrupt(record); } } // signals at any time
	stop = true; for (auto *x : t) { join(x); }
	printf("%-28s %10ld operations by %d threads, %ld failures\n", name, n.load(), threads, failures.load()); fflush(stdout);
}
int main(int argc, char **argv)
{
	const double s = argc > 1 ? atof(argv[1]) : STRESS_SECONDS; const int threads = argc > 2 ? atoi(argv[2]) : 16;
	{
		static pthread_mutex_t m[2] = {PTHREAD_MUTEX_INITIALIZER, PTHREAD_RECURSIVE_MUTEX_INITIALIZER}; static long value[2];
		run("mutex", s, threads, [](int, std::minstd_rand &r) -> long { const int k = r() % 2; int e; if (r() % 4 == 0) { const struct timespec t = in_us(r() % 100); e = pthread_mutex_clocklock(&m[k], CLOCK_MONOTONIC, &t); } else if (r() % 4 == 0) { e = pthread_mutex_trylock(&m[k]); } else { e = pthread_mutex_lock(&m[k]); } if (e) { CHECK(e == ETIMEDOUT || e == EBUSY); return 0; } if (k && r() % 2) { CHECK(pthread_mutex_lock(&m[1]) == 0); value[k]++; CHECK(pthread_mutex_unlock(&m[1]) == 0); } value[k]++; CHECK(pthread_mutex_unlock(&m[k]) == 0); return 1; });
	}
	{
		struct Object { pthread_mutex_t m = PTHREAD_MUTEX_INITIALIZER; int users; long data; }; static std::atomic<Object *> shared[8];
		run("mutex, freed by last user", s, threads, [](int, std::minstd_rand &r) -> long { auto release = [](Object *o) { pthread_mutex_lock(&o->m); o->data++; const bool last = --o->users == 0; pthread_mutex_unlock(&o->m); if (last) { CHECK(pthread_mutex_destroy(&o->m) == 0); delete o; } }; auto &slot = shared[r() % 8]; if (Object *o = slot.exchange(nullptr)) { release(o); return 1; } Object *o = new Object; o->users = 2; o->data = 0; Object *none = nullptr; if (!slot.compare_exchange_strong(none, o)) { delete o; return 0; } release(o); return 1; });
		for (auto &x : shared) { delete x.exchange(nullptr); }
	}
	{
		static pthread_mutex_t m = PTHREAD_MUTEX_INITIALIZER; static pthread_cond_t filled = PTHREAD_COND_INITIALIZER, emptied = PTHREAD_COND_INITIALIZER; static int queue[8], n; static long in, out;
		run("condition variable", s, threads, [](int i, std::minstd_rand &r) -> long { pthread_mutex_lock(&m); long done = 0; if (i % 2) { while (n == 8 && !stop) { const struct timespec t = in_us(500); pthread_cond_clockwait(&emptied, &m, CLOCK_MONOTONIC, &t); } if (n < 8) { queue[n++] = 1; in++; done = 1; r() % 2 ? pthread_cond_signal(&filled) : pthread_cond_broadcast(&filled); } } else { while (n == 0 && !stop) { const struct timespec t = in_us(static_cast<long>(r() % 500)); const int e = pthread_cond_clockwait(&filled, &m, CLOCK_MONOTONIC, &t); CHECK(e == 0 || e == ETIMEDOUT); } if (n > 0) { out += queue[--n]; done = 1; pthread_cond_signal(&emptied); } } pthread_mutex_unlock(&m); return done; });
		CHECK(in == out + n);
	}
	{
		static sem_t items, room; sem_init(&items, 0, 0); sem_init(&room, 0, 4); static std::atomic<long> posted{0}, taken{0};
		run("semaphore", s, threads, [](int i, std::minstd_rand &r) -> long { sem_t *from = i % 2 ? &room : &items, *to = i % 2 ? &items : &room; const struct timespec t = in_us(static_cast<long>(r() % 300)); if (sem_clockwait(from, CLOCK_MONOTONIC, &t) != 0) { CHECK(errno == ETIMEDOUT || errno == EINTR); return 0; } i % 2 ? posted++ : taken++; CHECK(sem_post(to) == 0); return 1; });
		int a, b; sem_getvalue(&items, &a); sem_getvalue(&room, &b); CHECK(a + b == 4); CHECK(posted - taken == a);
	}
	{
		static sem_t lock; static long value; sem_init(&lock, 0, 1);
		run("semaphore as a lock", s, threads, [](int, std::minstd_rand &) -> long { if (sem_wait(&lock) != 0) { CHECK(errno == EINTR); return 0; } value++; CHECK(sem_post(&lock) == 0); return 1; });
	}
	{
		run("semaphore, freed after wait", s, threads, [](int, std::minstd_rand &) -> long { struct Answer { sem_t s; long data = 0; }; Answer *a = new Answer; sem_init(&a->s, 0, 0); static std::atomic<Answer *> mail[4]; auto &slot = mail[reinterpret_cast<uintptr_t>(a) / 64 % 4]; Answer *none = nullptr; if (!slot.compare_exchange_strong(none, a)) { if (Answer *other = slot.exchange(nullptr)) { other->data = 1; CHECK(sem_post(&other->s) == 0); } delete a; return 0; } for (;;) { const struct timespec t = in_us(200); if (sem_clockwait(&a->s, CLOCK_MONOTONIC, &t) == 0) { CHECK(a->data == 1); break; } Answer *mine = a; if (slot.compare_exchange_strong(mine, nullptr)) { break; } } CHECK(sem_destroy(&a->s) == 0); delete a; return 1; });
	}
	{
		static pthread_rwlock_t l = PTHREAD_RWLOCK_INITIALIZER; static long a, b;
		run("read-write lock", s, threads, [](int, std::minstd_rand &r) -> long { const bool writer = r() % 4 == 0; int e; if (r() % 3 == 0) { const struct timespec t = in_us(r() % 200); e = writer ? pthread_rwlock_clockwrlock(&l, CLOCK_MONOTONIC, &t) : pthread_rwlock_clockrdlock(&l, CLOCK_MONOTONIC, &t); } else { e = writer ? pthread_rwlock_wrlock(&l) : pthread_rwlock_rdlock(&l); } if (e) { CHECK(e == ETIMEDOUT); return 0; } if (writer) { a++; b++; } else { CHECK(a == b); } CHECK(pthread_rwlock_unlock(&l) == 0); return 1; });
	}
	{
		static pthread_barrier_t b; pthread_barrier_init(&b, nullptr, 4); static long data[4]; static std::atomic<long> serial{0}, passed{0};
		stop = false; std::vector<Real *> t; const double t0 = now(); static std::atomic<bool> last{false}; // all four stop in the same round
		for (int i = 0; i < 4; i++) { t.push_back(start([i] { for (;;) { data[i]++; const int e = pthread_barrier_wait(&b); serial += e != 0; for (long d : data) { CHECK(d == data[i]); } passed++; if (e != 0) { last = stop.load(); } pthread_barrier_wait(&b); if (last) { return; } } })); }
		while (now() - t0 < s) { struct timespec p = {0, 1000000}; nanosleep(&p, nullptr); still_alive(); } stop = true; for (auto *x : t) { join(x); } CHECK(passed == serial * 4); printf("%-28s %10ld rounds by 4 threads, %ld failures\n", "barrier", serial.load(), failures.load());
	}
	{
		struct Once { pthread_once_t once = PTHREAD_ONCE_INIT; long value = 0; }; static Once *current_once; static long rounds; static pthread_barrier_t b; pthread_barrier_init(&b, nullptr, static_cast<unsigned>(threads)); stop = false; std::vector<Real *> t; const double t0 = now(); static std::atomic<bool> last{false}; current_once = new Once;
		for (int i = 0; i < threads; i++) { t.push_back(start([] { for (;;) { pthread_barrier_wait(&b); pthread_once(&current_once->once, [] { current_once->value++; }); CHECK(current_once->value == 1); if (pthread_barrier_wait(&b) != 0) { delete current_once; current_once = new Once; rounds++; last = stop.load(); } pthread_barrier_wait(&b); if (last) { return; } } })); }
		while (now() - t0 < s) { struct timespec p = {0, 1000000}; nanosleep(&p, nullptr); still_alive(); } stop = true; for (auto *x : t) { join(x); } delete current_once; printf("%-28s %10ld rounds by %d threads, %ld failures\n", "once", rounds, threads, failures.load());
	}
	return failures != 0;
}
