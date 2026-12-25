// Many threads that pthread_create() has not started use the layer and end: handles and time
#include <pthread.h>
#include <stdio.h>
#include <time.h>
#include <unistd.h>
#include <windows.h>
static DWORD open_handles() { DWORD n = 0, flags; for (ULONG_PTR h = 4; h < 0x20000; h += 4) { n += GetHandleInformation(reinterpret_cast<HANDLE>(h), &flags) != 0; } return n; }
int main()
{
	const auto run = [](int count) { for (int i = 0; i < count; i++) { HANDLE t = CreateThread(nullptr, 0, [](void *) -> DWORD { pthread_self(); usleep(1); return 0; }, nullptr, 0, nullptr); WaitForSingleObject(t, INFINITE); CloseHandle(t); } };
	run(100); const DWORD before = open_handles(); const ULONGLONG t0 = GetTickCount64(); run(10000); printf("10000 threads in %llu ms, handles %lu -> %lu\n", static_cast<unsigned long long>(GetTickCount64() - t0), before, open_handles()); return open_handles() > before + 8;
}
