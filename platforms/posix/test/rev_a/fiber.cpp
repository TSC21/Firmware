// A host that runs its jobs in fibers calls the library from one of them and deletes the fiber later. The thread lives on
#include <pthread.h>
#include <signal.h>
#include <stdio.h>
#include <windows.h>
static pthread_key_t key; static int destroyed = 0; static thread_local int counter = 0; static void *main_fiber;
struct Local { int n{0}; ~Local() { printf("  thread_local object destroyed, n = %d\n", n); } }; static thread_local Local local;
static void WINAPI job(void *) { pthread_self(); counter = 7; local.n = 7; pthread_setspecific(key, &key); SwitchToFiber(main_fiber); }
static DWORD WINAPI worker(void *)
{
	main_fiber = ConvertThreadToFiber(nullptr); void *fiber = CreateFiber(0, job, nullptr); SwitchToFiber(fiber);
	const pthread_t me = pthread_self(); printf("before: kill(self, 0) = %d, data %s, counter %d\n", pthread_kill(me, 0), pthread_getspecific(key) ? "there" : "gone", counter);
	DeleteFiber(fiber);
	printf("after DeleteFiber() of that job, in the same thread: kill(self, 0) = %d, same id %d, data %s, counter %d, destroyed %d\n", pthread_kill(pthread_self(), 0), pthread_self() == me, pthread_getspecific(key) ? "there" : "gone", counter, destroyed);
	return pthread_kill(pthread_self(), 0) != 0 || !pthread_getspecific(key);
}
int main()
{
	pthread_key_create(&key, [](void *) { destroyed++; }); HANDLE t = CreateThread(nullptr, 0, worker, nullptr, 0, nullptr); WaitForSingleObject(t, INFINITE); DWORD code; GetExitCodeThread(t, &code); return static_cast<int>(code);
}
