// The end of a process from several sides. Usage: exits CASE
#include <pthread.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <atomic>
#include <string>
#include <thread>
#include <vector>
struct Noisy { ~Noisy() { printf("static destroyed\n"); fflush(stdout); } }; static Noisy noisy;
struct Local { std::string text; ~Local() { text.clear(); } };
static void *exits(void *code) { exit(static_cast<int>(reinterpret_cast<intptr_t>(code))); }
int main(int, char **argv)
{
	const std::string c = argv[1]; pthread_t t;
	atexit([] { printf("atexit\n"); fflush(stdout); });
	if (c == "last_pthread") { pthread_create(&t, nullptr, [](void *) -> void * { usleep(200000); printf("last thread ends\n"); fflush(stdout); return nullptr; }, nullptr); pthread_exit(nullptr); }
	if (c == "last_cancelled") { pthread_create(&t, nullptr, [](void *) -> void * { pause(); return nullptr; }, nullptr); pthread_create(&t, nullptr, [](void *other) -> void * { usleep(100000); pthread_cancel(*static_cast<pthread_t *>(other)); return nullptr; }, new pthread_t(t)); pthread_exit(nullptr); }
	if (c == "two_exits") { for (int i = 0; i < 4; i++) { pthread_create(&t, nullptr, exits, reinterpret_cast<void *>(static_cast<intptr_t>(3))); } sleep(5); return 9; }
	if (c == "exit_in_atexit") { atexit([] { static thread_local Local l; l.text = "a text that needs the heap, because it is long enough"; }); return 3; }
	if (c == "locals_at_exit") { for (int i = 0; i < 8; i++) { std::thread([] { for (;;) { std::thread([] { static thread_local Local l; l.text = "a text that needs the heap, because it is long enough"; }).join(); } }).detach(); } usleep(100000); return 3; }
	if (c == "quick_exit") { at_quick_exit([] { printf("at_quick_exit\n"); fflush(stdout); }); quick_exit(3); }
	return 0;
}
