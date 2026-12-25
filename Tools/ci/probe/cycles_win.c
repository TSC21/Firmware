/* Windows: start, steps, stop, N times; times, and what the process keeps. usage: cycles_win ETC WORK N STEPS [MODEL] */
#include <windows.h>
#include <psapi.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <tlhelp32.h>
#include <px4_embed.h>

static double now(void) { LARGE_INTEGER t, f; QueryPerformanceCounter(&t); QueryPerformanceFrequency(&f); return (double)t.QuadPart / (double)f.QuadPart; }

static void line(void *user, const char *text) { (void)user; if (getenv("VERBOSE")) printf("    %s\n", text); }

static void show(int i, double start, double step, double stop)
{
	int threads = 0, handles = 0; size_t heap = 0; DWORD modules = 0; HANDLE heaps[200]; HMODULE m[1000];
	HANDLE s = CreateToolhelp32Snapshot(TH32CS_SNAPTHREAD, 0); THREADENTRY32 t = {sizeof(t)};
	for (BOOL f = Thread32First(s, &t); f; f = Thread32Next(s, &t)) threads += t.th32OwnerProcessID == GetCurrentProcessId();
	CloseHandle(s);
	for (uintptr_t h = 4; h < 0x10000; h += 4) { DWORD flags; handles += GetHandleInformation((HANDLE)h, &flags) != 0; }
	DWORD n = GetProcessHeaps(200, heaps);
	for (DWORD k = 0; k < n && k < 200; k++) { PROCESS_HEAP_ENTRY e = {0}; HeapLock(heaps[k]); while (HeapWalk(heaps[k], &e)) if (e.wFlags & PROCESS_HEAP_ENTRY_BUSY) heap += e.cbData; HeapUnlock(heaps[k]); }
	EnumProcessModules(GetCurrentProcess(), m, sizeof(m), &modules);
	PROCESS_MEMORY_COUNTERS_EX c = {sizeof(c)}; GetProcessMemoryInfo(GetCurrentProcess(), (PROCESS_MEMORY_COUNTERS *)&c, sizeof(c));
	printf("%3d start %5.0f ms, step %6.1f us, stop %5.0f ms | threads %d handles %d heaps %lu modules %lu | heap %8zu B, private %7zu kB\n", i, start * 1e3, step * 1e6, stop * 1e3,
	       threads, handles, n, modules / (DWORD)sizeof(HMODULE), heap, c.PrivateUsage / 1024);
}

int main(int argc, char **argv)
{
	const char *environment[] = {argc > 5 ? argv[5] : "PX4_SIM_MODEL=sihsim_quadx", NULL};
	px4_embed_config_t config = {.struct_size = sizeof(config), .etc_dir = argv[1], .work_dir = argv[2], .environment = environment, .log = line};
	const int cycles = atoi(argv[3]), steps = atoi(argv[4]); int bad = 0; double starts = 0, stops = 0, longest_start = 0, longest_stop = 0;
	setvbuf(stdout, NULL, _IONBF, 0); show(0, 0, 0, 0);
	for (int i = 1; i <= cycles; i++) {
		px4_embed_t *v; char error[300] = ""; uint8_t out[512]; double t0 = now(); int r = px4_embed_start(&config, &v, error, sizeof(error)); double t1 = now();
		if (r) { printf("BAD start %d %s\n", r, error); return 1; }
		for (int k = 0; k < steps && !r; k++) { size_t size = sizeof(out); r = px4_embed_step(v, NULL, 0, out, &size); }
		double t2 = now(); int stopped = px4_embed_stop(v); double t3 = now();
		if (r || stopped) { printf("BAD step %d stop %d\n", r, stopped); bad = 1; }
		starts += t1 - t0; stops += t3 - t2; if (t1 - t0 > longest_start) longest_start = t1 - t0; if (t3 - t2 > longest_stop) longest_stop = t3 - t2;
		if (i <= 3 || i % 10 == 0 || i == cycles) show(i, t1 - t0, steps ? (t2 - t1) / steps : 0, t3 - t2);
	}
	printf("%s: %d cycles, start mean %.0f ms, longest %.0f ms, stop mean %.0f ms, longest %.0f ms\n", bad ? "BAD" : "good", cycles, starts / cycles * 1e3, longest_start * 1e3, stops / cycles * 1e3, longest_stop * 1e3);
	return bad;
}
