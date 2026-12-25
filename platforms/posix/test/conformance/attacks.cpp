// Attacks on the thread layer that need real threads, a process that ends, or another clock. The models and the
// suite cover the races inside single primitives. Usage: attacks [NAME...]
#include <pthread.h>
#include <semaphore.h>
#include <signal.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#ifndef NOMINMAX
#define NOMINMAX
#endif
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#include <atomic>
#include <cerrno>
#include <condition_variable>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <functional>
#include <mutex>
#include <string>
#include <thread>
#include <vector>
typedef long long ll;
static ll now() { timespec t; clock_gettime(CLOCK_MONOTONIC, &t); return t.tv_sec * 1000000000LL + t.tv_nsec; }
static timespec in(clockid_t clock, ll ns) { timespec t; clock_gettime(clock, &t); const ll sum = t.tv_nsec + ns; t.tv_sec += sum / 1000000000; t.tv_nsec = (long)(sum % 1000000000); if (t.tv_nsec < 0) { t.tv_nsec += 1000000000; t.tv_sec--; } return t; }
extern "C" volatile long pxw_progress; // watchdog.cpp
static int bad = 0;
#define CHECK(c) do { if (!(c)) { if (bad++ < 20) { printf("  FAILED line %d: %s (errno %d)\n", __LINE__, #c, errno); } } } while (0)
static std::string self_path;
// GetProcessHandleCount() of Wine returns 0, so this asks for every number that a handle can have
static DWORD open_handles() { DWORD n = 0, flags; for (ULONG_PTR h = 4; h < 0x20000; h += 4) { n += GetHandleInformation(reinterpret_cast<HANDLE>(h), &flags) != 0; } return n; }
#if __has_include("attacks_dll.inc")
static const unsigned char dll_bytes[] {
#include "attacks_dll.inc"
};
#else
static const unsigned char dll_bytes[] {0};
#endif
static std::string dll_path() { return self_path + ".dll"; }

/** Runs this program again and returns its exit code, or -1 after the time limit. */
static ll run_child(const char *arguments, DWORD limit_ms, DWORD *took = nullptr)
{
	pxw_progress = pxw_progress + 1;
	std::string line = "\"" + self_path + "\" " + arguments;
	STARTUPINFOA si {}; si.cb = sizeof(si); PROCESS_INFORMATION pi {};
	if (!CreateProcessA(nullptr, &line[0], nullptr, nullptr, FALSE, 0, nullptr, nullptr, &si, &pi)) { return -2; }
	const ll t0 = now(); DWORD code = 0; const bool ended = WaitForSingleObject(pi.hProcess, limit_ms) == WAIT_OBJECT_0;
	if (took) { *took = (DWORD)((now() - t0) / 1000000); }
	if (!ended) { TerminateProcess(pi.hProcess, 99); }
	GetExitCodeProcess(pi.hProcess, &code); CloseHandle(pi.hProcess); CloseHandle(pi.hThread);
	return ended ? (ll)code : -1;
}

