// A host with a function of its own for faults, as Python, Unity or a program of Visual C++. A thread of the library throws
#include <px4_posix/host.h>
#include <pthread.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <exception>
#include <stdexcept>
#include <windows.h>
static LONG WINAPI of_host(EXCEPTION_POINTERS *e) { const char t[] = "the host has crashed: its function for faults was called\n"; DWORD n; WriteFile(GetStdHandle(STD_ERROR_HANDLE), t, sizeof(t) - 1, &n, nullptr); (void)e; TerminateProcess(GetCurrentProcess(), 7); return EXCEPTION_CONTINUE_SEARCH; }
static const px4_posix_host host {nullptr, [](void *, int, const char *data, size_t size) { DWORD n; WriteFile(GetStdHandle(STD_OUTPUT_HANDLE), data, static_cast<DWORD>(size), &n, nullptr); }, [](void *, int status) { printf("the vehicle has ended with status %d, the host goes on\n", status); fflush(stdout); px4_posix_end_thread(); }};
int main(int argc, char **)
{
	if (argc < 2) { SetUnhandledExceptionFilter(of_host); }
	px4_posix_set_host(&host); std::set_terminate(px4_posix_abort);
	pthread_t t; pthread_create(&t, nullptr, [](void *) -> void * { throw std::runtime_error("x"); }, nullptr); pthread_join(t, nullptr);
	return 0;
}
