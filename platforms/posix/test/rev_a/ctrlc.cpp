// Ctrl+C at every point of a program. The parent runs this program again in a console of its own; the child presses the
// key itself after a random time, while its main thread does one of the things below. Usage: ctrlc [ROUNDS] [WHAT...]
#include <fcntl.h>
#include <poll.h>
#include <pthread.h>
#include <semaphore.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <atomic>
#include <string>
#include <windows.h>
static std::atomic<int> handled{0};
static std::atomic<bool> pressed{false}, leaving{false};
static double now() { timespec t; clock_gettime(CLOCK_MONOTONIC, &t); return t.tv_sec + t.tv_nsec * 1e-9; }
static void handler(int) { handled++; }
static pthread_mutex_t m = PTHREAD_MUTEX_INITIALIZER, held = PTHREAD_MUTEX_INITIALIZER; static pthread_cond_t c = PTHREAD_COND_INITIALIZER; static sem_t s; static int fds[2];
struct Slow { ~Slow() { if (leaving) { const double t0 = now(); while (now() - t0 < 0.05) { usleep(1000); } } } }; static Slow slow;
static void *press(void *us) { Sleep(static_cast<DWORD>(reinterpret_cast<uintptr_t>(us) / 1000)); const bool ok = GenerateConsoleCtrlEvent(CTRL_C_EVENT, 0); pressed = true; if (!ok) { _exit(70); } return nullptr; }
static void one_wait(const std::string &what)
{
	timespec d; clock_gettime(CLOCK_REALTIME, &d); d.tv_nsec += 5000000; if (d.tv_nsec >= 1000000000) { d.tv_nsec -= 1000000000; d.tv_sec++; }
	if (what == "compute") { volatile int x = 0; for (int i = 0; i < 100000; i++) { x = x + 1; } }
	else if (what == "cond") { pthread_mutex_lock(&m); pthread_cond_timedwait(&c, &m, &d); pthread_mutex_unlock(&m); }
	else if (what == "sem") { sem_timedwait(&s, &d); }
	else if (what == "sleep") { usleep(5000); }
	else if (what == "mutex") { pthread_mutex_timedlock(&held, &d); }
	else if (what == "poll") { pollfd p {fds[0], POLLIN, 0}; poll(&p, 1, 5); }
	else if (what == "create") { pthread_t t; pthread_create(&t, nullptr, [](void *) -> void * { return nullptr; }, nullptr); pthread_join(t, nullptr); }
	else if (what == "forever") { pause(); }
}
static int child(const std::string &what, int us)
{
	sem_init(&s, 0, 0); (void)!pipe(fds); pthread_t p, h;
	struct sigaction a {}; a.sa_handler = handler;
	if (what == "early") { pthread_create(&p, nullptr, press, reinterpret_cast<void *>(static_cast<uintptr_t>(us))); sigaction(SIGINT, &a, nullptr); while (!pressed) { usleep(500); } for (int i = 0; i < 1000 && !handled; i++) { usleep(1000); } return handled ? 0 : 9; }
	sigaction(SIGINT, &a, nullptr);
	pthread_create(&h, nullptr, [](void *) -> void * { pthread_mutex_lock(&held); for (;;) { sleep(100); } return nullptr; }, nullptr); usleep(1000);
	pthread_create(&p, nullptr, press, reinterpret_cast<void *>(static_cast<uintptr_t>(us)));
	if (what == "exit") { usleep(static_cast<unsigned>(us)); leaving = true; exit(0); }
	if (what == "main_gone") { pthread_t w; pthread_create(&w, nullptr, [](void *) -> void * { for (int i = 0; i < 2000 && !handled; i++) { usleep(1000); } _exit(handled == 1 ? 0 : handled ? 8 : 9); return nullptr; }, nullptr); pthread_exit(nullptr); }
	const double t0 = now(); while (!handled) { one_wait(what); if (pressed && now() - t0 > 3 + us * 1e-6) { return 9; } }
	usleep(150000); return handled == 1 ? 0 : 8; // the thread that Windows makes for the key could run it a second time
}
int main(int argc, char **argv)
{
	if (argc == 4 && !strcmp(argv[1], "child")) { return child(argv[2], atoi(argv[3])); }
	const int rounds = argc > 1 ? atoi(argv[1]) : 20; char path[MAX_PATH]; GetModuleFileNameA(nullptr, path, MAX_PATH); int bad = 0; srand(1);
	const char *all[] {"early", "compute", "cond", "sem", "sleep", "mutex", "poll", "create", "forever", "main_gone", "exit"};
	for (const char *what : all) {
		bool wanted = argc < 3; for (int i = 2; i < argc; i++) { wanted |= !strcmp(argv[i], what); } if (!wanted) { continue; }
		int count[256] {}, hangs = 0; const double t0 = now();
		for (int r = 0; r < rounds; r++) {
			std::string line = std::string("\"") + path + "\" child " + what + " " + std::to_string(rand() % 30000); STARTUPINFOA si {}; si.cb = sizeof(si); PROCESS_INFORMATION pi {};
			if (!CreateProcessA(nullptr, &line[0], nullptr, nullptr, FALSE, CREATE_NO_WINDOW, nullptr, nullptr, &si, &pi)) { return 5; }
			if (WaitForSingleObject(pi.hProcess, 15000) != WAIT_OBJECT_0) { hangs++; TerminateProcess(pi.hProcess, 99); } else { DWORD code; GetExitCodeProcess(pi.hProcess, &code); count[code & 0xff]++; if (code && code != 8 && code != 9) { printf("  code %#lx\n", code); } }
			CloseHandle(pi.hThread); CloseHandle(pi.hProcess);
		}
		printf("%-10s %d of %d good, handler never ran %d, ran twice %d, hangs %d, other %d (%.1f s)\n", what, count[0], rounds, count[9], count[8], hangs, rounds - count[0] - count[9] - count[8] - hangs, now() - t0); fflush(stdout); bad += count[0] != rounds;
	}
	return bad != 0;
}