// Threads end while others use their ids for everything that takes one
static void stale_ids()
{
	static std::atomic<pthread_t> ids[8]; static std::atomic<bool> stop{false}; std::atomic<ll> calls{0}, stale{0};
	std::vector<std::thread> users;
	for (int u = 0; u < 6; u++) {
		users.emplace_back([&, u] {
			unsigned r = 12345u + (unsigned)u;
			while (!stop) {
				r = r * 1103515245 + 12345; const pthread_t id = ids[(r >> 16) % 8]; if (!id) { continue; } int e = 0; int policy; sched_param p; char name[16];
				switch ((r >> 20) % 6) { case 0: e = pthread_kill(id, 0); break; case 1: e = pthread_cancel(id); break; case 2: e = pthread_getschedparam(id, &policy, &p); break; case 3: e = pthread_detach(id); break; case 4: e = pthread_getname_np(id, name, sizeof(name)); break; default: { clockid_t c; e = pthread_getcpuclockid(id, &c); timespec t; if (!e && clock_gettime(c, &t) && errno != EINVAL) { CHECK(!"clock of a thread"); } break; } }
				CHECK(e == 0 || e == ESRCH || e == EINVAL); stale += e == ESRCH; if (++calls % 64 == 0) { usleep(1); } // SRWLOCK is not fair
			}
		});
	}
	const ll t0 = now(); ll reported = t0;
	for (int i = 0; i < 4000; i++) { pxw_progress = pxw_progress + 1; if (now() - reported > 2000000000) { reported = now(); printf("  %d threads after %lld ms, %lld calls\n", i, (reported - t0) / 1000000, calls.load()); fflush(stdout); if (reported - t0 > 60000000000) { CHECK(!"too slow"); break; } } pthread_t id; pthread_attr_t a; pthread_attr_init(&a); if (i % 2) { pthread_attr_setdetachstate(&a, PTHREAD_CREATE_DETACHED); } CHECK(pthread_create(&id, &a, [](void *) -> void * { for (int k = 0; k < 20; k++) { pthread_testcancel(); sched_yield(); } return nullptr; }, nullptr) == 0); ids[i % 8] = id; if (i % 2 == 0) { const int e = pthread_join(id, nullptr); CHECK(e == 0 || e == EINVAL || e == ESRCH); } } // somebody else may have detached it
	stop = true; for (auto &u : users) { u.join(); }
	printf("  %lld calls with ids, %lld of them with one that was gone\n", calls.load(), stale.load());
	CHECK(stale > 0);
}

static void many_threads()
{
	DWORD before = 0, after = 0; std::atomic<int> ran{0};
	for (int warm = 0; warm < 2; warm++) {
		if (warm) { before = open_handles(); }
		const ll t0 = now(); pxw_progress = pxw_progress + 1; const int count = warm ? 10000 : 200;
		for (int i = 0; i < count; i++) { pthread_t t; pthread_attr_t a; pthread_attr_init(&a); if (i % 2) { pthread_attr_setdetachstate(&a, PTHREAD_CREATE_DETACHED); } int e; while ((e = pthread_create(&t, &a, [](void *p) -> void * { (*(std::atomic<int> *)p)++; return nullptr; }, &ran)) == EAGAIN) { usleep(1000); } CHECK(e == 0); if (i % 2 == 0) { CHECK(pthread_join(t, nullptr) == 0); } }
		while (ran < (warm ? 10200 : 200)) { usleep(1000); }
		if (warm) { printf("  10000 threads in %lld ms\n", (now() - t0) / 1000000); }
	}
	usleep(200000); after = open_handles(); printf("  handles %lu -> %lu\n", before, after); CHECK(after <= before + 8);
}

// The process ends while other threads are inside of locks, waits and the heap
struct AtExit { std::mutex own; std::condition_variable cv; ~AtExit() { { std::lock_guard<std::mutex> g(own); } std::unique_lock<std::mutex> l(own); cv.wait_for(l, std::chrono::milliseconds(5)); timespec t = {0, 1000000}; nanosleep(&t, nullptr); pthread_mutex_t m = PTHREAD_MUTEX_INITIALIZER; pthread_mutex_lock(&m); pthread_mutex_unlock(&m); } };
static void hammer()
{
	static pthread_mutex_t m[4] = {PTHREAD_MUTEX_INITIALIZER, PTHREAD_MUTEX_INITIALIZER, PTHREAD_MUTEX_INITIALIZER, PTHREAD_MUTEX_INITIALIZER}; static pthread_cond_t c = PTHREAD_COND_INITIALIZER; static sem_t s; sem_init(&s, 0, 1);
	for (int i = 0; i < 12; i++) { pthread_t t; pthread_create(&t, nullptr, [](void *) -> void * { for (unsigned k = 0;; k++) { pthread_mutex_lock(&m[k % 4]); if (k % 16 == 0) { const timespec d = in(CLOCK_REALTIME, 100000); pthread_cond_timedwait(&c, &m[k % 4], &d); } else { pthread_cond_broadcast(&c); } pthread_mutex_unlock(&m[k % 4]); sem_wait(&s); free(malloc(100 + k % 1000)); sem_post(&s); } }, nullptr); }
	usleep(20000);
}
static AtExit *make_static() { static AtExit object; return &object; }
static void exit_under_load()
{
	ll worst = 0;
	for (int i = 0; i < 40; i++) { DWORD took; const ll code = run_child(i % 2 ? "child-exit" : "child-return", 20000, &took); CHECK(code == 7); worst = took > worst ? took : worst; }
	printf("  40 processes ended with 12 busy threads, the slowest took %lld ms\n", worst);
}

