// How long it takes to wake a thread that waits with a time limit. Plain Windows, nothing of the layer. The layer uses
// "timer to the past": a high-resolution timer that ring() sets to a time in the past
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <algorithm>
#include <vector>
#ifndef CREATE_WAITABLE_TIMER_HIGH_RESOLUTION
#define CREATE_WAITABLE_TIMER_HIGH_RESOLUTION 2
#endif
static LARGE_INTEGER f; static double us(LONGLONG ticks) { return ticks * 1e6 / f.QuadPart; } static LONGLONG now() { LARGE_INTEGER c; QueryPerformanceCounter(&c); return c.QuadPart; }
static HANDLE high, ordinary, event_; static volatile LONG word = 0; static volatile LONGLONG woken = 0; static volatile LONG ready = 0, stop = 0; static int way;
static DWORD WINAPI waiter(void *)
{
	const HANDLE with_event[] {event_, high};
	for (LONG round = 1; !stop; round++) {
		if (way == 3 || way == 5) { LARGE_INTEGER later; later.QuadPart = -100000000; SetWaitableTimer(high, &later, 0, nullptr, nullptr, FALSE); }
		InterlockedExchange(&ready, round);
		switch (way) { case 0: case 1: case 6: WaitForSingleObject(high, INFINITE); break; case 2: WaitForSingleObject(ordinary, INFINITE); break; case 3: WaitForMultipleObjects(2, with_event, FALSE, INFINITE); break; case 4: { LONG seen = round - 1; while (word == seen && !stop) { WaitOnAddress(&word, &seen, sizeof(seen), INFINITE); } break; } default: { LONG seen = round - 1; while (word == seen && !stop) { WaitOnAddress(&word, &seen, sizeof(seen), 10000); } break; } }
		woken = now(); InterlockedExchange(&ready, -round);
	}
	return 0;
}
static void print(const char *name, std::vector<double> v) { std::sort(v.begin(), v.end()); printf("%-58s p5 %7.1f  p50 %7.1f  p95 %7.1f  max %8.1f us\n", name, v[v.size() / 20], v[v.size() / 2], v[v.size() * 19 / 20], v.back()); fflush(stdout); }
int main()
{
	QueryPerformanceFrequency(&f); high = CreateWaitableTimerExW(nullptr, nullptr, CREATE_WAITABLE_TIMER_HIGH_RESOLUTION, TIMER_ALL_ACCESS); ordinary = CreateWaitableTimerExW(nullptr, nullptr, 0, TIMER_ALL_ACCESS); event_ = CreateEventW(nullptr, FALSE, FALSE, nullptr);
	typedef LONG(WINAPI *Version)(OSVERSIONINFOW *); OSVERSIONINFOW v {}; v.dwOSVersionInfoSize = sizeof(v); reinterpret_cast<Version>(reinterpret_cast<void *>(GetProcAddress(GetModuleHandleA("ntdll.dll"), "RtlGetVersion")))(&v); printf("Windows %lu.%lu.%lu\n", v.dwMajorVersion, v.dwMinorVersion, v.dwBuildNumber);
	const char *const names[] {"high-resolution timer to the past (the layer)", "high-resolution timer to -1", "ordinary timer to the past", "event, next to a high-resolution timer that is set", "WaitOnAddress()", "WaitOnAddress() with a limit of 10 s", "high-resolution timer to the past, waiter just woken"};
	for (way = 0; way < 7; way++) {
		word = 0; ready = 0; stop = 0; CancelWaitableTimer(high); ResetEvent(event_); HANDLE t = CreateThread(nullptr, 0, waiter, nullptr, 0, nullptr); std::vector<double> took; LARGE_INTEGER due; due.QuadPart = way == 1 ? -1 : 0;
		for (LONG round = 1; round <= 500; round++) {
			while (labs(ready) < round) { YieldProcessor(); } if (way != 6) { Sleep(1); } else { const LONGLONG t0 = now(); while (us(now() - t0) < 20) {} }
			const LONGLONG begin = now(); switch (way) { case 0: case 1: case 6: SetWaitableTimer(high, &due, 0, nullptr, nullptr, FALSE); break; case 2: SetWaitableTimer(ordinary, &due, 0, nullptr, nullptr, FALSE); break; case 3: SetEvent(event_); break; default: InterlockedExchange(&word, round); WakeByAddressSingle(const_cast<LONG *>(&word)); break; }
			if (round == 500) { stop = 1; } while (ready != -round && labs(ready) <= round) { YieldProcessor(); } took.push_back(us(woken - begin));
		}
		while (WaitForSingleObject(t, 100) != WAIT_OBJECT_0) { InterlockedIncrement(&word); WakeByAddressAll(const_cast<LONG *>(&word)); SetEvent(event_); SetWaitableTimer(high, &due, 0, nullptr, nullptr, FALSE); SetWaitableTimer(ordinary, &due, 0, nullptr, nullptr, FALSE); } CloseHandle(t); print(names[way], took);
	}
	for (int length : {100, 500, 1000, 4000}) { std::vector<double> late; for (int i = 0; i < 300; i++) { LARGE_INTEGER due; due.QuadPart = -length * 10; const LONGLONG begin = now(); SetWaitableTimer(high, &due, 0, nullptr, nullptr, FALSE); WaitForSingleObject(high, INFINITE); late.push_back(us(now() - begin) - length); } char name[80]; snprintf(name, sizeof(name), "high-resolution timer, %d us, late by", length); print(name, late); }
	return 0;
}
