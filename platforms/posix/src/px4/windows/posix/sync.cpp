/****************************************************************************
 *
 *   Copyright (c) 2026 PX4 Development Team. All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 *
 * 1. Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 * 2. Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in
 *    the documentation and/or other materials provided with the
 *    distribution.
 * 3. Neither the name PX4 nor the names of its contributors may be
 *    used to endorse or promote products derived from this software
 *    without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS
 * "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT
 * LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS
 * FOR A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE
 * COPYRIGHT OWNER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT,
 * INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING,
 * BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS
 * OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED
 * AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT
 * LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN
 * ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE
 * POSSIBILITY OF SUCH DAMAGE.
 *
 ****************************************************************************/

/**
 * @file sync.cpp
 *
 * Mutexes, condition variables, semaphores, read-write locks, barriers, spin locks and once.
 *
 *
 * The queues
 *
 * An object has 64 bits, because libstdc++ was compiled with that size. They hold its state and one
 * flag, WAITING: some thread is in a queue for this object. The queues themselves are in a table that
 * the address of the object leads to. Each one has an SRWLOCK and a list of sleepers in the order of
 * their arrival, for all objects that share it.
 *
 * A thread that has to wait puts a Sleeper, which is on its own stack, into the queue. Under the lock
 * of the queue it looks at the object once more and sets WAITING. Whoever changes an object in a way
 * that a sleeper waits for finds WAITING and takes the lock as well. So one of the two sees the other,
 * and no wake-up is lost.
 *
 * To wake a sleeper means, under the lock, to take it out of the queue and to set `woken`. This is
 * the last access to the sleeper, whose function may return at any time from then on. A sleeper
 * that gives up, because of its deadline, a signal or a cancellation, takes the lock and looks at
 * `woken` again. If it has been woken in the meantime, the wake-up counts: it is never lost.
 *
 * It follows that:
 *  - A sleeper wakes up only if somebody has chosen it. pthread_cond_wait() has no spurious wake-ups,
 *    and px4_sem_wait() relies on that, because it has no loop around it.
 *  - The last access to an object is before its sleepers can run. A thread that has come out of
 *    pthread_mutex_lock(), sem_wait(), pthread_cond_wait() or pthread_barrier_wait() may destroy the
 *    object and free its memory, even if the thread that has woken it is still in its call.
 *
 * Handlers of signals run while a thread waits, and then it goes on waiting. It stays in the queue in
 * the meantime. Locks of queues are held for a few memory accesses, and never two at once.
 */

#include "thread.h"

#include <errno.h>
#include <limits.h>
#include <semaphore.h>
#include <time.h>

namespace px4_posix
{
namespace threads
{
namespace
{

typedef std::atomic<int64_t> Word;

template<typename Object>
Word &word_of(Object *object)
{
	static_assert(sizeof(Object) == sizeof(Word) && Word::is_always_lock_free, "the object is one word");
	return *reinterpret_cast<Word *>(object);
}

constexpr int64_t DESTROYED = INT64_MIN;
constexpr Deadline PASSED{CLOCK_MONOTONIC, 0};

struct Sleeper {
	Sleeper(const void *waits_for, Thread &waiting_thread) : object(waits_for), thread(waiting_thread) {}

	const void *const object;
	Thread &thread;
	bool writer{false}; ///< for read-write locks
	std::atomic<bool> woken{false};
	Sleeper *next{nullptr};
	Sleeper *previous{nullptr};
};

class alignas(64) Queue
{
public:
	SRWLOCK lock = SRWLOCK_INIT;

	// The caller holds the lock

	void append(Sleeper &sleeper)
	{
		sleeper.previous = _last;
		(_last ? _last->next : _first) = &sleeper;
		_last = &sleeper;
	}

	void remove(Sleeper &sleeper)
	{
		(sleeper.previous ? sleeper.previous->next : _first) = sleeper.next;
		(sleeper.next ? sleeper.next->previous : _last) = sleeper.previous;
	}

	/** The sleeper that waits for the object since the longest time, or the next one after `after`. */
	Sleeper *find(const void *object, const Sleeper *after = nullptr) const
	{
		Sleeper *sleeper = after ? after->next : _first;

		while (sleeper && sleeper->object != object) {
			sleeper = sleeper->next;
		}

		return sleeper;
	}

	/** Wakes a sleeper. The caller rings its bell, best after the lock is free. */
	Thread &wake(Sleeper &sleeper)
	{
		remove(sleeper);
		Thread &thread = sleeper.thread;
		sleeper.woken.store(true, std::memory_order_release); // the sleeper may be gone from here on
		return thread;
	}