// The same with the layer inside of a DLL, whose destructors run when the other threads have been stopped anywhere
static void detach_under_load()
{
	int ok = 0, other = 0; ll worst = 0, code = 0;
	for (int i = 0; i < 100; i++) { DWORD took; const ll e = run_child("child-dll", 20000, &took); CHECK(e != -1); e == 7 ? ok++ : (code = e, other++); worst = took > worst ? took : worst; }
	printf("  100 processes with the layer in a DLL: %d with their exit code, %d with another one (last %#llx), the slowest took %lld ms\n", ok, other, code, worst);
}

// The host unloads the DLL after all of its threads have ended, while a thread of the host that has used it lives on
static HANDLE unloaded; static std::atomic<void (*)()> touch_dll{nullptr}; static std::atomic<int> touched{0};
static void unload()
{
	DWORD before = 0, after = 0; int expirations = 0; unloaded = CreateEventA(nullptr, TRUE, FALSE, nullptr);
	for (int i = 0; i < 60; i++) {
		if (i == 10) { before = open_handles(); }
		pxw_progress = pxw_progress + 1; HMODULE h = LoadLibraryA(dll_path().c_str()); CHECK(h != nullptr); if (!h) { return; }
		touch_dll = (void (*)())(void *)GetProcAddress(h, "touch"); touched = 0; ResetEvent(unloaded);
		HANDLE host = CreateThread(nullptr, 0, [](void *) -> DWORD { touch_dll.load()(); touched = 1; WaitForSingleObject(unloaded, 20000); return 0; }, nullptr, 0, nullptr); while (!touched) { Sleep(0); }
		const int n = ((int (*)())(void *)GetProcAddress(h, "work"))(); CHECK(n >= 0); expirations += n; if (i % 3 == 0) { const int again = ((int (*)())(void *)GetProcAddress(h, "work"))(); CHECK(again >= 0); expirations += again; } /* released, but not unloaded */ CHECK(FreeLibrary(h)); CHECK(GetModuleHandleA(dll_path().c_str()) == nullptr);
		CHECK(GetModuleHandleA(dll_path().c_str()) == nullptr); /* no thread has left a reference to it */ SetEvent(unloaded); CHECK(WaitForSingleObject(host, 10000) == WAIT_OBJECT_0); CloseHandle(host);
	}
	after = open_handles(); CloseHandle(unloaded);
	printf("  60 times loaded, used by 8 threads and a timer (%d expirations), and unloaded: handles %lu -> %lu\n", expirations, before, after); CHECK(after <= before + 4);
}

// A destructor of the DLL waits for a lock that a stopped thread has kept: what Windows does for its own lock, and the layer
static void orphaned_locks()
{
	for (int which : {1, 2}) { DWORD took; const ll e = run_child(which == 1 ? "child-orphan-1" : "child-orphan-2", 10000, &took); printf("  %s: %s, code %#llx, %lu ms\n", which == 1 ? "SRWLOCK of Windows" : "pthread_mutex_t", e == -1 ? "hangs" : "ends", e, took); if (which == 2) { CHECK(e == (0xE0535000LL | SIGABRT)); } }
}

