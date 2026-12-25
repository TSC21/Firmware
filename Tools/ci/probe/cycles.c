/* Start, a few steps, stop, N times; prints what grows. usage: cycles ETC WORK N [STEPS]   -40: another number below 40 each time */
#include <malloc.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <px4_embed.h>
static double now(void) { struct timespec t; clock_gettime(CLOCK_MONOTONIC, &t); return t.tv_sec + t.tv_nsec * 1e-9; }
static void line(void *user, const char *text) { if (getenv("VERBOSE")) printf("    %s\n", text); }
static void show(int i, double start, double stop)
{
	char l[400]; long rss = 0, copies = 0, stacks = 0, maps = 0, anon = 0;
	FILE *f = fopen("/proc/self/smaps_rollup", "r");
	while (fgets(l, sizeof l, f)) { sscanf(l, "Rss: %ld", &rss); sscanf(l, "Anonymous: %ld", &anon); }
	fclose(f); f = fopen("/proc/self/maps", "r");
	while (fgets(l, sizeof l, f)) { maps++; copies += strstr(l, "px4_embed-") != NULL; stacks += strstr(l, "stack") != NULL; }
	fclose(f);
	struct mallinfo2 m = mallinfo2();
	printf("%3d start %4.0f ms stop %4.0f ms | rss %6ld kB anonymous %6ld | maps %4ld of the copy %ld | malloc: in use %7zu from system %8zu\n", i, start * 1e3, stop * 1e3, rss, anon, maps, copies, m.uordblks + m.hblkhd, m.arena + m.hblkhd);
}
int main(int argc, char **argv)
{
	setvbuf(stdout, NULL, _IOLBF, BUFSIZ);
	const char *env[] = {getenv("MODEL_NAME") ? getenv("MODEL_NAME") : "PX4_SIM_MODEL=sihsim_quadx", "PX4_ROS2_MIDDLEWARE=none", getenv("KEEP") ? "PX4_EMBED_KEEP_COPY=1" : NULL, NULL};
	px4_embed_config_t c = {.struct_size = sizeof(c), .etc_dir = argv[1], .work_dir = argv[2], .environment = env, .log = line};
	int bad = 0;
	show(0, 0, 0);
	for (int i = 1; i <= atoi(argv[3]); i++) {
		px4_embed_t *v; char error[200] = ""; uint8_t out[512];
		double t0 = now(); int ret = px4_embed_start(&c, &v, error, sizeof error); double t1 = now();
		if (ret) { printf("start %d %s\n", ret, error); return 1; }
		const int wanted = argc > 4 ? atoi(argv[4]) : 500, steps = wanted < 0 ? (i * 7) % -wanted : wanted;
		for (int s = 0; s < steps && !ret; s++) { size_t n = sizeof out; ret = px4_embed_step(v, NULL, 0, out, &n); }
		double t2 = now(); int stopped = px4_embed_stop(v); double t3 = now();
		if (ret || stopped) { printf("BAD step %d stop %d\n", ret, stopped); bad = 1; }
		if (getenv("TRIM")) malloc_trim(0);
		if (getenv("KEEP") && !stopped) { char rm[700]; snprintf(rm, sizeof rm, "rm -f %s/.px4_embed-*", argv[2]); if (system(rm)) { } } /* only the copy of a vehicle that hangs stays */
		show(i, t1 - t0, t3 - t2);
	}
	printf("%s\n", bad ? "BAD" : "all stopped");
	return bad;
}
