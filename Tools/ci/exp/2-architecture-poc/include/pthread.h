/* Same object layout as winpthreads (8-byte objects, initialisers -1, -2, -3), because libstdc++ of the
 * MinGW *-posix toolchains has that layout compiled in. The functions are plain C symbols: nothing else
 * in a Windows program defines pthread_*, and libstdc++.a needs to find them. */
#pragma once
#include <stdint.h>
#include <sys/types.h>
#include <time.h>
typedef uintptr_t pthread_t;
typedef intptr_t pthread_mutex_t;
typedef intptr_t pthread_cond_t;
typedef intptr_t pthread_rwlock_t;
typedef long pthread_once_t;
typedef unsigned pthread_key_t;
typedef unsigned pthread_mutexattr_t;
typedef int pthread_condattr_t;
typedef struct pthread_attr_t { size_t stack_size; int detach_state; } pthread_attr_t;
#define PTHREAD_MUTEX_INITIALIZER ((pthread_mutex_t)-1)
#define PTHREAD_ERRORCHECK_MUTEX_INITIALIZER ((pthread_mutex_t)-2)
#define PTHREAD_RECURSIVE_MUTEX_INITIALIZER ((pthread_mutex_t)-3)
#define PTHREAD_COND_INITIALIZER ((pthread_cond_t)-1)
#define PTHREAD_RWLOCK_INITIALIZER ((pthread_rwlock_t)-1)
#define PTHREAD_ONCE_INIT 0
#define PTHREAD_MUTEX_NORMAL 0
#define PTHREAD_MUTEX_ERRORCHECK 1
#define PTHREAD_MUTEX_RECURSIVE 2
#define PTHREAD_MUTEX_DEFAULT PTHREAD_MUTEX_NORMAL
#ifdef __cplusplus
extern "C" {
#endif
int pthread_create(pthread_t *t, const pthread_attr_t *a, void *(*f)(void *), void *arg);
int pthread_join(pthread_t t, void **result);
int pthread_detach(pthread_t t);
pthread_t pthread_self(void);
int pthread_equal(pthread_t a, pthread_t b);
int pthread_cancel(pthread_t t);
int pthread_mutexattr_init(pthread_mutexattr_t *a);
int pthread_mutexattr_settype(pthread_mutexattr_t *a, int type);
int pthread_mutexattr_destroy(pthread_mutexattr_t *a);
int pthread_mutex_init(pthread_mutex_t *m, const pthread_mutexattr_t *a);
int pthread_mutex_destroy(pthread_mutex_t *m);
int pthread_mutex_lock(pthread_mutex_t *m);
int pthread_mutex_trylock(pthread_mutex_t *m);
int pthread_mutex_timedlock(pthread_mutex_t *m, const struct timespec *t);
int pthread_mutex_unlock(pthread_mutex_t *m);
int pthread_condattr_init(pthread_condattr_t *a);
int pthread_condattr_setclock(pthread_condattr_t *a, clockid_t clock);
int pthread_condattr_destroy(pthread_condattr_t *a);
int pthread_cond_init(pthread_cond_t *c, const pthread_condattr_t *a);
int pthread_cond_destroy(pthread_cond_t *c);
int pthread_cond_wait(pthread_cond_t *c, pthread_mutex_t *m);
int pthread_cond_timedwait(pthread_cond_t *c, pthread_mutex_t *m, const struct timespec *t);
int pthread_cond_signal(pthread_cond_t *c);
int pthread_cond_broadcast(pthread_cond_t *c);
int pthread_rwlock_rdlock(pthread_rwlock_t *l);
int pthread_rwlock_wrlock(pthread_rwlock_t *l);
int pthread_rwlock_tryrdlock(pthread_rwlock_t *l);
int pthread_rwlock_trywrlock(pthread_rwlock_t *l);
int pthread_rwlock_unlock(pthread_rwlock_t *l);
int pthread_rwlock_init(pthread_rwlock_t *l, const void *a);
int pthread_rwlock_destroy(pthread_rwlock_t *l);
int pthread_once(pthread_once_t *once, void (*f)(void));
int pthread_key_create(pthread_key_t *key, void (*destructor)(void *));
int pthread_key_delete(pthread_key_t key);
void *pthread_getspecific(pthread_key_t key);
int pthread_setspecific(pthread_key_t key, const void *value);
int pthread_num_processors_np(void);
int sched_yield(void);
int clock_gettime(clockid_t clock, struct timespec *tp);
int nanosleep(const struct timespec *t, struct timespec *rest);
#ifdef __cplusplus
}
#endif
