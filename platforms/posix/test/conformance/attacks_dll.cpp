// A DLL that contains the layer. Its threads are busy when the process ends, and its static objects use locks then
#include <pthread.h>
#include <semaphore.h>
#include <signal.h>
#include <time.h>
#include <unistd.h>
#include <atomic>
#include <condition_variable>
#include <mutex>
#include <cstdlib>
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
static pthread_mutex_t m[4] = {PTHREAD_MUTEX_INITIALIZER, PTHREAD_MUTEX_INITIALIZER, PTHREAD_MUTEX_INITIALIZER, PTHREAD_MUTEX_INITIALIZER};
static pthread_cond_t c = PTHREAD_COND_INITIALIZER;
static SRWLOCK orphan = SRWLOCK_INIT; static pthread_mutex_t orphan_mutex = PTHREAD_MUTEX_INITIALIZER; static int wants_orphan = 0;
struct AtDetach { std::mutex own; ~AtDetach() { if (wants_orphan == 1) { AcquireSRWLockExclusive(&orphan); } if (wants_orphan == 2) { pthread_mutex_lock(&orphan_mutex); } { std::lock_guard<std::mutex> g(own); } pthread_mutex_trylock(&m[0]); pthread_cond_broadcast(&c); timespec t = {0, 1000000}; nanosleep(&t, nullptr); } };
static AtDetach object;
#ifdef _MSC_VER
#pragma warning(disable: 4702)
#endif
extern "C" __declspec(dllexport) void start()
{
	for (int i = 0; i < 12; i++) { pthread_t t; pthread_create(&t, nullptr, [](void *) -> void * { for (unsigned k = 0;; k++) { pthread_mutex_lock(&m[k % 4]); if (k % 16 == 0) { timespec d; clock_gettime(CLOCK_REALTIME, &d); pthread_cond_timedwait(&c, &m[k % 4], &d); } else { pthread_cond_broadcast(&c); } pthread_mutex_unlock(&m[k % 4]); } }, nullptr); }
	usleep(20000);
}
// A thread takes a lock and keeps it. What happens to a destructor that wants it, too?
extern "C" __declspec(dllexport) void keep_lock(int which)
{
	wants_orphan = which; static sem_t taken; sem_init(&taken, 0, 0); pthread_t t;
	pthread_create(&t, nullptr, [](void *) -> void * { AcquireSRWLockExclusive(&orphan); pthread_mutex_lock(&orphan_mutex); sem_post(&taken); for (;;) { sleep(1000); } }, nullptr); sem_wait(&taken);
}

// Everything that leaves something in the process, then a clean end, so that the host can unload the DLL
struct Local { int *count; ~Local() { if (count) { ++*count; } } };
static thread_local Local local; static pthread_key_t key; static int destroyed; static const int has_key = pthread_key_create(&key, [](void *) { destroyed++; }); static std::atomic<int> expirations{0};
extern "C" __declspec(dllexport) void touch() { local.count = &destroyed; pthread_setspecific(key, &key); pthread_self(); } // from a thread of the host
extern "C" __declspec(dllexport) int work()
{
	if (has_key != 0) { return -1; } touch();
	timer_t timer; sigevent event {}; event.sigev_notify = SIGEV_THREAD; event.sigev_notify_function = [](sigval) { expirations++; }; timer_create(CLOCK_MONOTONIC, &event, &timer); const itimerspec every {{0, 2000000}, {0, 2000000}}; timer_settime(timer, 0, &every, nullptr);
	pthread_t joinable[4];
	for (int i = 0; i < 8; i++) { pthread_t t; pthread_attr_t a; pthread_attr_init(&a); if (i % 2) { pthread_attr_setdetachstate(&a, PTHREAD_CREATE_DETACHED); }
		pthread_create(&t, &a, [](void *n) -> void * { const std::mutex unused; (void)unused; touch(); for (int k = 0; k < 20; k++) { pthread_mutex_lock(&m[0]); timespec d; clock_gettime(CLOCK_REALTIME, &d); d.tv_nsec += 300000; if (d.tv_nsec >= 1000000000) { d.tv_nsec -= 1000000000; d.tv_sec++; } pthread_cond_timedwait(&c, &m[0], &d); pthread_mutex_unlock(&m[0]); } if (n) { px4_posix_end_thread(); } return n; }, i % 4 ? &key : nullptr);
		if (i % 2 == 0) { joinable[i / 2] = t; } }
	for (pthread_t t : joinable) { pthread_join(t, nullptr); } timer_delete(timer);
	for (int i = 0; i < 5000 && px4_posix_get_threads(nullptr, 0) > 0; i++) { usleep(1000); }
	pthread_t left[1]; const int n = px4_posix_get_threads(left, 1); px4_posix_release_threads(); return n ? -n : expirations.load();
}
