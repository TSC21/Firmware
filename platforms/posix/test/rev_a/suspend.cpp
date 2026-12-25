// The computer sleeps for an hour: QueryPerformanceCounter() counts that time, a relative waitable timer does not (both as
// documented by Microsoft). This program adds the hour to the counter itself while a thread waits
#include <pthread.h>
#include <semaphore.h>
#include <errno.h>
#include <stdio.h>
#include <time.h>
#include <atomic>
#include <windows.h>
static std::atomic<long long> slept{0};
typedef BOOL(WINAPI *Counter)(LARGE_INTEGER *);
static Counter real = reinterpret_cast<Counter>(reinterpret_cast<void *>(GetProcAddress(GetModuleHandleA("kernel32.dll"), "QueryPerformanceCounter")));
static BOOL WINAPI counter(LARGE_INTEGER *value) { if (!real) { real = reinterpret_cast<Counter>(reinterpret_cast<void *>(GetProcAddress(GetModuleHandleA("kernel32.dll"), "QueryPerformanceCounter"))); } const BOOL ok = real(value); value->QuadPart += slept; return ok; }
extern "C" { extern const Counter __imp_QueryPerformanceCounter; const Counter __imp_QueryPerformanceCounter = counter; }
static double wall() { return static_cast<double>(GetTickCount64()) / 1000; }
static void *sleeper(void *) { const double t0 = wall(); timespec t = {4, 0}; nanosleep(&t, nullptr); const double took = wall() - t0; printf("nanosleep(4 s) returned %.1f s after its start\n", took); return reinterpret_cast<void *>(took > 2.5 ? 1 : 0); }
static void *waiter(void *) { const double t0 = wall(); static sem_t s; sem_init(&s, 0, 0); timespec t; clock_gettime(CLOCK_MONOTONIC, &t); t.tv_sec += 4; sem_clockwait(&s, CLOCK_MONOTONIC, &t); const double took = wall() - t0; printf("sem_clockwait(CLOCK_MONOTONIC, in 4 s) returned %.1f s after its start\n", took); return reinterpret_cast<void *>(took > 2.5 ? 1 : 0); }
int main()
{
	pthread_t a, b; void *late_a, *late_b; pthread_create(&a, nullptr, sleeper, nullptr); pthread_create(&b, nullptr, waiter, nullptr); Sleep(1000);
	LARGE_INTEGER f; QueryPerformanceFrequency(&f); slept = 3600 * f.QuadPart; printf("the computer was asleep for an hour: CLOCK_MONOTONIC is past both deadlines\n"); fflush(stdout);
	pthread_join(a, &late_a); pthread_join(b, &late_b); return late_a || late_b;
}