// The system time jumps: waits for CLOCK_REALTIME follow it, those for CLOCK_MONOTONIC do not
static bool shift_clock(ll seconds)
{
	HANDLE token; if (OpenProcessToken(GetCurrentProcess(), TOKEN_ADJUST_PRIVILEGES | TOKEN_QUERY, &token)) { TOKEN_PRIVILEGES p {}; p.PrivilegeCount = 1; p.Privileges[0].Attributes = SE_PRIVILEGE_ENABLED; LookupPrivilegeValueA(nullptr, "SeSystemtimePrivilege", &p.Privileges[0].Luid); AdjustTokenPrivileges(token, FALSE, &p, 0, nullptr, nullptr); CloseHandle(token); }
	FILETIME f; GetSystemTimeAsFileTime(&f); ULARGE_INTEGER u; u.LowPart = f.dwLowDateTime; u.HighPart = f.dwHighDateTime; u.QuadPart += (ULONGLONG)(seconds * 10000000); f.dwLowDateTime = u.LowPart; f.dwHighDateTime = u.HighPart; SYSTEMTIME s; FileTimeToSystemTime(&f, &s); return SetSystemTime(&s);
}
static void clock_jumps()
{
	if (!shift_clock(1) || !shift_clock(-1)) { printf("  skipped: this user may not set the clock\n"); return; }
	for (ll shift : {300LL, -300LL}) {
		std::atomic<ll> real{-1}, mono{-1}, sleeper{-1}; std::atomic<bool> early{false}, done{false}; const ll t0 = now(); static sem_t s; sem_init(&s, 0, 0);
		const auto offset = [] { timespec t; clock_gettime(CLOCK_REALTIME, &t); return t.tv_sec * 1000000000LL + t.tv_nsec - now(); };
		const timespec deadline = in(CLOCK_REALTIME, shift > 0 ? 60000000000LL : 3000000000LL); std::atomic<ll> passed{-1};
		std::thread a([&] { CHECK(sem_timedwait(&s, &deadline) == -1 && errno == ETIMEDOUT); real = now() - t0; timespec t; clock_gettime(CLOCK_REALTIME, &t); early = t.tv_sec < deadline.tv_sec || (t.tv_sec == deadline.tv_sec && t.tv_nsec < deadline.tv_nsec); });
		std::thread b([&] { const timespec t = in(CLOCK_MONOTONIC, 2500000000LL); CHECK(sem_clockwait(&s, CLOCK_MONOTONIC, &t) == -1 && errno == ETIMEDOUT); mono = now() - t0; });
		std::thread c([&] { timespec t = {2, 500000000}; CHECK(nanosleep(&t, nullptr) == 0); sleeper = now() - t0; });
		// the host of a virtual machine may correct its clock meanwhile, so this looks at when the deadline really passes
		std::thread d([&] { ll last = offset(); while (!done) { usleep(10000); const ll o = offset(); if (o - last > 1000000000 || last - o > 1000000000) { printf("    %.2f s: the clock moved by %+.1f s\n", (now() - t0) / 1e9, (o - last) / 1e9); last = o; } timespec t; clock_gettime(CLOCK_REALTIME, &t); if (passed < 0 && t.tv_sec > deadline.tv_sec) { passed = now() - t0; } } });
		const ll before = offset(); usleep(1000000); CHECK(shift_clock(shift)); usleep(4000000);
		const ll left = before - offset(); if (left > 1000000000 || left < -1000000000) { CHECK(shift_clock(left > 0 ? (left + 500000000) / 1000000000 : (left - 500000000) / 1000000000)); } a.join(); usleep(1100000); done = true; b.join(); c.join(); d.join();
		printf("  clock %+lld s: CLOCK_MONOTONIC wait of 2.5 s took %.3f s, nanosleep(2.5 s) %.3f s, CLOCK_REALTIME wait of %d s took %.3f s, its deadline passed before %.3f s\n", shift, mono / 1e9, sleeper / 1e9, shift > 0 ? 60 : 3, real / 1e9, passed / 1e9);
		CHECK(mono >= 2500000000LL && mono < 2900000000LL); CHECK(sleeper >= 2500000000LL && sleeper < 2900000000LL); CHECK(!early); CHECK(real < passed + 1200000000LL);
	}
}

