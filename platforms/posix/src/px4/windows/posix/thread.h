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
 * @file thread.h
 *
 * What the layer knows about a thread. The files for threads, signals, clocks and timers share it.
 */

#pragma once

#include "wait.h"

#include <errno.h>
#include <pthread.h>
#include <signal.h>
#include <time.h>

#ifdef _MSC_VER
#include <setjmp.h>
#pragma warning(disable: 4324) // jmp_buf and Queue are aligned on purpose, which leaves gaps
#else
#include <unwind.h>
#endif

#include <atomic>

extern "C" BOOLEAN NTAPI RtlDllShutdownInProgress(void); // no header has it

namespace px4_posix
{
namespace threads
{

struct Thread;

/**
 * Whether the calling thread is the last one of a process that ends.
 *
 * Windows first stops all other threads, wherever they are, and then runs the destructors of the static
 * objects in its DLLs. PX4 can be in one of them. A stopped thread may own any lock and may have left
 * any list half changed. But nobody is left to lock out or to wake, so the layer does neither.
 */
inline bool is_alone() { return RtlDllShutdownInProgress(); }

/** Owns an SRWLOCK for a section that only moves memory. */
class Locked
{
public:
	explicit Locked(SRWLOCK &lock) : _lock(is_alone() ? nullptr : & lock)
	{
		if (_lock) {
			AcquireSRWLockExclusive(_lock);
		}
	}

	~Locked()
	{
		if (_lock) {
			ReleaseSRWLockExclusive(_lock);
		}
	}

	Locked(const Locked &) = delete;
	Locked &operator=(const Locked &) = delete;

private:
	SRWLOCK *const _lock;
};

/**
 * What a thread blocks on, and how others end that.
 *
 * news() changes whenever there may be something new for the thread: it was woken, it got a signal, it
 * is cancelled. A thread that has to wait reads news() first, then looks at all of that, and hands to
 * wait() what it has read. If something happened in between, wait() returns at once.
 *
 * Without a deadline and without kernel objects the thread blocks in WaitOnAddress(). Otherwise it
 * waits for its timer and its event, which ring() sets. This order makes sure that one of the two
 * sees the other: ring() changes _news and then reads _on_objects, wait() sets _on_objects and then
 * reads _news. All four are sequentially consistent.
 *
 * ring() may come late, from a thread that has found this one before it ended. So the memory of a Bell
 * is never freed, its handles are never closed, and every wait() is in a loop that looks again.
 */
class Bell
{
public:
	Bell() = default;
	~Bell();

	void ring();

	uint32_t news() const { return _news.load(); }

	/** For a thread that nobody waits for, so that nobody can close the handles. */
	void use_no_timer() { _uses_timer = false; }

	/**
	 * Blocks until ring(), a signalled object or the deadline. Can return without any of them.
	 *
	 * @return index of the signalled object, or `count` if there is none, or WAIT_FAILED
	 */
	DWORD wait(uint32_t seen, const Deadline &deadline, const HANDLE *objects = nullptr, DWORD count = 0);

	Bell(const Bell &) = delete;
	Bell &operator=(const Bell &) = delete;

private:
	std::atomic<uint32_t> _news{0};
	std::atomic<bool> _on_objects{false};
	HANDLE _timer{nullptr}; ///< high-resolution timer, created by the first wait that needs it, like the event
	HANDLE _event{nullptr};
	bool _uses_timer{true};
};

/** A signal that has been sent and not delivered yet. Guarded by the lock in signal.cpp. */
struct QueuedSignal {
	siginfo_t info;
	QueuedSignal *next;
	bool used;
	int overruns;           ///< expirations of a timer since the signal was sent
	int delivered_overruns; ///< the same at the time of the last delivery
};

/** The signals that wait for one thread, or for the process. Guarded by the lock in signal.cpp. */
struct PendingSignals {
	std::atomic<sigset_t> set{0};
	QueuedSignal *first{nullptr}; ///< in the order of arrival
};

constexpr int ROBUST_MUTEXES_MAX = 32; ///< that a thread can hold at once, see EAGAIN of pthread_mutex_lock()

/** A destructor of a thread_local object, in the order in which they have to run. */
struct ObjectDestructor {
	void (*destroy)(void *);
	void *object;
	ObjectDestructor *next;
};

/** The part of a record that belongs to one thread only. */
struct ThreadState {
	pthread_t id{0};
	DWORD system_id{0};
	HANDLE handle{nullptr};
	Thread *next{nullptr}; ///< in the list of all records or of the unused ones