	void wake_all(const void *object)
	{
		while (Sleeper *sleeper = find(object)) {
			wake(*sleeper).bell.ring();
		}
	}

private:
	Sleeper *_first{nullptr};
	Sleeper *_last{nullptr};
};

Queue queues[256];

Queue &queue_of(const void *object)
{
	// Neighbours differ in the low bits, the multiplication spreads them over the high ones
	return queues[reinterpret_cast<uintptr_t>(object) * 0x9E3779B97F4A7C15 >> 56];
}

/** What may end the wait of a sleeper besides being woken and its deadline. */
enum class Ends {
	nothing,        ///< mutexes, read-write locks, barriers, once
	cancellation,   ///< condition variables
	also_signals    ///< semaphores
};

/**
 * Blocks the calling thread until its sleeper, which is in the queue, is woken.
 *
 * @return 0 if it was woken. Otherwise the sleeper has left the queue, and the result is ETIMEDOUT,
 *         EINTR after a signal handler, or ECANCELED if the caller has to end the thread
 */
int sleep_in(Queue &queue, Sleeper &sleeper, const Deadline &deadline, Ends ends)
{
	Thread &self = sleeper.thread;
	int result = 0;

	while (!result) {
		const uint32_t seen = self.bell.news();

		if (sleeper.woken.load(std::memory_order_acquire)) {
			return 0;
		}

		if (ends != Ends::nothing && is_cancelled(self)) {
			result = ECANCELED;

		} else if (run_signal_handlers(self) == Handled::interrupting && ends == Ends::also_signals) {
			result = EINTR;

		} else if (has_passed(deadline)) {
			result = ETIMEDOUT;

		} else {
			self.bell.wait(seen, deadline);
		}
	}

	Locked guard(queue.lock);

	if (sleeper.woken.load(std::memory_order_relaxed)) {
		return 0;
	}

	queue.remove(sleeper);
	return result;
}

// Mutexes
//
// A mutex that is free holds ~attributes, a negative number, so that the initialisers -1, -2 and -3
// of winpthreads are free mutexes of the types 0, 1 and 2. A mutex that is held has the id of its
// owner in the upper half and its attributes in the lowest byte, which makes a positive number. The
// three bytes between them count how often a recursive mutex is locked again. Memory that is only
// zeroed is a free mutex of the normal type.
//
//   free -> held       compare and swap by the thread that locks (acquire)
//   held -> free       compare and swap by the owner if nobody waits, otherwise under the lock of the
//                      queue, where it also wakes the thread that waits longest (release)
//   WAITING is set     under the lock of the queue, while the mutex is held
//   WAITING is removed under the lock of the queue, by an owner who finds no other sleeper
//
// A thread that was woken does not own the mutex: it tries again, and a thread that comes by at the
// right time may be faster. Handing the mutex over would make every contended lock wait for a
// context switch. As WAITING stays while others are in the queue, the next unlock wakes the next one.

constexpr int64_t TYPE = 3;                      // PTHREAD_MUTEX_NORMAL, _ERRORCHECK, _RECURSIVE
constexpr int64_t ROBUST = 1 << 2;
constexpr int64_t OWNER_DIED = 1 << 3;           // nobody has called pthread_mutex_consistent() since
constexpr int64_t NOT_RECOVERABLE = 1 << 4;
constexpr int64_t WAITING = 1 << 5;
constexpr int64_t ATTRIBUTES = 0xff;
constexpr int64_t LOCKED_AGAIN = 1 << 8;         // one more lock of a recursive mutex
constexpr int64_t LOCKED_AGAIN_MAX = 0xffffff00;

bool is_free(int64_t state) { return state <= 0; }

int64_t attributes_of(int64_t state) { return (state < 0 ? ~state : state) & ATTRIBUTES; }

int64_t this_owner() { return static_cast<int64_t>(GetCurrentThreadId() & 0x7fffffff) << 32; }

bool is_owned(int64_t state, int64_t owner) { return state >> 32 == owner >> 32; }

/** Notes in the record that the calling thread holds a robust mutex, or that it does no longer. */
bool exchange_robust(Thread &self, pthread_mutex_t *old_entry, pthread_mutex_t *new_entry)
{
	for (pthread_mutex_t *&entry : self.robust) {
		if (entry == old_entry) {
			entry = new_entry;
			return true;
		}
	}

	return false;
}

enum class Lock { wait, try_only };

int lock_mutex(pthread_mutex_t *mutex, Lock how, const Deadline &deadline)
{
	Word &word = word_of(mutex);
	const int64_t owner = this_owner();
	int64_t state = word.load(std::memory_order_relaxed);
	int spins = 0;

	for (;;) {
		if (is_free(state)) {
			const int64_t attributes = attributes_of(state);

			if (state == DESTROYED) {
				return EINVAL;
			}

			if (attributes & NOT_RECOVERABLE) {
				return ENOTRECOVERABLE;
			}

			if ((attributes & ROBUST) && !exchange_robust(current(), nullptr, mutex)) {
				return EAGAIN;
			}

			if (word.compare_exchange_strong(state, owner | attributes, std::memory_order_acquire, std::memory_order_relaxed)) {
				return attributes & OWNER_DIED ? EOWNERDEAD : 0;
			}

			if (attributes & ROBUST) {
				exchange_robust(current(), mutex, nullptr);
			}

			continue;
		}

		if (is_owned(state, owner)) {
			if ((state & TYPE) == PTHREAD_MUTEX_RECURSIVE) {
				if ((state & LOCKED_AGAIN_MAX) == LOCKED_AGAIN_MAX) {
					return EAGAIN;
				}

				word.fetch_add(LOCKED_AGAIN, std::memory_order_relaxed);
				return 0;
			}

			if ((state & TYPE) == PTHREAD_MUTEX_ERRORCHECK && how == Lock::wait) {
				return EDEADLK;
			}
		}

		if (how == Lock::try_only) {
			return EBUSY;
		}

		if (!(state & WAITING) && spins < 100) { // most owners are done in less time than a context switch takes
			spins++;
			YieldProcessor();
			state = word.load(std::memory_order_relaxed);
			continue;
		}

		Sleeper sleeper(mutex, current());
		Queue &queue = queue_of(mutex);
		{
			Locked guard(queue.lock);
			state = word.load(std::memory_order_relaxed);

			if (is_free(state) || (!(state & WAITING)
					       && !word.compare_exchange_strong(state, state | WAITING, std::memory_order_relaxed))) {
				continue;
			}

			queue.append(sleeper);
		}

		if (const int result = sleep_in(queue, sleeper, deadline, Ends::nothing)) {
			return result;
		}

		state = word.load(std::memory_order_relaxed);
	}
}

/** The owner frees a mutex and wakes a thread that waits for it. */
void free_mutex(pthread_mutex_t *mutex, int64_t state, int64_t new_attributes)
{
	Word &word = word_of(mutex);
	new_attributes &= ~WAITING;

	while (!(state & WAITING)) {
		if (word.compare_exchange_weak(state, ~new_attributes, std::memory_order_release, std::memory_order_relaxed)) {
			return;
		}
	}

	Queue &queue = queue_of(mutex);
	Thread *next = nullptr;
	{
		Locked guard(queue.lock);
		Sleeper *first = queue.find(mutex);

		if (new_attributes & NOT_RECOVERABLE) {
			word.store(~new_attributes, std::memory_order_release);
			queue.wake_all(mutex);

		} else {
			const bool others = first && queue.find(mutex, first);
			word.store(~(others ? new_attributes | WAITING : new_attributes), std::memory_order_release);

			if (first) {
				next = &queue.wake(*first);
			}
		}
	}

	if (next) {
		next->bell.ring();
	}
}

/** Whether pthread_mutex_unlock() refuses, because the calling thread is not the owner. */
bool is_foreign(int64_t state)
{
	// Unlocking a normal mutex of another thread is undefined in POSIX. It works, as on Linux
	return is_free(state) || ((state & (TYPE | ROBUST)) != PTHREAD_MUTEX_NORMAL && !is_owned(state, this_owner()));
}

} // namespace

void abandon_robust_mutexes(Thread &self)
{
	for (pthread_mutex_t *&mutex : self.robust) {
		if (mutex) {
			const int64_t state = word_of(mutex).load(std::memory_order_relaxed);
			free_mutex(mutex, state, attributes_of(state) | OWNER_DIED);
			mutex = nullptr;
		}
	}
}

} // namespace threads
} // namespace px4_posix

