// Why does a high-resolution timer that is set to the past sometimes expire at once and sometimes after half a millisecond?
// First plain Windows: the waiter has armed the timer before or not, and it has waited for a certain time. Then the same two
// functions of the layer as in measure.cpp, each after both times
#include <pthread.h>
#include <signal.h>
#include <time.h>
#include <windows.h>
#include <stdio.h>
#include <algorithm>
#include <atomic>
#include <vector>
#ifndef CREATE_WAITABLE_TIMER_HIGH_RESOLUTION
#define CREATE_WAITABLE_TIMER_HIGH_RESOLUTION 2
#endif
static LARGE_INTEGER f; static double us(LONGLONG t) { return static_cast<double>(t) * 1e6 / static_cast<double>(f.QuadPart); } static LONGLONG ticks() { LARGE_INTEGER c; QueryPerformanceCounter(&c); return c.QuadPart; }
static void spin(double time) { const LONGLONG t0 = ticks(); while (us(ticks() - t0) < time) {} }
static HANDLE high; static std::atomic<int> waiting{0}; static std::atomic<LONGLONG> sent{0}; static LONGLONG armed_for = 0; static int rounds = 300; static std::vector<double> took;
static void print(const char *name, double time) { std::sort(took.begin(), took.end()); printf("%-44s after %6.0f us: p5 %7.1f  p25 %7.1f  p50 %7.1f  p75 %7.1f  p95 %7.1f us\n", name, time, took[took.size() / 20], took[took.size() / 4], took[took.size() / 2], took[took.size() * 3 / 4], took[took.size() * 19 / 20]); fflush(stdout); }
static DWORD WINAPI waiter(void *) { for (int i = 1; i <= rounds; i++) { if (armed_for) { LARGE_INTEGER due; due.QuadPart = -armed_for * 10; SetWaitableTimer(high, &due, 0, nullptr, nullptr, FALSE); } waiting = i; WaitForSingleObject(high, INFINITE); took.push_back(us(ticks() - sent)); } return 0; }
static void on_signal(int) {}
static timespec in_10_s() { timespec t; clock_gettime(CLOCK_MONOTONIC, &t); t.tv_sec += 10; return t; }
static pthread_mutex_t m = PTHREAD_MUTEX_INITIALIZER; static pthread_cond_t c;
int main()
{
	QueryPerformanceFrequency(&f); high = CreateWaitableTimerExW(nullptr, nullptr, CREATE_WAITABLE_TIMER_HIGH_RESOLUTION, TIMER_ALL_ACCESS);
	typedef LONG(WINAPI *Version)(OSVERSIONINFOW *); OSVERSIONINFOW v {}; v.dwOSVersionInfoSize = sizeof(v); reinterpret_cast<Version>(reinterpret_cast<void *>(GetProcAddress(GetModuleHandleA("ntdll.dll"), "RtlGetVersion")))(&v); printf("Windows %lu.%lu.%lu\n", v.dwMajorVersion, v.dwMinorVersion, v.dwBuildNumber);
	const LARGE_INTEGER past {};
	for (const LONGLONG armed : {0LL, 1000000LL, 10000000LL}) {
		for (const double time : {20., 100., 200., 300., 400., 600., 1000., 3000.}) {
			armed_for = armed; waiting = 0; took.clear(); CancelWaitableTimer(high); HANDLE t = CreateThread(nullptr, 0, waiter, nullptr, 0, nullptr);
			for (int i = 1; i <= rounds; i++) { while (waiting != i) { SwitchToThread(); } spin(time); sent = ticks(); SetWaitableTimer(high, &past, 0, nullptr, nullptr, FALSE); }
			WaitForSingleObject(t, INFINITE); CloseHandle(t); print(armed == 0 ? "timer not armed before" : armed == 1000000 ? "timer armed for 1 s" : "timer armed for 10 s", time);
		}
	}
	pthread_condattr_t a; pthread_condattr_init(&a); pthread_condattr_setclock(&a, CLOCK_MONOTONIC); pthread_cond_init(&c, &a); signal(SIGCONT, on_signal);
	for (int turn = 0; turn < 2; turn++) {
		for (const double time : {200., 300., 1000.}) {
			for (int way = 0; way < 3; way++) {
				static int which; which = way; waiting = 0; took.clear(); pthread_t t;
				pthread_create(&t, nullptr, [](void *) -> void * { for (int i = 1; i <= rounds; i++) { const timespec at = in_10_s(), length = {10, 0}; if (which == 0) { pthread_mutex_lock(&m); waiting = i; pthread_cond_timedwait(&c, &m, &at); took.push_back(us(ticks() - sent)); pthread_mutex_unlock(&m); } else { waiting = i; which == 1 ? nanosleep(&length, nullptr) : clock_nanosleep(CLOCK_MONOTONIC, TIMER_ABSTIME, &at, nullptr); took.push_back(us(ticks() - sent)); } } return nullptr; }, nullptr);
				for (int i = 1; i <= rounds; i++) { while (waiting != i) { SwitchToThread(); } spin(time); if (way == 0) { pthread_mutex_lock(&m); sent = ticks(); pthread_mutex_unlock(&m); pthread_cond_signal(&c); } else { sent = ticks(); pthread_kill(t, SIGCONT); } }
				pthread_join(t, nullptr); print(way == 0 ? "layer: signal, pthread_cond_timedwait()" : way == 1 ? "layer: pthread_kill(), nanosleep()" : "layer: pthread_kill(), clock_nanosleep()", time);
			}
		}
	}
	return 0;
}