	void *(*start)(void *) {nullptr}; ///< null for threads that pthread_create() did not make
	void *argument{nullptr};
	void *result{nullptr};

	// How pthread_exit() leaves the functions of the thread
#ifdef _MSC_VER
	jmp_buf base;
#else
	struct _Unwind_Exception unwinding {};
#endif

	// Guarded by threads_lock
	bool detached{false};
	bool ended{false};           ///< runs no code of the program any more, except destructors of thread_local objects
	Thread *joins{nullptr};      ///< the thread that this one waits for in pthread_join()
	bool joined{false};          ///< somebody waits for this thread

	// Cancellation. Only the thread itself uses the members that are not atomic
	std::atomic<bool> cancelled{false};
	bool cancel_enabled{true};
	bool exiting{false};
	px4_posix_cleanup_t *cleanup{nullptr};

	// Signals
	PendingSignals pending;
	std::atomic<sigset_t> blocked{0};
	std::atomic<sigset_t> awaited{0}; ///< by sigwait() and its relatives

	struct {
		void *value;
		unsigned int version;     ///< of the key at the time of pthread_setspecific()
	} specific[PTHREAD_KEYS_MAX] {};

	ObjectDestructor *objects{nullptr}; ///< thread_local objects, only with MinGW

	pthread_mutex_t *robust[ROBUST_MUTEXES_MAX] {}; ///< robust mutexes that the thread holds
	bool is_service{false};      ///< belongs to the layer and takes no signals of the process
	char name[16] {};
};

struct Thread : ThreadState {
	Bell bell;
};

/** The record of the calling thread. Threads that pthread_create() did not make get one when they call the layer. */
Thread &current();

/** The thread with this id, or null if its lifetime has ended. The caller holds threads_lock. */
Thread *find(pthread_t id);

/** Whether this is the thread that runs main(). */
bool is_main(const Thread &thread);

extern SRWLOCK threads_lock; ///< guards the list. Taken before the lock of signal.cpp
extern Thread *all_threads;

inline bool is_cancelled(const Thread &self)
{
	return self.cancelled.load() && self.cancel_enabled && !self.exiting;
}

/** Ends the calling thread: cleanup handlers, destructors of the objects on its stack, destructors of its data. */
[[noreturn]] void exit_thread(Thread &self, void *result);

/** Sets errno and returns -1. */
inline int fail_with(int error)
{
	errno = error;
	return -1;
}

inline bool has_passed(const Deadline &deadline)
{
	return deadline.ns != NEVER.ns && clock_ns(deadline.clock) >= deadline.ns;
}

inline bool is_valid(const struct timespec *time)
{
	return time && time->tv_nsec >= 0 && time->tv_nsec < 1000000000;
}

/** The clocks that a wait can use. */
inline bool can_wait_for(clockid_t clock) { return clock == CLOCK_REALTIME || clock == CLOCK_MONOTONIC; }

enum class Handled {
	nothing,    ///< no signal handler ran
	restartable, ///< all handlers that ran have SA_RESTART
	interrupting
};

/** Whether run_signal_handlers() has something to do. */
bool has_signals(const Thread &self);

/** Runs the handlers of the signals that wait for the calling thread and that it does not block. */
Handled run_signal_handlers(Thread &self);

/** Wakes all threads for the signals of the process that the main thread does not take any more, because it ends or blocks them. */
void look_for_signals_again();

/** Sends the signal of a timer. If it has not been delivered since the last time, only its overruns go up. */
void send_signal_of_timer(QueuedSignal &signal, int expirations);

int overruns_of_timer(const QueuedSignal &signal);

/** Whether the signal of a timer has been sent and not delivered yet. */
bool is_waiting(const QueuedSignal &signal);

/** Starts a thread of the layer itself, which takes no signals and does not keep the process alive. Null if it fails. */
Thread *create_service_thread(void *(*start)(void *));

/** Ends the thread that serves the timers. In timer.cpp. */
void stop_timers();

/** Gives the robust mutexes of a thread that ends to others. In sync.cpp. */
void abandon_robust_mutexes(Thread &self);

} // namespace threads
} // namespace px4_posix
