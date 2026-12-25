// The host: its threads have used the library and end by themselves, for example in a thread pool, while it unloads the library
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string>
static volatile LONG returned; static void (*volatile use_library)();
static DWORD WINAPI worker(void *spin) { use_library(); InterlockedIncrement(&returned); for (volatile int i = 0; i < static_cast<int>(reinterpret_cast<intptr_t>(spin)); i = i + 1) {} return 0; }
static LONG WINAPI fault(EXCEPTION_POINTERS *e) { HMODULE m = nullptr; char name[MAX_PATH] = "no module any more"; if (GetModuleHandleExA(6, static_cast<const char *>(e->ExceptionRecord->ExceptionAddress), &m)) { GetModuleFileNameA(m, name, MAX_PATH); } printf("CRASH: exception %#lx at %p in %s\n", e->ExceptionRecord->ExceptionCode, e->ExceptionRecord->ExceptionAddress, name); fflush(stdout); TerminateProcess(GetCurrentProcess(), 1); return EXCEPTION_CONTINUE_SEARCH; }
int main(int argc, char **argv)
{
	SetUnhandledExceptionFilter(fault); char path[MAX_PATH]; GetModuleFileNameA(nullptr, path, MAX_PATH); std::string dll(path); dll.resize(dll.rfind('\\') + 1); dll += "conformance_module_unload_dll.dll";
	const int rounds = argc > 1 ? atoi(argv[1]) : 3000; srand(1); const ULONGLONG t0 = GetTickCount64(); int done = 0;
	for (; done < rounds && GetTickCount64() - t0 < 60000; done++) {
		HMODULE h = LoadLibraryA(dll.c_str()); if (!h) { printf("no library: %lu\n", GetLastError()); return 2; }
		use_library = reinterpret_cast<void (*)()>(reinterpret_cast<void *>(GetProcAddress(h, "use"))); auto release = reinterpret_cast<void (*)()>(reinterpret_cast<void *>(GetProcAddress(h, "release"))); returned = 0;
		HANDLE t[8]; for (HANDLE &x : t) { x = CreateThread(nullptr, 0, worker, reinterpret_cast<void *>(static_cast<intptr_t>(rand() % 20000)), 0, nullptr); }
		while (returned < 8) { YieldProcessor(); } // nobody is in the library any more
		release(); FreeLibrary(h); WaitForMultipleObjects(8, t, TRUE, 10000); for (HANDLE x : t) { CloseHandle(x); }
	}
	printf("%d times loaded, used by 8 threads of the host and unloaded while they ended, no crash\n", done); return 0;
}
