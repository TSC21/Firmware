// A timer's signal that nobody handles ends PX4 in a host. Can the host start it again?
#include <px4_posix/host.h>
#include <pthread.h>
#include <px4_posix/threads.h>
#include <signal.h>
#include <stdio.h>
#include <time.h>
#include <unistd.h>
#include <atomic>
#include <windows.h>
static std::atomic<int> ended{0};
static const px4_posix_host host {nullptr, [](void *, int, const char *data, size_t size) { DWORD n; WriteFile(GetStdHandle(STD_OUTPUT_HANDLE), data, static_cast<DWORD>(size), &n, nullptr); }, [](void *, int status) { ended = status; px4_posix_end_thread(); }};
static DWORD WINAPI watch(void *) { Sleep(5000); printf("HANGS: a function for timers does not come back\n"); fflush(stdout); TerminateProcess(GetCurrentProcess(), 1); return 0; }
int main()
{
	CloseHandle(CreateThread(nullptr, 0, watch, nullptr, 0, nullptr)); px4_posix_set_host(&host); timer_t t; const itimerspec soon {{0, 0}, {0, 1000000}};
	timer_create(CLOCK_MONOTONIC, nullptr, &t); timer_settime(t, 0, &soon, nullptr); while (!ended) { Sleep(1); } printf("the vehicle has ended with status %d\n", ended.load()); fflush(stdout);
	while (px4_posix_get_threads(nullptr, 0) > 0) { Sleep(1); } px4_posix_release_threads(); printf("released\n"); fflush(stdout);
	const int r = timer_create(CLOCK_MONOTONIC, nullptr, &t); printf("timer_create() of the next start: %d\n", r); fflush(stdout); TerminateProcess(GetCurrentProcess(), 0);
}
