// A handler interrupts pthread_mutex_lock() and waits for a thread that needs the same mutex. The mutex is free
#include <pthread.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <atomic>
static pthread_mutex_t m = PTHREAD_MUTEX_INITIALIZER;
static int fds[2];
static std::atomic<bool> in_handler{false};
static void handler(int) { char c; in_handler = true; (void)!read(fds[0], &c, 1); }
static void *a(void *) { pthread_mutex_lock(&m); pthread_mutex_unlock(&m); return nullptr; }
static void *b(void *) { pthread_mutex_lock(&m); pthread_mutex_unlock(&m); (void)!write(fds[1], "x", 1); return nullptr; }
int main()
{
	(void)!pipe(fds);
	struct sigaction s {}; s.sa_handler = handler; s.sa_flags = SA_RESTART; sigaction(SIGUSR1, &s, nullptr);
	pthread_mutex_lock(&m);
	pthread_t ta, tb, w;
	pthread_create(&ta, nullptr, a, nullptr); usleep(50000);
	pthread_kill(ta, SIGUSR1); while (!in_handler) { usleep(1000); }
	pthread_create(&tb, nullptr, b, nullptr); usleep(50000);
	pthread_create(&w, nullptr, [](void *) -> void * { sleep(3); printf("DEADLOCK: the mutex is free and nobody gets it\n"); fflush(stdout); _exit(1); }, nullptr);
	pthread_mutex_unlock(&m);
	pthread_join(ta, nullptr); pthread_join(tb, nullptr);
	printf("both threads are done\n"); fflush(stdout);
	_exit(0);
}