using namespace px4_posix;
using namespace px4_posix::threads;

int pthread_mutex_init(pthread_mutex_t *mutex, const pthread_mutexattr_t *attr)
{
	word_of(mutex).store(~static_cast<int64_t>(attr ? *attr : PTHREAD_MUTEX_DEFAULT), std::memory_order_relaxed);
	return 0;
}

int pthread_mutex_destroy(pthread_mutex_t *mutex)
{
	const int64_t state = word_of(mutex).load(std::memory_order_relaxed);

	if (!is_free(state)) {
		return EBUSY;
	}

	word_of(mutex).store(DESTROYED, std::memory_order_relaxed);
	return state == DESTROYED ? EINVAL : 0;
}

int pthread_mutex_lock(pthread_mutex_t *mutex) { return lock_mutex(mutex, Lock::wait, NEVER); }

int pthread_mutex_trylock(pthread_mutex_t *mutex) { return lock_mutex(mutex, Lock::try_only, NEVER); }

int pthread_mutex_clocklock(pthread_mutex_t *mutex, clockid_t clock, const struct timespec *deadline)
{
	// POSIX: a time that is not valid does not matter if the mutex is free
	const bool valid = can_wait_for(clock) && is_valid(deadline);
	const int result = lock_mutex(mutex, Lock::wait, valid ? deadline_at(clock, *deadline) : PASSED);
	return result == ETIMEDOUT && !valid ? EINVAL : result;
}

int pthread_mutex_timedlock(pthread_mutex_t *mutex, const struct timespec *deadline)
{
	return pthread_mutex_clocklock(mutex, CLOCK_REALTIME, deadline);
}

int pthread_mutex_unlock(pthread_mutex_t *mutex)
{
	Word &word = word_of(mutex);
	const int64_t state = word.load(std::memory_order_relaxed);
	int64_t attributes = attributes_of(state);

	if (is_foreign(state)) {
		return EPERM;
	}

	if (state & LOCKED_AGAIN_MAX) {
		word.fetch_sub(LOCKED_AGAIN, std::memory_order_relaxed);
		return 0;
	}

	if (attributes & ROBUST) {
		exchange_robust(current(), mutex, nullptr);

		if (attributes & OWNER_DIED) { // and the state it protects has not been repaired
			attributes = (attributes & ~OWNER_DIED) | NOT_RECOVERABLE;
		}
	}

	free_mutex(mutex, state, attributes);
	return 0;
}

