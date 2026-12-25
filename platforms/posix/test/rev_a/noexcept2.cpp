// pthread_exit() and cancellation below a noexcept function: who is told?
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <exception>
struct Object { const char *n; ~Object() { fprintf(stderr, "~%s ", n); } };
static void sleeps() noexcept { Object o{"inner"}; for (;;) { usleep(100000); } }
static void leaves() noexcept { Object o{"inner"}; pthread_exit(nullptr); }
struct InDestructor { ~InDestructor() { Object o{"inner"}; pthread_exit(nullptr); } };
int main(int, char **argv)
{
	if (strstr(argv[1], "handler")) { std::set_terminate([] { fprintf(stderr, "terminate handler\n"); abort(); }); }
	pthread_t t; void *r;
	if (strstr(argv[1], "cancel")) { pthread_create(&t, nullptr, [](void *) -> void * { Object o{"outer"}; sleeps(); return nullptr; }, nullptr); usleep(50000); pthread_cancel(t); }
	else if (strstr(argv[1], "destructor")) { pthread_create(&t, nullptr, [](void *) -> void * { Object o{"outer"}; { InDestructor d; } return nullptr; }, nullptr); }
	else { pthread_create(&t, nullptr, [](void *) -> void * { Object o{"outer"}; leaves(); return nullptr; }, nullptr); }
	pthread_join(t, &r); printf("joined\n"); return 0;
}