// thread_local objects whose destructors lock, wait and use other thread_local objects, in threads that end at the same time
struct Shared { std::mutex m; std::condition_variable cv; int count = 0; };
static Shared shared;
struct Other { std::string text = "a string that is too long for the small buffer"; ~Other() { text.clear(); } };
struct Leaving { bool used = false; ~Leaving(); };
static thread_local Other other; static thread_local Leaving leaving;
Leaving::~Leaving() { if (used) { std::unique_lock<std::mutex> l(shared.m); shared.count++; shared.cv.notify_all(); shared.cv.wait_for(l, std::chrono::microseconds(200)); CHECK(!other.text.empty()); } }
static void destructors_that_lock()
{
	pthread_key_t key; pthread_key_create(&key, [](void *) { std::lock_guard<std::mutex> g(shared.m); shared.count++; }); const ll t0 = now();
	for (int round = 0; round < 100; round++) { std::vector<std::thread> t; for (int i = 0; i < 16; i++) { t.emplace_back([&] { CHECK(!other.text.empty()); leaving.used = true; pthread_setspecific(key, &shared); std::lock_guard<std::mutex> g(shared.m); shared.count++; }); } for (auto &x : t) { x.join(); } }
	printf("  1600 threads in %lld ms\n", (now() - t0) / 1000000); CHECK(shared.count == 4800); pthread_key_delete(key);
}

// Without TZ the zone is that of Windows, with the rules of the year in question
static bool set_zone(const wchar_t *name)
{
	if (GetProcAddress(GetModuleHandleA("ntdll.dll"), "wine_get_version")) { return false; } // it ends the program there
	HANDLE token; if (OpenProcessToken(GetCurrentProcess(), TOKEN_ADJUST_PRIVILEGES | TOKEN_QUERY, &token)) { TOKEN_PRIVILEGES p {}; p.PrivilegeCount = 1; p.Privileges[0].Attributes = SE_PRIVILEGE_ENABLED; LookupPrivilegeValueA(nullptr, "SeTimeZonePrivilege", &p.Privileges[0].Luid); AdjustTokenPrivileges(token, FALSE, &p, 0, nullptr, nullptr); CloseHandle(token); }
	DYNAMIC_TIME_ZONE_INFORMATION zone; for (DWORD i = 0; EnumDynamicTimeZoneInformation(i, &zone) == ERROR_SUCCESS; i++) { if (!wcscmp(zone.TimeZoneKeyName, name)) { return SetDynamicTimeZoneInformation(&zone); } } return false;
}
static void zone_of_windows()
{
	unsetenv("TZ"); DYNAMIC_TIME_ZONE_INFORMATION saved; GetDynamicTimeZoneInformation(&saved);
	const struct { const wchar_t *zone; ll utc; const char *local; int dst; const char *offset; } samples[] {
		{L"W. Europe Standard Time", 1767225600, "2026-01-01 01:00:00", 0, "+0100"}, {L"W. Europe Standard Time", 1782864000, "2026-07-01 02:00:00", 1, "+0200"}, {L"W. Europe Standard Time", 1774745999, "2026-03-29 01:59:59", 0, "+0100"}, {L"W. Europe Standard Time", 1774746000, "2026-03-29 03:00:00", 1, "+0200"}, {L"W. Europe Standard Time", 1792889999, "2026-10-25 02:59:59", 1, "+0200"}, {L"W. Europe Standard Time", 1792890000, "2026-10-25 02:00:00", 0, "+0100"},
		{L"Pacific Standard Time", 1111276800, "2005-03-19 16:00:00", 0, "-0800"}, {L"Pacific Standard Time", 1174262400, "2007-03-18 17:00:00", 1, "-0700"}, {L"Pacific Standard Time", 1130630400, "2005-10-29 17:00:00", 1, "-0700"}, {L"Pacific Standard Time", 1131062400, "2005-11-03 16:00:00", 0, "-0800"},
		{L"India Standard Time", 1782864000, "2026-07-01 05:30:00", 0, "+0530"}, {L"AUS Eastern Standard Time", 1767225600, "2026-01-01 11:00:00", 1, "+1100"}, {L"AUS Eastern Standard Time", 1782864000, "2026-07-01 10:00:00", 0, "+1000"}, {L"UTC", 1782864000, "2026-07-01 00:00:00", 0, "+0000"}, {L"W. Europe Standard Time", -86400, "1969-12-31 01:00:00", 0, "+0100"}};
	const wchar_t *present = L"";
	for (const auto &x : samples) {
		if (wcscmp(present, x.zone)) { if (!set_zone(x.zone)) { printf("  skipped: this user may not set the zone, or Windows does not have it\n"); break; } present = x.zone; }
		const time_t t = x.utc; struct tm v; CHECK(localtime_r(&t, &v) == &v); char text[64], offset[16], name[80]; strftime(text, sizeof(text), "%Y-%m-%d %H:%M:%S", &v); strftime(offset, sizeof(offset), "%z", &v); strftime(name, sizeof(name), "%Z", &v);
		const bool right = !strcmp(text, x.local) && (v.tm_isdst > 0) == (x.dst > 0) && !strcmp(offset, x.offset); struct tm back = v; const time_t again = mktime(&back); if (!right || again != t) { printf("  %ls at %lld: %s dst %d %s (%s), back %lld\n", x.zone, x.utc, text, v.tm_isdst, offset, name, (ll)again); } CHECK(right); CHECK(again == t);
		back = v; back.tm_isdst = -1; const time_t guessed = mktime(&back); CHECK(guessed == t || guessed == t - 3600 || guessed == t + 3600);
	}
	printf("  names: \"%s\" and \"%s\"\n", tzname[0], tzname[1]);
	const ll t0 = now(); for (int i = 0; i < 1000; i++) { const time_t t = 1782864000 + i; struct tm v; localtime_r(&t, &v); } printf("  localtime_r() takes %.1f us\n", (now() - t0) / 1e6);
	if (*present) { SetDynamicTimeZoneInformation(&saved); }
}