int pthread_mutex_consistent(pthread_mutex_t *mutex)
{
	Word &word = word_of(mutex);
	const int64_t state = word.load(std::memory_order_relaxed);

	if (is_free(state) || !(state & OWNER_DIED) || !is_owned(state, this_owner())) {
		return EINVAL;
	}

	word.fetch_and(~OWNER_DIED, std::memory_order_relaxed);
	return 0;
}

int pthread_mutexattr_init(pthread_mutexattr_t *attr)
{
	*attr = PTHREAD_MUTEX_DEFAULT;
	return 0;
}

int pthread_mutexattr_destroy(pthread_mutexattr_t *) { return 0; }

int pthread_mutexattr_gettype(const pthread_mutexattr_t *attr, int *type)
{
	*type = *attr & TYPE;
	return 0;
}

int pthread_mutexattr_settype(pthread_mutexattr_t *attr, int type)
{
	if (type != PTHREAD_MUTEX_NORMAL && type != PTHREAD_MUTEX_ERRORCHECK && type != PTHREAD_MUTEX_RECURSIVE) {
		return EINVAL;
	}

	*attr = (*attr & ROBUST) | type;
	return 0;
}

int pthread_mutexattr_getrobust(const pthread_mutexattr_t *attr, int *robust)
{
	*robust = *attr & ROBUST ? PTHREAD_MUTEX_ROBUST : PTHREAD_MUTEX_STALLED;
	return 0;
}

int pthread_mutexattr_setrobust(pthread_mutexattr_t *attr, int robust)
{
	if (robust != PTHREAD_MUTEX_STALLED && robust != PTHREAD_MUTEX_ROBUST) {
		return EINVAL;
	}

	*attr = (*attr & TYPE) | (robust == PTHREAD_MUTEX_ROBUST ? ROBUST : 0);
	return 0;
}

int pthread_mutexattr_getprotocol(const pthread_mutexattr_t *, int *protocol)
{
	*protocol = PTHREAD_PRIO_NONE;
	return 0;
}

int pthread_mutexattr_setprotocol(pthread_mutexattr_t *, int protocol)
{
	if (protocol == PTHREAD_PRIO_INHERIT || protocol == PTHREAD_PRIO_PROTECT) {
		return ENOTSUP; // Windows has no priority inheritance for locks in user mode
	}

	return protocol == PTHREAD_PRIO_NONE ? 0 : EINVAL;
}

// Condition variables
//
// The word has the clock of pthread_cond_timedwait() and WAITING. The queue is the rest of the state:
// a signal takes the first sleeper out of it. The initialiser -1 stands for 0.
//
// A thread enters the queue before it unlocks the mutex. So a thread that locks the mutex later, and
// changes what the first one waits for, finds it in the queue.

namespace px4_posix
{
namespace threads
{
namespace
{

constexpr int64_t ON_CLOCK_MONOTONIC = 1 << 0;

int64_t initial_as_zero(int64_t state) { return state == -1 ? 0 : state; }

int wait_cond(pthread_cond_t *cond, pthread_mutex_t *mutex, const Deadline &deadline)
{
	Thread &self = current();
	pthread_testcancel();

	if (is_foreign(word_of(mutex).load(std::memory_order_relaxed))) {
		return EPERM;
	}

	Sleeper sleeper(cond, self);
	Queue &queue = queue_of(cond);
	{
		Locked guard(queue.lock);
		const int64_t state = initial_as_zero(word_of(cond).load(std::memory_order_relaxed));

		if (state == DESTROYED) {
			return EINVAL;
		}

		word_of(cond).store(state | WAITING, std::memory_order_relaxed);
		queue.append(sleeper);
	}
	pthread_mutex_unlock(mutex);
	const int result = sleep_in(queue, sleeper, deadline, Ends::cancellation);
	const int locked = pthread_mutex_lock(mutex); // also before the cleanup handlers of a cancelled thread

	if (result == ECANCELED) {
		exit_thread(self, PTHREAD_CANCELED);
	}

	return locked ? locked : result;
}

int wake_cond(pthread_cond_t *cond, bool all)
{
	Word &word = word_of(cond);

	// A thread whose wait the caller knows of has set WAITING before it unlocked the mutex
	if (!(initial_as_zero(word.load(std::memory_order_relaxed)) & WAITING)) {
		return 0;
	}

	Queue &queue = queue_of(cond);
	Thread *chosen = nullptr;
	{
		Locked guard(queue.lock);
		Sleeper *first = queue.find(cond);

		if (all || !first || !queue.find(cond, first)) {
			word.fetch_and(~WAITING, std::memory_order_relaxed);
		}

		if (all) {
			queue.wake_all(cond);

		} else if (first) {
			chosen = &queue.wake(*first);
		}
	}

	if (chosen) {
		chosen->bell.ring();
	}

	return 0;
}

} // namespace
} // namespace threads
} // namespace px4_posix

int pthread_cond_init(pthread_cond_t *cond, const pthread_condattr_t *attr)
{
	word_of(cond).store(attr && *attr == CLOCK_MONOTONIC ? ON_CLOCK_MONOTONIC : 0, std::memory_order_relaxed);
	return 0;
}

