// Measurements of the thread layer: sleeps, wake-ups, costs, start of a process, handles. Not a test: it ends with
// status 1 on purpose, because ctest shows the output of tests that fail only.
#include <pthread.h>
#include <semaphore.h>
#include <signal.h>
#include <time.h>
#include <unistd.h>
#ifndef NOMINMAX
#define NOMINMAX
#endif
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#include <timeapi.h>
#include <algorithm>
#include <atomic>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <functional>
#include <string>
#include <vector>
typedef long long ll;
static ll now() { timespec t; clock_gettime(CLOCK_MONOTONIC, &t); return t.tv_sec * 1000000000LL + t.tv_nsec; }
static timespec ts(ll ns) { timespec t; t.tv_sec = ns / 1000000000; t.tv_nsec = (long)(ns % 1000000000); return t; }
static ll cycles() { ULONG64 c; QueryThreadCycleTime(GetCurrentThread(), &c); return (ll)c; }
extern "C" volatile long pxw_progress; // watchdog.cpp
static void print(const char *name, std::vector<ll> v, double cpu = -1)
{
	pxw_progress = pxw_progress + 1;
	std::sort(v.begin(), v.end());
	auto p = [&](double q) { return v[(size_t)(q * (v.size() - 1))] / 1000.; };
	printf("%-46s us: p1 %8.1f p50 %8.1f p95 %8.1f p99 %8.1f max %9.1f", name, p(.01), p(.5), p(.95), p(.99), p(1));
	if (cpu >= 0) { printf("  cpu %5.1f %%", cpu); }
	printf("\n"); fflush(stdout);
}
static double cycles_per_ns()
{
	const ll t0 = now(), c0 = cycles();
	while (now() - t0 < 50000000) {}
	return (double)(cycles() - c0) / (double)(now() - t0);
}
struct Worker { std::function<void()> f; pthread_t t; Worker(std::function<void()> g) : f(g) { pthread_create(&t, nullptr, [](void *p) -> void * { (*(std::function<void()> *)p)(); return nullptr; }, &f); } void join() { pthread_join(t, nullptr); } };
static void on_signal(int) {}
int main(int argc, char **argv)
{
	if (argc > 1) { return 7; } // the child of the last measurement
	SYSTEM_INFO si; GetSystemInfo(&si);
	LARGE_INTEGER f; QueryPerformanceFrequency(&f);
	printf("%lu processors, counter %lld Hz\n", si.dwNumberOfProcessors, (ll)f.QuadPart);
	const double rate = cycles_per_ns();

	for (ll us : {100, 250, 1000, 4000, 20000}) {
		const int n = us < 1000 ? 1500 : us < 10000 ? 500 : 100;
		std::vector<ll> late; int early = 0;
		const ll t0 = now(), c0 = cycles();
		for (int i = 0; i < n; i++) { const timespec t = ts(us * 1000); const ll s = now(); nanosleep(&t, nullptr); const ll l = now() - s - us * 1000; early += l < 0; late.push_back(l); }
		char name[64]; snprintf(name, sizeof(name), "nanosleep %lld us, late (early: %d)", us, early);
		print(name, late, 100. * (double)(cycles() - c0) / rate / (double)(now() - t0));
	}
	for (ll us : {200, 800, 4000}) { // deadlines, as a simulation at 20x, 5x and 1x would sleep
		const int n = (int)(2000000 / us); ll next = now(); const ll t0 = next, c0 = cycles();
		for (int i = 0; i < n; i++) { next += us * 1000; const timespec t = ts(next); clock_nanosleep(CLOCK_MONOTONIC, TIMER_ABSTIME, &t, nullptr); }
		printf("deadlines every %4lld us: rate %.4f, cpu %.1f %%\n", us, (double)n * us * 1000 / (double)(now() - t0), 100. * (double)(cycles() - c0) / rate / (double)(now() - t0));
	}
	{
		HANDLE hi = CreateWaitableTimerExW(nullptr, nullptr, 2, TIMER_ALL_ACCESS), lo = CreateWaitableTimerExW(nullptr, nullptr, 0, TIMER_ALL_ACCESS);
		for (int mode = 0; mode < 3; mode++) { // how long an expiration "at once" takes
			std::vector<ll> v;
			for (int i = 0; i < 300; i++) { LARGE_INTEGER d; d.QuadPart = mode == 0 ? 0 : -1; const ll s = now(); SetWaitableTimer(mode == 2 ? lo : hi, &d, 0, nullptr, nullptr, FALSE); WaitForSingleObject(mode == 2 ? lo : hi, INFINITE); v.push_back(now() - s); }
			print(mode == 0 ? "timer set to the past" : mode == 1 ? "timer set to -1, high resolution" : "timer set to -1, ordinary", v);
		}
		for (int period = 0; period < 2; period++) {
			if (period) { timeBeginPeriod(1); }
			std::vector<ll> v, w; volatile LONG word = 0; LONG zero = 0;
			for (int i = 0; i < 100; i++) { const ll s = now(); WaitOnAddress(&word, &zero, 4, 1); v.push_back(now() - s - 1000000); }
			print(period ? "WaitOnAddress 1 ms, timeBeginPeriod(1), late" : "WaitOnAddress 1 ms, late", v);
			for (int i = 0; i < 300; i++) { LARGE_INTEGER d; d.QuadPart = -10000; const ll s = now(); SetWaitableTimer(hi, &d, 0, nullptr, nullptr, FALSE); WaitForSingleObject(hi, INFINITE); w.push_back(now() - s - 1000000); }
			print(period ? "high-resolution timer 1 ms, period 1, late" : "high-resolution timer 1 ms, late", w);
			if (period) { timeEndPeriod(1); }
		}
	}
	for (int timed = 0; timed < 2; timed++) { // from the signal to the return of the wait
		pthread_mutex_t m = PTHREAD_MUTEX_INITIALIZER; pthread_condattr_t a; pthread_condattr_init(&a); pthread_condattr_setclock(&a, CLOCK_MONOTONIC); pthread_cond_t c; pthread_cond_init(&c, &a);
		std::atomic<int> waiting{0}; std::atomic<ll> sent{0}; std::vector<ll> v;
		Worker w([&] { pthread_mutex_lock(&m); for (int i = 0; i < 1000; i++) { waiting = i + 1; const timespec t = ts(now() + 10000000000LL); timed ? pthread_cond_timedwait(&c, &m, &t) : pthread_cond_wait(&c, &m); v.push_back(now() - sent); } pthread_mutex_unlock(&m); });
		for (int i = 0; i < 1000; i++) { while (waiting != i + 1) { SwitchToThread(); } const ll s = now(); while (now() - s < 200000) {} pthread_mutex_lock(&m); sent = now(); pthread_mutex_unlock(&m); pthread_cond_signal(&c); }
		w.join(); print(timed ? "signal to return, pthread_cond_timedwait" : "signal to return, pthread_cond_wait", v);
	}
	{
		signal(SIGCONT, on_signal); std::atomic<int> waiting{0}; std::atomic<ll> sent{0}; std::vector<ll> v; int wrong = 0;
		Worker w([&] { for (int i = 0; i < 500; i++) { waiting = i + 1; const timespec t = ts(10000000000LL); wrong += nanosleep(&t, nullptr) != -1; v.push_back(now() - sent); } });
		for (int i = 0; i < 500; i++) { while (waiting != i + 1) { SwitchToThread(); } const ll s = now(); while (now() - s < 300000) {} sent = now(); pthread_kill(w.t, SIGCONT); }
		w.join(); printf("not interrupted: %d\n", wrong); print("pthread_kill to return of nanosleep", v);
	}
	{
		pthread_mutex_t m = PTHREAD_MUTEX_INITIALIZER; ll t0 = now(); for (int i = 0; i < 2000000; i++) { pthread_mutex_lock(&m); pthread_mutex_unlock(&m); } printf("lock and unlock, nobody else: %.1f ns\n", (now() - t0) / 2e6);
		t0 = now(); ll sum = 0; for (int i = 0; i < 2000000; i++) { sum += now(); } printf("clock_gettime(CLOCK_MONOTONIC): %.1f ns%s\n", (now() - t0) / 2e6, sum == 1 ? "!" : "");
		SRWLOCK l = SRWLOCK_INIT; t0 = now(); for (int i = 0; i < 2000000; i++) { AcquireSRWLockExclusive(&l); ReleaseSRWLockExclusive(&l); } printf("SRWLOCK for comparison: %.1f ns\n", (now() - t0) / 2e6);
		CRITICAL_SECTION cs; InitializeCriticalSection(&cs); t0 = now(); for (int i = 0; i < 2000000; i++) { EnterCriticalSection(&cs); LeaveCriticalSection(&cs); } printf("critical section for comparison: %.1f ns\n", (now() - t0) / 2e6);
		for (int threads : {2, 4, 16}) { ll n = 0; std::vector<Worker *> w; t0 = now(); for (int i = 0; i < threads; i++) { w.push_back(new Worker([&] { for (int k = 0; k < 200000; k++) { pthread_mutex_lock(&m); n++; pthread_mutex_unlock(&m); } })); } for (auto *x : w) { x->join(); } printf("%2d threads on one mutex: %.0f ns per lock\n", threads, (now() - t0) / (double)n); }
		struct S { pthread_mutex_t m = PTHREAD_MUTEX_INITIALIZER; pthread_cond_t c = PTHREAD_COND_INITIALIZER; int turn = 0; } s; auto play = [&](int me) { for (int i = 0; i < 20000; i++) { pthread_mutex_lock(&s.m); while (s.turn != me) { pthread_cond_wait(&s.c, &s.m); } s.turn = !me; pthread_cond_signal(&s.c); pthread_mutex_unlock(&s.m); } };
		t0 = now(); Worker o([&] { play(1); }); play(0); o.join(); printf("hand over with a condition variable: %.2f us\n", (now() - t0) / 4e7);
		sem_t a, b; sem_init(&a, 0, 0); sem_init(&b, 0, 0); t0 = now(); Worker q([&] { for (int i = 0; i < 20000; i++) { sem_wait(&a); sem_post(&b); } }); for (int i = 0; i < 20000; i++) { sem_post(&a); sem_wait(&b); } q.join(); printf("hand over with semaphores: %.2f us\n", (now() - t0) / 4e7);
	}
	{
		DWORD h0 = 0, h1 = 0, h2 = 0; auto churn = [](int n) { for (int i = 0; i < n; i++) { Worker w([] { usleep(50); }); w.join(); } }; churn(20);
		GetProcessHandleCount(GetCurrentProcess(), &h0); churn(1000); GetProcessHandleCount(GetCurrentProcess(), &h1);
		const ll t0 = now(); std::atomic<int> n{0}; for (int i = 0; i < 10000; i++) { Worker w([&] { n++; }); w.join(); } GetProcessHandleCount(GetCurrentProcess(), &h2);
		printf("handles: %lu, after 1000 threads that slept %lu, after 10000 short threads %lu; %.1f us per thread\n", h0, h1, h2, (now() - t0) / 1e7);
	}
	{
		char self[MAX_PATH]; GetModuleFileNameA(nullptr, self, MAX_PATH); std::string dir(self); dir = dir.substr(0, dir.find_last_of("\\/") + 1);
		for (int kind = 0; kind < 2; kind++) {
			std::vector<ll> v; DWORD code = 0;
			for (int i = 0; i < 60; i++) {
				std::string cmd = kind ? "\"" + std::string(self) + "\" child" : "\"" + dir + "nothing.exe\"";
				STARTUPINFOA st; memset(&st, 0, sizeof(st)); st.cb = sizeof(st); PROCESS_INFORMATION pi; const ll t0 = now();
				if (!CreateProcessA(nullptr, &cmd[0], nullptr, nullptr, FALSE, 0, nullptr, nullptr, &st, &pi)) { printf("cannot start %s: %lu\n", cmd.c_str(), GetLastError()); break; }
				WaitForSingleObject(pi.hProcess, INFINITE); v.push_back(now() - t0); GetExitCodeProcess(pi.hProcess, &code); CloseHandle(pi.hProcess); CloseHandle(pi.hThread);
			}
			if (!v.empty()) { print(kind ? "start and end of a process with the layer" : "start and end of an empty process", v); }
		}
	}
	return 1;
}