int main(int argc, char **argv)
{
	char path[MAX_PATH]; GetModuleFileNameA(nullptr, path, MAX_PATH); self_path = path;
	const std::string child = argc > 1 ? argv[1] : "";
	if (child == "child-exit") { make_static(); hammer(); pthread_t t; pthread_create(&t, nullptr, [](void *) -> void * { exit(7); }, nullptr); pause(); }
	if (child == "child-return") { make_static(); hammer(); return 7; }
	if (child == "child-dll") { HMODULE h = LoadLibraryA(dll_path().c_str()); if (!h) { return 5; } ((void (*)())(void *)GetProcAddress(h, "start"))(); return 7; }
	if (child == "child-orphan-1" || child == "child-orphan-2") { HMODULE h = LoadLibraryA(dll_path().c_str()); if (!h) { return 5; } ((void (*)(int))(void *)GetProcAddress(h, "keep_lock"))(child.back() - '0'); return 7; }
	const struct { const char *name; void (*run)(); } all[] {{"stale_ids", stale_ids}, {"many_threads", many_threads}, {"destructors_that_lock", destructors_that_lock}, {"exit_under_load", exit_under_load}, {"detach_under_load", detach_under_load}, {"unload", unload}, {"orphaned_locks", orphaned_locks}, {"clock_jumps", clock_jumps}, {"zone_of_windows", zone_of_windows}};
	if (FILE *f = fopen(dll_path().c_str(), "wb")) { fwrite(dll_bytes, 1, sizeof(dll_bytes), f); fclose(f); }
	int failed = 0;
	for (const auto &a : all) { bool wanted = argc < 2; for (int i = 1; i < argc; i++) { wanted |= !strcmp(argv[i], a.name); } if (!wanted) { continue; } printf("%s\n", a.name); fflush(stdout); bad = 0; pxw_progress = pxw_progress + 1; const ll t0 = now(); a.run(); printf("  %s, %.1f s\n", bad ? "FAILED" : "ok", (now() - t0) / 1e9); fflush(stdout); failed += bad != 0; }
	printf("%d attacks succeeded\n", failed);
	return failed != 0;
}