int pthread_cond_destroy(pthread_cond_t *cond)
{
	Locked guard(queue_of(cond).lock);

	if (queue_of(cond).find(cond)) {
		return EBUSY;
	}

	word_of(cond).store(DESTROYED, std::memory_order_relaxed);
	return 0;
}

int pthread_cond_wait(pthread_cond_t *cond, pthread_mutex_t *mutex) { return wait_cond(cond, mutex, NEVER); }

int pthread_cond_clockwait(pthread_cond_t *cond, pthread_mutex_t *mutex, clockid_t clock, const struct timespec *deadline)
{
	if (!can_wait_for(clock) || !is_valid(deadline)) {
		return EINVAL;
	}

	return wait_cond(cond, mutex, deadline_at(clock, *deadline));
}

int pthread_cond_timedwait(pthread_cond_t *cond, pthread_mutex_t *mutex, const struct timespec *deadline)
{
	const int64_t state = initial_as_zero(word_of(cond).load(std::memory_order_relaxed));
	return pthread_cond_clockwait(cond, mutex, state & ON_CLOCK_MONOTONIC ? CLOCK_MONOTONIC : CLOCK_REALTIME, deadline);
}

int pthread_cond_signal(pthread_cond_t *cond) { return wake_cond(cond, false); }

int pthread_cond_broadcast(pthread_cond_t *cond) { return wake_cond(cond, true); }

int pthread_condattr_init(pthread_condattr_t *attr)
{
	*attr = CLOCK_REALTIME;
	return 0;
}

int pthread_condattr_destroy(pthread_condattr_t *) { return 0; }

int pthread_condattr_getclock(const pthread_condattr_t *attr, clockid_t *clock)
{
	*clock = *attr;
	return 0;
}

int pthread_condattr_setclock(pthread_condattr_t *attr, clockid_t clock)
{
	if (!can_wait_for(clock)) {
		return EINVAL;
	}

	*attr = clock;
	return 0;
}

// Semaphores
//
// The word has the value and SEM_WAITING, which is set only while the value is 0. sem_post() gives its
// unit to the thread that waits longest and leaves the value at 0. So nobody else can take the unit,
// and threads get units in the order in which they came.

namespace px4_posix
{
namespace threads
{
namespace
{

constexpr int64_t SEM_VALUE = SEM_VALUE_MAX;
constexpr int64_t SEM_WAITING = static_cast<int64_t>(1) << 32;

/** Takes a unit. Returns 0 or an error number. */
int take(sem_t *semaphore, Lock how, const Deadline &deadline)
{
	Word &word = word_of(semaphore);
	int64_t state = word.load(std::memory_order_relaxed);

	for (;;) {
		if (state == DESTROYED) {
			return EINVAL;
		}

		if (state & SEM_VALUE) {
			if (word.compare_exchange_weak(state, state - 1, std::memory_order_acquire, std::memory_order_relaxed)) {
				return 0;
			}

			continue;
		}

		if (how == Lock::try_only) {
			return EAGAIN;
		}

		Sleeper sleeper(semaphore, current());
		Queue &queue = queue_of(semaphore);
		{
			Locked guard(queue.lock);
			state = word.load(std::memory_order_relaxed);

			if (state != SEM_WAITING && (state != 0
						     || !word.compare_exchange_strong(state, SEM_WAITING, std::memory_order_relaxed))) {
				continue;
			}

			queue.append(sleeper);
		}
		return sleep_in(queue, sleeper, deadline, Ends::also_signals);
	}
}

int wait_semaphore(sem_t *semaphore, const Deadline &deadline)
{
	pthread_testcancel();
	const int error = take(semaphore, Lock::wait, deadline);

	if (error == ECANCELED) {
		exit_thread(current(), PTHREAD_CANCELED);
	}

	return error ? fail_with(error) : 0;
}

} // namespace
} // namespace threads
} // namespace px4_posix

int sem_init(sem_t *semaphore, int pshared, unsigned int value)
{
	if (value > SEM_VALUE_MAX) {
		return fail_with(EINVAL);
	}

	if (pshared) {
		return fail_with(ENOSYS); // WaitOnAddress() works within one process
	}

	word_of(semaphore).store(value, std::memory_order_relaxed);
	return 0;
}

int sem_destroy(sem_t *semaphore)
{
	Locked guard(queue_of(semaphore).lock);

	if (word_of(semaphore).load(std::memory_order_relaxed) == DESTROYED) {
		return fail_with(EINVAL);
	}

	if (queue_of(semaphore).find(semaphore)) {
		return fail_with(EBUSY);
	}

	word_of(semaphore).store(DESTROYED, std::memory_order_relaxed);
	return 0;
}

int sem_wait(sem_t *semaphore) { return wait_semaphore(semaphore, NEVER); }

int sem_clockwait(sem_t *semaphore, clockid_t clock, const struct timespec *deadline)
{
	// POSIX: a time that is not valid does not matter if the semaphore is available
	const bool valid = can_wait_for(clock) && is_valid(deadline);
	const int result = wait_semaphore(semaphore, valid ? deadline_at(clock, *deadline) : PASSED);
	return result && errno == ETIMEDOUT && !valid ? fail_with(EINVAL) : result;
}

