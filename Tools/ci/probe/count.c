/* Counts and times what host.c does with the library. host.c is compiled with
 * -DPX4_EMBED_BUILD -Dpx4_embed_step=timed_step -Dpx4_embed_start=timed_start -Dpx4_embed_stop=timed_stop */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <px4_embed.h>
#ifdef _WIN32
#include <windows.h>
static double now(void) { LARGE_INTEGER t, f; QueryPerformanceCounter(&t); QueryPerformanceFrequency(&f); return (double)t.QuadPart / (double)f.QuadPart; }
#else
#include <time.h>
static double now(void) { struct timespec t; clock_gettime(CLOCK_MONOTONIC, &t); return t.tv_sec + t.tv_nsec * 1e-9; }
#endif
static float us[4000000]; static long steps; static int starts, stops, errors; static double in_steps, in_start, in_stop, longest_start, longest_stop;
static int cmp(const void *a, const void *b) { float d = *(const float *)a - *(const float *)b; return (d > 0) - (d < 0); }
static void report(void)
{
	long k = steps < 4000000 ? steps : 4000000; qsort(us, k, sizeof(*us), cmp);
	printf("COUNT %d vehicles started, %d stopped, %d errors, %ld steps, %.0f steps/s, median %.0f us, 99 %% below %.0f us, longest %.1f ms, start mean %.0f longest %.0f ms, stop mean %.0f longest %.0f ms\n",
	       starts, stops, errors, steps, steps / in_steps, us[k / 2], us[k * 99 / 100], us[k - 1] * 1e-3, in_start / starts * 1e3, longest_start * 1e3, in_stop / stops * 1e3, longest_stop * 1e3);
}
int timed_start(const px4_embed_config_t *c, px4_embed_t **v, char *e, size_t s)
{
	if (!starts) atexit(report);
	double t = now(); int r = px4_embed_start(c, v, e, s); t = now() - t; in_start += t; if (t > longest_start) longest_start = t; starts++; errors += r != 0; return r;
}
int timed_step(px4_embed_t *v, const uint8_t *in, size_t a, uint8_t *out, size_t *b)
{
	double t = now(); int r = px4_embed_step(v, in, a, out, b); t = now() - t; in_steps += t; if (steps < 4000000) us[steps] = (float)(t * 1e6); steps++; errors += r != 0; return r;
}
int timed_stop(px4_embed_t *v)
{
	double t = now(); int r = px4_embed_stop(v); t = now() - t; in_stop += t; if (t > longest_stop) longest_stop = t; stops++; errors += r != 0; return r;
}
