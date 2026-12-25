/* macOS: what stays in memory after each start and stop. usage: cycles_mac ETC WORK N STEPS */
#include <mach/mach.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <px4_embed.h>
static double now(void) { struct timespec t; clock_gettime(CLOCK_MONOTONIC, &t); return t.tv_sec + t.tv_nsec * 1e-9; }
static void line(void *user, const char *text) { (void)user; (void)text; }
static void memory(double *resident, double *footprint)
{
	task_vm_info_data_t info; mach_msg_type_number_t count = TASK_VM_INFO_COUNT;
	task_info(mach_task_self(), TASK_VM_INFO, (task_info_t)&info, &count);
	*resident = info.resident_size / 1048576.; *footprint = info.phys_footprint / 1048576.;
}
int main(int argc, char **argv)
{
	const char *environment[] = {"PX4_SIM_MODEL=sihsim_quadx", NULL};
	px4_embed_config_t config = {.struct_size = sizeof(config), .etc_dir = argv[1], .work_dir = argv[2], .environment = environment, .log = line};
	const int cycles = atoi(argv[3]), steps = atoi(argv[4]); int bad = argc < 5; double starts = 0, stops = 0, first = 0, r, f;
	for (int i = 1; i <= cycles && !bad; i++) {
		px4_embed_t *v; char error[300] = ""; uint8_t out[512]; double t0 = now(); int e = px4_embed_start(&config, &v, error, sizeof(error)); double t1 = now();
		if (e) { printf("BAD start %d %s\n", e, error); return 1; }
		for (int k = 0; k < steps && !e; k++) { size_t size = sizeof(out); e = px4_embed_step(v, NULL, 0, out, &size); }
		double t2 = now(); int stopped = px4_embed_stop(v); double t3 = now(); bad |= e || stopped; starts += t1 - t0; stops += t3 - t2; memory(&r, &f);
		if (i == 1) first = f;
		if (i == 1 || i % 10 == 0) printf("%3d start %4.0f ms, step %5.1f us, stop %4.0f ms, resident %6.1f MB, footprint %6.1f MB\n", i, (t1 - t0) * 1e3, steps ? (t2 - t1) / steps * 1e6 : 0, (t3 - t2) * 1e3, r, f);
	}
	printf("%s: start mean %.0f ms, stop mean %.0f ms, footprint grows by %.2f MB for each vehicle\n", bad ? "BAD" : "good", starts / cycles * 1e3, stops / cycles * 1e3, (f - first) / (cycles - 1));
	return bad;
}
