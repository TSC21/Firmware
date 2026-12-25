// Stack overflow in a pthread, without and with a handler for SIGSEGV
#include <pthread.h>
#include <signal.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
static int deep(volatile int *n); static int (*volatile again)(volatile int *) = deep;
static int deep(volatile int *n) { volatile char a[1000]; for (unsigned i = 0; i < sizeof(a); i += 100) { a[i] = static_cast<char>(*n); } volatile int next = *n + 1; const int r = next > 100000000 ? 0 : again(&next); return r + a[500]; }
int main(int argc, char **)
{
	if (argc > 1) { struct sigaction a {}; a.sa_handler = [](int) { const char t[] = "handler\n"; (void)!write(2, t, 8); _exit(5); }; sigaction(SIGSEGV, &a, nullptr); }
	pthread_t t; pthread_create(&t, nullptr, [](void *) -> void * { volatile int one = 1; printf("goes down\n"); fflush(stdout); return reinterpret_cast<void *>(static_cast<intptr_t>(deep(&one))); }, nullptr); void *r; pthread_join(t, &r); printf("%p\n", r); return 0;
}
