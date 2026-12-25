// A thread is cancelled below a function that is noexcept
#include <pthread.h>
#include <stdio.h>
#include <unistd.h>
static int alive = 0; struct Object { Object() { alive++; } ~Object() { alive--; } };
static void sleeps() noexcept { Object o; for (;;) { usleep(100000); } }
int main() { pthread_t t; void *r; pthread_create(&t, nullptr, [](void *) -> void * { Object o; sleeps(); return nullptr; }, nullptr); usleep(50000); pthread_cancel(t); pthread_join(t, &r); printf("cancelled, %d objects left\n", alive); return 0; }