int sem_timedwait(sem_t *semaphore, const struct timespec *deadline)
{
	return sem_clockwait(semaphore, CLOCK_REALTIME, deadline);
}

int sem_trywait(sem_t *semaphore)
{
	const int error = take(semaphore, Lock::try_only, NEVER);
	return error ? fail_with(error) : 0;
}

int sem_post(sem_t *semaphore)
{
	Word &word = word_of(semaphore);
	int64_t state = word.load(std::memory_order_relaxed);

	for (;;) {
		if (state == DESTROYED) {
			return fail_with(EINVAL);
		}

		if (state & SEM_WAITING) {
			Queue &queue = queue_of(semaphore);
			Thread *chosen = nullptr;
			{
				Locked guard(queue.lock);
				Sleeper *first = queue.find(semaphore);

				if (!first || !queue.find(semaphore, first)) {
					state = word.fetch_and(~SEM_WAITING, std::memory_order_relaxed) & ~SEM_WAITING;
				}

				if (first) {
					chosen = &queue.wake(*first);
				}
			}

			if (chosen) {
				chosen->bell.ring();
				return 0;
			}

			continue; // all who waited have given up
		}

		if (state == SEM_VALUE_MAX) {
			return fail_with(EOVERFLOW);
		}

		if (word.compare_exchange_weak(state, state + 1, std::memory_order_release, std::memory_order_relaxed)) {
			return 0;
		}
	}
}

int sem_getvalue(sem_t *semaphore, int *value)
{
	const int64_t state = word_of(semaphore).load(std::memory_order_relaxed);

	if (state == DESTROYED) {
		return fail_with(EINVAL);
	}

	*value = static_cast<int>(state & SEM_VALUE);
	return 0;
}

// Read-write locks
//
// The word has the number of threads that read, SLEEPERS above it, and in the upper half the id of the
// thread that writes. The initialiser -1 stands for 0.
//
// Readers come first, as in glibc: a thread that reads may lock again for reading while a writer waits,
// because POSIX allows a thread several read locks. So a reader waits for a writer only, and as long
// as somebody reads, the queue has writers only.
//
// The thread that unlocks hands the lock over: it writes the new holders into the word before it wakes
// them. A thread that was woken holds the lock.

namespace px4_posix
{
namespace threads
{
namespace
{

constexpr int64_t READERS = 0x0fffffff;
constexpr int64_t SLEEPERS = 1 << 30;

int64_t writer_id(DWORD system_id) { return static_cast<int64_t>(system_id & 0x7fffffff) << 32; }

bool is_writing(int64_t state) { return state >> 32 != 0; }

int lock_rwlock(pthread_rwlock_t *lock, bool writer, Lock how, const Deadline &deadline)
{
	Word &word = word_of(lock);
	const int64_t me = writer_id(GetCurrentThreadId());
	int64_t raw = word.load(std::memory_order_relaxed);

	for (;;) {
		const int64_t state = initial_as_zero(raw);

		if (state == DESTROYED) {
			return EINVAL;
		}

		if (writer ? (state & ~SLEEPERS) == 0 : !is_writing(state)) {
			if (!writer && (state & READERS) == READERS) {
				return EAGAIN;
			}

			if (word.compare_exchange_weak(raw, writer ? state | me : state + 1,
						       std::memory_order_acquire, std::memory_order_relaxed)) {
				return 0;
			}

			continue;
		}

		if (how == Lock::try_only) {
			return EBUSY;
		}

		if (is_owned(state, me)) {
			return EDEADLK;
		}

		Sleeper sleeper(lock, current());
		sleeper.writer = writer;
		Queue &queue = queue_of(lock);
		{
			Locked guard(queue.lock);

			// Only if the lock is still as it was above
			if (!word.compare_exchange_strong(raw, state | SLEEPERS, std::memory_order_relaxed)) {
				continue;
			}

			queue.append(sleeper);
		}
		return sleep_in(queue, sleeper, deadline, Ends::nothing);
	}
}

int lock_rwlock_until(pthread_rwlock_t *lock, bool writer, clockid_t clock, const struct timespec *deadline)
{
	const bool valid = can_wait_for(clock) && is_valid(deadline);
	const int result = lock_rwlock(lock, writer, Lock::wait, valid ? deadline_at(clock, *deadline) : PASSED);
	return result == ETIMEDOUT && !valid ? EINVAL : result;
}

/** Gives a lock that nobody else can change to the first sleeper, and if this one reads, to all who want to read. */
void hand_over_rwlock(pthread_rwlock_t *lock, Queue &queue)
{
	Sleeper *const first = queue.find(lock);
	const bool to_writer = first && first->writer;
	int64_t state = to_writer ? writer_id(first->thread.system_id) : 0;

	for (Sleeper *sleeper = first; sleeper; sleeper = queue.find(lock, sleeper)) {
		if (!to_writer && !sleeper->writer) {
			state++;

		} else if (sleeper != first) {
			state |= SLEEPERS; // somebody stays
		}
	}

	word_of(lock).store(state, std::memory_order_release);

	for (Sleeper *sleeper = first; sleeper;) {
		Sleeper *next = to_writer ? nullptr : queue.find(lock, sleeper);

		if (sleeper->writer == to_writer) {
			queue.wake(*sleeper).bell.ring();
		}

		sleeper = next;
	}
}

} // namespace
} // namespace threads
} // namespace px4_posix

