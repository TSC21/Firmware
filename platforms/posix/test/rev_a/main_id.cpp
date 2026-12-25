// The main thread ends with pthread_exit(). Later Windows gives its number to a thread of somebody else, and that one ends
// with pthread_exit(), too. The process has to go on until its last pthread has ended
#include <pthread.h>
#include <stdio.h>
#include <unistd.h>
#include <windows.h>
static DWORD main_id;
static DWORD WINAPI foreign(void *) { if (GetCurrentThreadId() == main_id) { printf("a thread of somebody else has the number of the main thread and ends\n"); fflush(stdout); pthread_exit(nullptr); } return 0; }
static void *worker(void *)
{
	usleep(100000); int tries = 0; bool found = false;
	for (; tries < 200000 && !found; tries++) { DWORD id; HANDLE t = CreateThread(nullptr, 0, foreign, nullptr, 0, &id); found = id == main_id; WaitForSingleObject(t, INFINITE); CloseHandle(t); }
	printf("%s after %d threads\n", found ? "number used again" : "number never used again", tries); fflush(stdout); usleep(200000); printf("the last pthread ends\n"); fflush(stdout); return nullptr;
}
int main() { main_id = GetCurrentThreadId(); atexit([] { printf("the process ends\n"); fflush(stdout); }); pthread_t t; pthread_create(&t, nullptr, worker, nullptr); pthread_exit(nullptr); }
