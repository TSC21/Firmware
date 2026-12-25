// A handler interrupts a wait and reaches a cancellation point. The thread ends there. What remains in the queue?
#include <pthread.h>
#include <semaphore.h>
#include <signal.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <atomic>
static pthread_mutex_t m = PTHREAD_MUTEX_INITIALIZER;
static std::atomic<int> ready{0};
static void handler(int) { ready = 1; usleep(300000); ready = 2; }
static void *waits(void *) { pthread_mutex_lock(&m); pthread_mutex_unlock(&m); pthread_testcancel(); return nullptr; }
static char *volatile keep;
static void *next(void *) { volatile char a[60000]; memset(const_cast<char *>(a), 0x55, sizeof(a)); usleep(200000); int changed = 0; for (unsigned i = 0; i < sizeof(a); i++) { changed += a[i] != 0x55; } printf("%d bytes on the stack of another thread changed\n", changed); return nullptr; }
int main()
{
	struct sigaction a {}; a.sa_handler = handler; sigaction(SIGUSR1, &a, nullptr);
	pthread_mutex_lock(&m);
	pthread_t t, u; void *r;
	pthread_create(&t, nullptr, waits, nullptr); usleep(100000);
	pthread_kill(t, SIGUSR1); while (!ready) { usleep(1000); }
	pthread_cancel(t); usleep(600000); printf("handler came to its end: %d\n", ready == 2); fflush(stdout); // the thread has ended, or it waits for the mutex again
	pthread_create(&u, nullptr, next, nullptr); usleep(50000);
	pthread_mutex_unlock(&m); printf("unlocked\n"); fflush(stdout);
	pthread_join(t, &r); printf("joined, cancelled: %d\n", r == PTHREAD_CANCELED); fflush(stdout); pthread_join(u, nullptr);
	pthread_t v; pthread_mutex_lock(&m); pthread_create(&v, nullptr, waits, nullptr); usleep(50000); pthread_mutex_unlock(&m); pthread_join(v, &r); printf("the mutex still works\n");
	return 0;
}
