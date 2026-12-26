// How fast do the clocks of this C++ library run, compared with the counter of the processor?
#include <windows.h>
#include <chrono>
#include <cstdio>
#include <initializer_list>
static double counter() { LARGE_INTEGER f, c; QueryPerformanceFrequency(&f); QueryPerformanceCounter(&c); return double(c.QuadPart) / double(f.QuadPart); }
static double precise() { FILETIME t; GetSystemTimePreciseAsFileTime(&t); return double((ULONGLONG(t.dwHighDateTime) << 32 | t.dwLowDateTime) - 134000000000000000ULL) * 1e-7; }
int main()
{
	const auto s = std::chrono::steady_clock::now().time_since_epoch(), y = std::chrono::system_clock::now().time_since_epoch();
	printf("CLOCKS steady - system since their epochs: %.6f s\n", std::chrono::duration<double>(s - y).count());
	DWORD adjustment, increment; BOOL off; GetSystemTimeAdjustment(&adjustment, &increment, &off);
	printf("CLOCKS adjustment %lu of %lu, switched off %d\n", adjustment, increment, off);
	for (double length : {0.2, 0.2, 0.2, 0.2, 2.0, 2.0, 10.0}) {
		const auto s0 = std::chrono::steady_clock::now(); const double c0 = counter(), p0 = precise();
		Sleep(DWORD(length * 1000));
		const double c1 = counter(), p1 = precise(); const auto s1 = std::chrono::steady_clock::now();
		const double c = c1 - c0, d = std::chrono::duration<double>(s1 - s0).count(), p = p1 - p0;
		printf("CLOCKS %4.1f s: counter - steady_clock %+8.1f us (%+6.1f ppm), counter - system time %+8.1f us (%+6.1f ppm)\n", length, (c - d) * 1e6, (c - d) / c * 1e6, (c - p) * 1e6, (c - p) / c * 1e6);
	}
}