int pthread_rwlock_init(pthread_rwlock_t *lock, const pthread_rwlockattr_t *)
{
	word_of(lock).store(0, std::memory_order_relaxed);
	return 0;
}

int pthread_rwlock_destroy(pthread_rwlock_t *lock)
{
	if (initial_as_zero(word_of(lock).load(std::memory_order_relaxed)) & ~SLEEPERS) {
		return EBUSY;
	}

	word_of(lock).store(DESTROYED, std::memory_order_relaxed);
	return 0;
}

int pthread_rwlock_rdlock(pthread_rwlock_t *lock) { return lock_rwlock(lock, false, Lock::wait, NEVER); }
int pthread_rwlock_wrlock(pthread_rwlock_t *lock) { return lock_rwlock(lock, true, Lock::wait, NEVER); }
int pthread_rwlock_tryrdlock(pthread_rwlock_t *lock) { return lock_rwlock(lock, false, Lock::try_only, NEVER); }
int pthread_rwlock_trywrlock(pthread_rwlock_t *lock) { return lock_rwlock(lock, true, Lock::try_only, NEVER); }

int pthread_rwlock_clockrdlock(pthread_rwlock_t *lock, clockid_t clock, const struct timespec *deadline)
{
	return lock_rwlock_until(lock, false, clock, deadline);
}

int pthread_rwlock_clockwrlock(pthread_rwlock_t *lock, clockid_t clock, const struct timespec *deadline)
{
	return lock_rwlock_until(lock, true, clock, deadline);
}

int pthread_rwlock_timedrdlock(pthread_rwlock_t *lock, const struct timespec *deadline)
{
	return lock_rwlock_until(lock, false, CLOCK_REALTIME, deadline);
}

int pthread_rwlock_timedwrlock(pthread_rwlock_t *lock, const struct timespec *deadline)
{
	return lock_rwlock_until(lock, true, CLOCK_REALTIME, deadline);
}

int pthread_rwlock_unlock(pthread_rwlock_t *lock)
{
	Word &word = word_of(lock);
	const int64_t me = writer_id(GetCurrentThreadId());
	int64_t state = word.load(std::memory_order_relaxed);

	for (;;) {
		if (state < 0 || !(state & ~SLEEPERS) || (is_writing(state) && !is_owned(state, me))) {
			return EPERM;
		}

		const bool last = is_writing(state) || (state & READERS) == 1;

		if (!last || !(state & SLEEPERS)) {
			if (word.compare_exchange_weak(state, last ? 0 : state - 1, std::memory_order_release, std::memory_order_relaxed)) {
				return 0;
			}

			continue;
		}

		Queue &queue = queue_of(lock);
		Locked guard(queue.lock);

		// While there are only readers, another one may come in. The id of a writer keeps everybody out
		if (is_writing(state) || word.compare_exchange_strong(state, me | SLEEPERS, std::memory_order_acq_rel,
				std::memory_order_relaxed)) {
			hand_over_rwlock(lock, queue);
			return 0;
		}
	}
}

// Barriers
//
// The word has the number of threads that the barrier waits for, and above it how many have arrived.
// It only changes under the lock of the queue. The last thread to arrive wakes the others and sets the
// number of arrivals to 0. Then none of them needs the barrier any more.

namespace px4_posix
{
namespace threads
{
namespace
{

constexpr int64_t ARRIVED = static_cast<int64_t>(1) << 32;

} // namespace
} // namespace threads
} // namespace px4_posix

int pthread_barrier_init(pthread_barrier_t *barrier, const pthread_barrierattr_t *, unsigned int count)
{
	if (count == 0 || count > INT_MAX) {
		return EINVAL;
	}

	word_of(barrier).store(count, std::memory_order_relaxed);
	return 0;
}

int pthread_barrier_destroy(pthread_barrier_t *barrier)
{
	Locked guard(queue_of(barrier).lock);

	if (word_of(barrier).load(std::memory_order_relaxed) >= ARRIVED) {
		return EBUSY;
	}

	word_of(barrier).store(DESTROYED, std::memory_order_relaxed);
	return 0;
}

int pthread_barrier_wait(pthread_barrier_t *barrier)
{
	Word &word = word_of(barrier);
	Sleeper sleeper(barrier, current());
	Queue &queue = queue_of(barrier);
	{
		Locked guard(queue.lock);
		const int64_t state = word.load(std::memory_order_relaxed);

		if (state == DESTROYED) {
			return EINVAL;
		}

		const int64_t count = state % ARRIVED;

		if (state / ARRIVED + 1 == count) {
			word.store(count, std::memory_order_relaxed);
			queue.wake_all(barrier);
			return PTHREAD_BARRIER_SERIAL_THREAD;
		}

		word.store(state + ARRIVED, std::memory_order_relaxed);
		queue.append(sleeper);
	}
	return sleep_in(queue, sleeper, NEVER, Ends::nothing);
}

// Spin locks: 0 is free, 1 is held

