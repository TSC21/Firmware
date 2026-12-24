// pthread on WaitOnAddress. All state lives in the 8 bytes of the object, so a std::mutex, which libstdc++
// never destroys, leaks nothing. A negative value is an unlocked mutex of type -value; a locked one holds
// the owner in bits 32..62, the recursion depth in bits 3..31, the contended flag in bit 2 and the type below.
#include <windows.h>
#include <errno.h>
#include <process.h>
#include <atomic>
#include <pthread.h>

namespace
{
typedef std::atomic<long long> A64;
A64 &a64(intptr_t *p) { return *reinterpret_cast<A64 *>(p); }
long long me() { return static_cast<long long>(GetCurrentThreadId() & 0x7fffffff) << 32; }
long long now_ns(int clock)
{
	if (clock == CLOCK_REALTIME) { FILETIME f; GetSystemTimePreciseAsFileTime(&f); return ((static_cast<long long>(f.dwHighDateTime) << 32 | f.dwLowDateTime) - 116444736000000000LL) * 100; }

	static LARGE_INTEGER q = [] { LARGE_INTEGER x; QueryPerformanceFrequency(&x); return x; }();
	LARGE_INTEGER c;
	QueryPerformanceCounter(&c);
	return c.QuadPart / q.QuadPart * 1000000000LL + c.QuadPart % q.QuadPart * 1000000000LL / q.QuadPart;
}
// true while time is left; ms rounds up so that a wait never ends early
bool left(const timespec *t, int clock, DWORD &ms)
{
	if (!t) { ms = INFINITE; return true; }

	const long long ns = t->tv_sec * 1000000000LL + t->tv_nsec - now_ns(clock);
	ms = ns <= 0 ? 0 : static_cast<DWORD>((ns + 999999) / 1000000);
	return ns > 0;
}
int lock(pthread_mutex_t *m, bool try_only, const timespec *t)
{
	if (t && (t->tv_nsec < 0 || t->tv_nsec >= 1000000000)) { return EINVAL; }

	A64 &a = a64(m);
	long long contended = 0;

	for (;;) {
		long long v = a.load(std::memory_order_relaxed);

		if (v < 0) {
			if (a.compare_exchange_weak(v, me() | contended | -v, std::memory_order_acquire)) { return 0; }

			continue;
		}

		const int type = v & 3;

		if ((v >> 32 << 32) == me()) {
			if (type == 3) { a.fetch_add(8, std::memory_order_relaxed); return 0; }

			if (type == 2 && !try_only) { return EDEADLK; }
		}

		if (try_only) { return EBUSY; }

		if (!(v & 4) && !a.compare_exchange_weak(v, v | 4)) { continue; }

		v |= 4;
		contended = 4;
		DWORD ms;

		if (!left(t, CLOCK_REALTIME, ms)) { return ETIMEDOUT; }

		WaitOnAddress(&a, &v, 8, ms);
	}
}
struct Thread { HANDLE handle; void *(*f)(void *); void *arg; void *result; std::atomic<int> refs; };
thread_local Thread *self = nullptr;
void drop(Thread *t) { if (t->refs.fetch_sub(1) == 1) { if (t->handle) { CloseHandle(t->handle); } delete t; } }
unsigned __stdcall run(void *p)
{
	self = static_cast<Thread *>(p);
	self->result = self->f(self->arg);
	drop(self);
	return 0;
}
}
extern "C" {
int pthread_mutexattr_init(pthread_mutexattr_t *a) { *a = PTHREAD_MUTEX_DEFAULT; return 0; }
int pthread_mutexattr_settype(pthread_mutexattr_t *a, int type) { if (type < 0 || type > 2) { return EINVAL; } *a = type; return 0; }
int pthread_mutexattr_destroy(pthread_mutexattr_t *) { return 0; }
int pthread_mutex_init(pthread_mutex_t *m, const pthread_mutexattr_t *a) { *m = -1 - static_cast<intptr_t>(a ? *a : 0); return 0; }
int pthread_mutex_destroy(pthread_mutex_t *m) { return *m < 0 ? 0 : EBUSY; }
int pthread_mutex_lock(pthread_mutex_t *m) { return lock(m, false, nullptr); }
int pthread_mutex_trylock(pthread_mutex_t *m) { return lock(m, true, nullptr); }
int pthread_mutex_timedlock(pthread_mutex_t *m, const struct timespec *t) { return lock(m, false, t); }
int pthread_mutex_unlock(pthread_mutex_t *m)
{
	A64 &a = a64(m);
	const long long v = a.load(std::memory_order_relaxed);
	const int type = v & 3;

	if (type != 1 && (v < 0 || (v >> 32 << 32) != me())) { return EPERM; }

	if (type == 3 && (v & 0xfffffff8)) { a.fetch_sub(8, std::memory_order_relaxed); return 0; }

	if (a.exchange(-type, std::memory_order_release) & 4) { WakeByAddressSingle(m); }

	return 0;
}
int pthread_condattr_init(pthread_condattr_t *a) { *a = CLOCK_REALTIME; return 0; }
int pthread_condattr_setclock(pthread_condattr_t *a, clockid_t c) { if (c != CLOCK_REALTIME && c != CLOCK_MONOTONIC) { return EINVAL; } *a = c; return 0; }
int pthread_condattr_destroy(pthread_condattr_t *) { return 0; }
// high half: the clock (-1 from the static initialiser means the default); low half: a sequence number
int pthread_cond_init(pthread_cond_t *c, const pthread_condattr_t *a) { *c = static_cast<intptr_t>(a && *a == CLOCK_MONOTONIC ? 1 : 0) << 32; return 0; }
int pthread_cond_destroy(pthread_cond_t *) { return 0; }
int pthread_cond_timedwait(pthread_cond_t *c, pthread_mutex_t *m, const struct timespec *t)
{
	if (t && (t->tv_nsec < 0 || t->tv_nsec >= 1000000000)) { return EINVAL; }

	std::atomic<unsigned> &seq = *reinterpret_cast<std::atomic<unsigned> *>(c);
	const int clock = (reinterpret_cast<int *>(c)[1] == 1) ? CLOCK_MONOTONIC : CLOCK_REALTIME;
	unsigned seen = seq.load(std::memory_order_relaxed);
	pthread_mutex_unlock(m);
	int r = 0; DWORD ms;

	while (seq.load(std::memory_order_acquire) == seen) {
		if (!left(t, clock, ms)) { r = ETIMEDOUT; break; }

		WaitOnAddress(&seq, &seen, 4, ms);
	}

	pthread_mutex_lock(m);
	return r;
}
int pthread_cond_wait(pthread_cond_t *c, pthread_mutex_t *m) { return pthread_cond_timedwait(c, m, nullptr); }
int pthread_cond_signal(pthread_cond_t *c) { reinterpret_cast<std::atomic<unsigned> *>(c)->fetch_add(1, std::memory_order_release); WakeByAddressSingle(c); return 0; }
int pthread_cond_broadcast(pthread_cond_t *c) { reinterpret_cast<std::atomic<unsigned> *>(c)->fetch_add(1, std::memory_order_release); WakeByAddressAll(c); return 0; }
// -1 is free, -2 is held for writing, n > 0 is held by n readers
int pthread_rwlock_init(pthread_rwlock_t *l, const void *) { *l = -1; return 0; }
int pthread_rwlock_destroy(pthread_rwlock_t *) { return 0; }
int pthread_rwlock_tryrdlock(pthread_rwlock_t *l) { long long v = a64(l); while (v != -2) { if (a64(l).compare_exchange_weak(v, v < 0 ? 1 : v + 1)) { return 0; } } return EBUSY; }
int pthread_rwlock_trywrlock(pthread_rwlock_t *l) { long long v = -1; return a64(l).compare_exchange_strong(v, -2) ? 0 : EBUSY; }
int pthread_rwlock_rdlock(pthread_rwlock_t *l) { while (pthread_rwlock_tryrdlock(l)) { long long w = -2; WaitOnAddress(l, &w, 8, INFINITE); } return 0; }
int pthread_rwlock_wrlock(pthread_rwlock_t *l) { while (pthread_rwlock_trywrlock(l)) { long long v = a64(l); if (v != -1) { WaitOnAddress(l, &v, 8, INFINITE); } } return 0; }
int pthread_rwlock_unlock(pthread_rwlock_t *l) { long long v = a64(l); while (!a64(l).compare_exchange_weak(v, v == -2 || v == 1 ? -1 : v - 1)) {} WakeByAddressAll(l); return 0; }
int pthread_once(pthread_once_t *o, void (*f)(void))
{
	std::atomic<long> &a = *reinterpret_cast<std::atomic<long> *>(o);

	for (;;) {
		long v = a.load(std::memory_order_acquire);

		if (v == 2) { return 0; }

		if (v == 0) { if (a.compare_exchange_strong(v, 1)) { f(); a.store(2, std::memory_order_release); WakeByAddressAll(o); return 0; } continue; }

		WaitOnAddress(o, &v, sizeof(v), INFINITE);
	}
}
int pthread_key_create(pthread_key_t *k, void (*d)(void *)) { const DWORD i = FlsAlloc(reinterpret_cast<PFLS_CALLBACK_FUNCTION>(reinterpret_cast<void *>(d))); if (i == FLS_OUT_OF_INDEXES) { return EAGAIN; } *k = i; return 0; }
int pthread_key_delete(pthread_key_t k) { return FlsFree(k) ? 0 : EINVAL; }
void *pthread_getspecific(pthread_key_t k) { const DWORD e = GetLastError(); void *v = FlsGetValue(k); SetLastError(e); return v; }
int pthread_setspecific(pthread_key_t k, const void *v) { return FlsSetValue(k, const_cast<void *>(v)) ? 0 : EINVAL; }
int pthread_create(pthread_t *out, const pthread_attr_t *a, void *(*f)(void *), void *arg)
{
	Thread *t = new Thread{nullptr, f, arg, nullptr, {2}};
	t->handle = reinterpret_cast<HANDLE>(_beginthreadex(nullptr, a ? static_cast<unsigned>(a->stack_size) : 0, run, t, CREATE_SUSPENDED | STACK_SIZE_PARAM_IS_A_RESERVATION, nullptr));

	if (!t->handle) { delete t; return EAGAIN; }

	*out = reinterpret_cast<pthread_t>(t);
	ResumeThread(t->handle);
	return 0;
}
int pthread_join(pthread_t p, void **result)
{
	Thread *t = reinterpret_cast<Thread *>(p);

	if (t == self) { return EDEADLK; }

	WaitForSingleObject(t->handle, INFINITE);

	if (result) { *result = t->result; }

	drop(t);
	return 0;
}
int pthread_detach(pthread_t p) { drop(reinterpret_cast<Thread *>(p)); return 0; }
pthread_t pthread_self(void) { if (!self) { self = new Thread{nullptr, nullptr, nullptr, nullptr, {1}}; } return reinterpret_cast<pthread_t>(self); }
int pthread_equal(pthread_t a, pthread_t b) { return a == b; }
int pthread_cancel(pthread_t) { return ENOTSUP; }
int pthread_num_processors_np(void) { return static_cast<int>(GetActiveProcessorCount(ALL_PROCESSOR_GROUPS)); }
int sched_yield(void) { SwitchToThread(); return 0; }
int clock_gettime(clockid_t c, struct timespec *tp) { if (c != CLOCK_REALTIME && c != CLOCK_MONOTONIC) { errno = EINVAL; return -1; } const long long n = now_ns(c); tp->tv_sec = n / 1000000000; tp->tv_nsec = static_cast<long>(n % 1000000000); return 0; }
int nanosleep(const struct timespec *t, struct timespec *) { const long long end = now_ns(CLOCK_MONOTONIC) + t->tv_sec * 1000000000LL + t->tv_nsec; long long l; while ((l = end - now_ns(CLOCK_MONOTONIC)) > 0) { Sleep(static_cast<DWORD>((l + 999999) / 1000000)); } return 0; }
}