int pthread_spin_init(pthread_spinlock_t *lock, int pshared)
{
	if (pshared != PTHREAD_PROCESS_PRIVATE) {
		return pshared == PTHREAD_PROCESS_SHARED ? ENOTSUP : EINVAL;
	}

	word_of(lock).store(0, std::memory_order_relaxed);
	return 0;
}

int pthread_spin_destroy(pthread_spinlock_t *) { return 0; }

int pthread_spin_lock(pthread_spinlock_t *lock)
{
	for (int spins = 1; pthread_spin_trylock(lock) != 0; spins++) {
		if (spins % 64) {
			YieldProcessor();

		} else if (!SwitchToThread()) {
			Sleep(1); // the owner may have a lower priority or wait for another processor
		}
	}

	return 0;
}

int pthread_spin_trylock(pthread_spinlock_t *lock)
{
	Word &word = word_of(lock);
	return word.load(std::memory_order_relaxed) || word.exchange(1, std::memory_order_acquire) ? EBUSY : 0;
}

int pthread_spin_unlock(pthread_spinlock_t *lock)
{
	word_of(lock).store(0, std::memory_order_release);
	return 0;
}

// Objects that several processes share would need a kernel object with a name

namespace px4_posix
{
namespace threads
{
namespace
{

int private_only(int pshared)
{
	return pshared == PTHREAD_PROCESS_PRIVATE ? 0 : pshared == PTHREAD_PROCESS_SHARED ? ENOTSUP : EINVAL;
}

int get_private(int *pshared)
{
	*pshared = PTHREAD_PROCESS_PRIVATE;
	return 0;
}

} // namespace
} // namespace threads
} // namespace px4_posix

int pthread_mutexattr_getpshared(const pthread_mutexattr_t *, int *pshared) { return get_private(pshared); }
int pthread_mutexattr_setpshared(pthread_mutexattr_t *, int pshared) { return private_only(pshared); }
int pthread_condattr_getpshared(const pthread_condattr_t *, int *pshared) { return get_private(pshared); }
int pthread_condattr_setpshared(pthread_condattr_t *, int pshared) { return private_only(pshared); }
int pthread_rwlockattr_getpshared(const pthread_rwlockattr_t *, int *pshared) { return get_private(pshared); }
int pthread_rwlockattr_setpshared(pthread_rwlockattr_t *, int pshared) { return private_only(pshared); }
int pthread_barrierattr_getpshared(const pthread_barrierattr_t *, int *pshared) { return get_private(pshared); }
int pthread_barrierattr_setpshared(pthread_barrierattr_t *, int pshared) { return private_only(pshared); }

int pthread_rwlockattr_init(pthread_rwlockattr_t *attr) { return *attr = 0; }
int pthread_rwlockattr_destroy(pthread_rwlockattr_t *) { return 0; }
int pthread_barrierattr_init(pthread_barrierattr_t *attr) { return *attr = 0; }
int pthread_barrierattr_destroy(pthread_barrierattr_t *) { return 0; }

// Once
//
// NEW -> RUNNING by the thread that calls the function, then DONE. If the function does not come to its
// end, because of a cancellation or an exception, the state is NEW again and another thread tries.

namespace px4_posix
{
namespace threads
{
namespace
{

typedef std::atomic<long> OnceState;

constexpr long NEW = PTHREAD_ONCE_INIT;
constexpr long RUNNING = 1;
constexpr long DONE = 2;

/** Runs the function of a pthread_once(). Its destructor also runs if an exception leaves the function. */
class Running
{
public:
	explicit Running(pthread_once_t *once) : _once(once) { px4_posix_cleanup_push(&_cleanup, give_up, this); }

	~Running()
	{
		if (_once) {
			px4_posix_cleanup_pop(&_cleanup, 1);
		}
	}

	void end(long state)
	{
		Queue &queue = queue_of(_once);
		Locked guard(queue.lock);
		reinterpret_cast<OnceState *>(_once)->store(state, std::memory_order_release);
		queue.wake_all(_once);
		_once = nullptr;
	}

	void done()
	{
		px4_posix_cleanup_pop(&_cleanup, 0);
		end(DONE);
	}

	Running(const Running &) = delete;
	Running &operator=(const Running &) = delete;

private:
	static void give_up(void *self) { static_cast<Running *>(self)->end(NEW); }

	pthread_once_t *_once;
	px4_posix_cleanup_t _cleanup;
};

} // namespace
} // namespace threads
} // namespace px4_posix

int pthread_once(pthread_once_t *once, void (*init)(void))
{
	static_assert(sizeof(pthread_once_t) == sizeof(OnceState), "the object is one word");
	OnceState &word = *reinterpret_cast<OnceState *>(once);

	for (;;) {
		long state = word.load(std::memory_order_acquire);

		if (state == DONE) {
			return 0;
		}

		if (state == NEW && word.compare_exchange_strong(state, RUNNING, std::memory_order_acquire, std::memory_order_relaxed)) {
			Running running(once);
			init();
			running.done();
			return 0;
		}

		Sleeper sleeper(once, current());
		Queue &queue = queue_of(once);
		{
			Locked guard(queue.lock);

			if (word.load(std::memory_order_relaxed) != RUNNING) {
				continue;
			}

			queue.append(sleeper);
		}
		sleep_in(queue, sleeper, NEVER, Ends::nothing);
	}
}
