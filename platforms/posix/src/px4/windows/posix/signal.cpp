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
 * @file signal.cpp
 *
 * Signals within the process.
 *
 * A signal that is sent goes into the set of a thread or of the process, and the threads that may take
 * it are woken (Bell::ring()). A thread looks at the sets while it waits, and when it changes its
 * mask. Then it runs the handler itself, as POSIX requires. The effect of a signal that has no handler
 * and ends the process does not wait for a thread: the sender ends the process.
 *
 * The runtime raises SIGABRT in abort(), and Windows reports faults of the program and the keys of the
 * console in its own ways. They are connected when the program first asks for one of these signals.
 */

// The names signal() and raise() are those of the runtime in this file
#define PX4_POSIX_RUNTIME_SIGNAL

#include "thread.h"

#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <algorithm>
#include <iterator>

extern "C" void (*signal(int, void (*)(int)))(int); // of the runtime

namespace px4_posix
{
namespace threads
{
namespace
{

SRWLOCK signals_lock = SRWLOCK_INIT; ///< guards the actions, all sets of pending signals and their queues
struct sigaction actions[NSIG];
PendingSignals process_pending;
QueuedSignal queue[SIGQUEUE_MAX];

constexpr sigset_t bit_of(int number) { return static_cast<sigset_t>(1) << (number - 1); }

constexpr sigset_t NEVER_BLOCKED = bit_of(SIGKILL) | bit_of(SIGSTOP);
constexpr sigset_t IGNORED_BY_DEFAULT = bit_of(SIGCHLD) | bit_of(SIGCONT) | bit_of(SIGURG) | bit_of(SIGWINCH);
constexpr sigset_t STOP_BY_DEFAULT = bit_of(SIGSTOP) | bit_of(SIGTSTP) | bit_of(SIGTTIN) | bit_of(SIGTTOU);

bool is_signal(int number) { return number > 0 && number < NSIG; }

// The caller of the following functions holds signals_lock

bool is_ignored(int number)
{
	return actions[number].sa_handler == SIG_IGN
	       || (actions[number].sa_handler == SIG_DFL && (IGNORED_BY_DEFAULT & bit_of(number)));
}

/** Adds a signal to a set. Returns false if it needs a place in the queue and all are taken. */
bool add(PendingSignals &pending, const siginfo_t &info)
{
	const bool realtime = info.si_signo >= SIGRTMIN;

	if (!realtime && (pending.set & bit_of(info.si_signo))) {
		return true; // an ordinary signal waits only once
	}

	QueuedSignal *entry = std::find_if(std::begin(queue), std::end(queue), [](const QueuedSignal & e) { return !e.used; });

	if (entry != std::end(queue)) {
		*entry = QueuedSignal{info, nullptr, true};
		QueuedSignal **end = &pending.first;

		while (*end) {
			end = &(*end)->next;
		}

		*end = entry;

	} else if (realtime || info.si_code == SI_QUEUE) {
		return false;
	}

	pending.set |= bit_of(info.si_signo);
	return true;
}

/** Takes the signal with the lowest number that is pending and wanted. Returns false if there is none. */
bool take(PendingSignals &pending, sigset_t wanted, siginfo_t &info)
{
	wanted &= pending.set;

	if (!wanted) {
		return false;
	}

	info = siginfo_t{};
	info.si_signo = 1;

	while (!(wanted & bit_of(info.si_signo))) {
		info.si_signo++;
	}

	const int number = info.si_signo;
	bool found = false;
	bool more = false;

	for (QueuedSignal **link = &pending.first; *link;) {
		QueuedSignal *entry = *link;

		if (entry->info.si_signo == number && !found) {
			info = entry->info;
			*link = entry->next;
			entry->used = false;
			found = true;

		} else {
			more |= entry->info.si_signo == number;
			link = &entry->next;
		}
	}

	if (!more) {
		pending.set &= ~bit_of(number);
	}

	return true;
}

void discard(PendingSignals &pending, int number)
{
	siginfo_t info;

	while (take(pending, bit_of(number), info)) {}
}

[[noreturn]] void end_process(int number)
{
	TerminateProcess(GetCurrentProcess(), EXIT_BY_SIGNAL | number);
	abort(); // not reached
}

/**
 * Sends a signal to a thread, or to the process if `id` is PTHREAD_NULL.
 *
 * @return 0 or an error number
 */
int send(pthread_t id, const siginfo_t &info)
{
	const int number = info.si_signo;
	const sigset_t bit = bit_of(number);
	const Thread &self = current();
	Locked threads_guard(threads_lock);
	Thread *const target = id ? find(id) : nullptr;

	if (id && !target) {
		return ESRCH;
	}

	if (target && target->ended) {
		return 0; // the id is still valid, but nobody will take the signal
	}

	const auto next = [target](const Thread * thread) { return target ? nullptr : thread->next; };
	bool blocked = !(NEVER_BLOCKED & bit);
	bool awaited = false;

	for (const Thread *thread = target ? target : all_threads; thread; thread = next(thread)) {
		if (!thread->ended && !thread->is_service) {
			blocked &= (thread->blocked & bit) != 0;
			awaited |= (thread->awaited & bit) != 0;
		}
	}

	Locked guard(signals_lock);

	if (!blocked && !awaited) {
		if (is_ignored(number)) {
			return 0;
		}

		if (actions[number].sa_handler == SIG_DFL) {
			if (STOP_BY_DEFAULT & bit) {
				return EINVAL; // Windows cannot stop a process
			}

			end_process(number);
		}
	}

	if (!add(target ? target->pending : process_pending, info)) {
		return EAGAIN;
	}

	for (Thread *thread = target ? target : all_threads; thread; thread = next(thread)) {
		if (thread != &self && ((thread->awaited | ~thread->blocked) & bit)) {
			thread->bell.ring();
		}
	}

	return 0;
}

siginfo_t make_info(int number, int code, union sigval value = {})
{
	siginfo_t info{};
	info.si_signo = number;
	info.si_code = code;
	info.si_pid = static_cast<pid_t>(GetCurrentProcessId());
	info.si_value = value;
	return info;
}

// What Windows reports in its own ways

/** Ctrl+C and the end of the console, on a thread that Windows makes for the purpose. */
BOOL WINAPI on_console_event(DWORD event)
{
	const int number = event == CTRL_C_EVENT ? SIGINT : event == CTRL_BREAK_EVENT ? SIGQUIT : event == CTRL_CLOSE_EVENT ? SIGHUP : SIGTERM;
	Thread &self = current();
	self.blocked = ~static_cast<sigset_t>(0);

	if (send(PTHREAD_NULL, make_info(number, SI_USER)) != 0) {
		return FALSE;
	}

	// The threads of the program come first, but they may all compute or wait in a function of Windows
	for (int i = 0; i < 100 && (process_pending.set & bit_of(number)); i++) {
		Sleep(1);
	}

	self.blocked = ~bit_of(number);
	run_signal_handlers(self);

	if (event != CTRL_C_EVENT && event != CTRL_BREAK_EVENT) {
		Sleep(INFINITE); // when this function returns, Windows ends the process
	}

	return TRUE;
}

/** Faults that nobody else has handled, on the thread that caused them. */
LONG WINAPI on_fault(EXCEPTION_POINTERS *exception)
{
	const EXCEPTION_RECORD &record = *exception->ExceptionRecord;
	siginfo_t info{};
	info.si_addr = record.ExceptionAddress;

	switch (record.ExceptionCode) {
	case EXCEPTION_ACCESS_VIOLATION:
		info.si_signo = SIGSEGV;
		info.si_code = SEGV_MAPERR;
		info.si_addr = reinterpret_cast<void *>(record.ExceptionInformation[1]);
		break;

	case EXCEPTION_IN_PAGE_ERROR:
		info.si_signo = SIGBUS;
		info.si_code = BUS_ADRERR;
		info.si_addr = reinterpret_cast<void *>(record.ExceptionInformation[1]);
		break;

	case EXCEPTION_DATATYPE_MISALIGNMENT:
		info.si_signo = SIGBUS;
		info.si_code = BUS_ADRALN;
		break;

	case EXCEPTION_ILLEGAL_INSTRUCTION:
		info.si_signo = SIGILL;
		info.si_code = ILL_ILLOPC;
		break;

	case EXCEPTION_PRIV_INSTRUCTION:
		info.si_signo = SIGILL;
		info.si_code = ILL_PRVOPC;
		break;

	case EXCEPTION_INT_DIVIDE_BY_ZERO:
		info.si_signo = SIGFPE;
		info.si_code = FPE_INTDIV;
		break;

	case EXCEPTION_INT_OVERFLOW:
		info.si_signo = SIGFPE;
		info.si_code = FPE_INTOVF;
		break;

	case EXCEPTION_FLT_DIVIDE_BY_ZERO:
		info.si_signo = SIGFPE;
		info.si_code = FPE_FLTDIV;
		break;

	case EXCEPTION_FLT_OVERFLOW:
		info.si_signo = SIGFPE;
		info.si_code = FPE_FLTOVF;
		break;

	case EXCEPTION_FLT_UNDERFLOW:
		info.si_signo = SIGFPE;
		info.si_code = FPE_FLTUND;
		break;

	case EXCEPTION_FLT_INEXACT_RESULT:
		info.si_signo = SIGFPE;
		info.si_code = FPE_FLTRES;
		break;

	case EXCEPTION_FLT_INVALID_OPERATION:
		info.si_signo = SIGFPE;
		info.si_code = FPE_FLTINV;
		break;

	default:
		return EXCEPTION_CONTINUE_SEARCH;
	}

	{
		Locked guard(signals_lock);

		if (actions[info.si_signo].sa_handler == SIG_DFL || actions[info.si_signo].sa_handler == SIG_IGN) {
			return EXCEPTION_CONTINUE_SEARCH; // the process ends, and its exit code is that of the exception
		}
	}

	Thread &self = current();
	{
		Locked guard(signals_lock);
		add(self.pending, info);
	}
	run_signal_handlers(self);
	return EXCEPTION_CONTINUE_EXECUTION; // the instruction runs again, as in POSIX
}

/** Called by abort() of the runtime. */
void on_abort(int)
{
	send(pthread_self(), make_info(SIGABRT, SI_USER));
	run_signal_handlers(current());
}

/** Makes Windows and the runtime report what a program that uses signals wants to know. */
void connect_to_windows()
{
	static std::atomic<bool> connected{false};

	if (!connected.exchange(true)) {
		SetConsoleCtrlHandler(on_console_event, TRUE);
		SetUnhandledExceptionFilter(on_fault);
		signal(SIGABRT, on_abort);
	}
}

/** Takes one of the signals or waits for it. Returns its number, or -1 with errno EAGAIN or EINTR. */
int wait_for_signal(sigset_t wanted, siginfo_t *info, const Deadline &deadline, bool ignore_handlers)
{
	Thread &self = current();
	pthread_testcancel();
	siginfo_t taken;
	int error = 0;
	self.awaited = wanted; // from here on, senders ring also if this thread blocks the signal

	for (bool found = false; !found && !error;) {
		const uint32_t seen = self.bell.news();
		{
			Locked guard(signals_lock);
			found = take(self.pending, wanted, taken) || take(process_pending, wanted, taken);
		}

		if (found) {
			break;

		} else if (is_cancelled(self)) {
			error = ECANCELED;

		} else if (run_signal_handlers(self) != Handled::nothing && !ignore_handlers) {
			error = EINTR;

		} else if (has_passed(deadline)) {
			error = EAGAIN;

		} else {
			self.bell.wait(seen, deadline);
		}
	}

	self.awaited = 0;

	if (error == ECANCELED) {
		exit_thread(self, PTHREAD_CANCELED);
	}

	if (error) {
		return fail_with(error);
	}

	if (info) {
		*info = taken;
	}

	return taken.si_signo;
}

} // namespace

Handled run_signal_handlers(Thread &self)
{
	Handled handled = Handled::nothing;

	while (const sigset_t wanted = (self.pending.set | process_pending.set) & ~self.blocked) {
		siginfo_t info;
		struct sigaction action;
		{
			Locked guard(signals_lock);

			if (!take(self.pending, wanted, info) && !take(process_pending, wanted, info)) {
				break; // another thread was faster
			}

			action = actions[info.si_signo];

			if (is_ignored(info.si_signo)) {
				continue;
			}

			if (action.sa_handler == SIG_DFL) {
				end_process(info.si_signo);
			}

			if (action.sa_flags & SA_RESETHAND) {
				actions[info.si_signo] = {};
			}
		}

		const sigset_t blocked = self.blocked;
		const sigset_t itself = action.sa_flags & SA_NODEFER ? 0 : bit_of(info.si_signo);
		self.blocked = (blocked | action.sa_mask | itself) & ~NEVER_BLOCKED;

		if (action.sa_flags & SA_SIGINFO) {
			action.sa_sigaction(info.si_signo, &info, nullptr);

		} else {
			action.sa_handler(info.si_signo);
		}

		self.blocked = blocked;

		if (!(action.sa_flags & SA_RESTART)) {
			handled = Handled::interrupting;

		} else if (handled == Handled::nothing) {
			handled = Handled::restartable;
		}
	}

	return handled;
}

} // namespace threads
} // namespace px4_posix

using namespace px4_posix;
using namespace px4_posix::threads;

// Actions

int sigaction(int number, const struct sigaction *action, struct sigaction *old_action)
{
	if (!is_signal(number) || (action && (NEVER_BLOCKED & bit_of(number)))) {
		return fail_with(EINVAL);
	}

	connect_to_windows();
	Locked threads_guard(threads_lock);
	Locked guard(signals_lock);

	if (old_action) {
		*old_action = actions[number];
	}

	if (action) {
		actions[number] = *action;

		if (is_ignored(number)) { // POSIX: then a signal that is pending is discarded
			discard(process_pending, number);

			for (Thread *thread = all_threads; thread; thread = thread->next) {
				discard(thread->pending, number);
			}
		}
	}

	return 0;
}

void (*px4_posix_signal(int number, void (*handler)(int)))(int)
{
	struct sigaction action {};
	struct sigaction old_action {};
	action.sa_handler = handler;
	action.sa_flags = SA_RESTART; // as on Linux and macOS
	return sigaction(number, &action, &old_action) == 0 ? old_action.sa_handler : SIG_ERR;
}

// Sending

int pthread_kill(pthread_t id, int number)
{
	if (number != 0 && !is_signal(number)) {
		return EINVAL;
	}

	if (number == 0) {
		Locked guard(threads_lock);
		return find(id) ? 0 : ESRCH;
	}

	const int error = send(id, make_info(number, SI_USER));
	run_signal_handlers(current()); // POSIX: before the function returns, if the signal is for this thread
	return error;
}

int px4_posix_raise(int number)
{
	const int error = is_signal(number) ? pthread_kill(pthread_self(), number) : EINVAL;
	return error ? fail_with(error) : 0;
}

int sigqueue(pid_t pid, int number, union sigval value)
{
	if (number != 0 && !is_signal(number)) {
		return fail_with(EINVAL);
	}

	if (pid != static_cast<pid_t>(GetCurrentProcessId())) {
		return fail_with(EPERM); // a value cannot reach another process
	}

	const int error = number ? send(PTHREAD_NULL, make_info(number, SI_QUEUE, value)) : 0;
	run_signal_handlers(current());
	return error ? fail_with(error) : 0;
}

int kill(pid_t pid, int number)
{
	if (number != 0 && !is_signal(number)) {
		return fail_with(EINVAL);
	}

	// Windows has no process groups: a process is alone in its group
	const pid_t own = static_cast<pid_t>(GetCurrentProcessId());

	if (pid == 0 || pid == own || pid == -own) {
		const int error = number ? send(PTHREAD_NULL, make_info(number, SI_USER)) : 0;
		run_signal_handlers(current()); // POSIX: before the function returns, if no other thread takes it
		return error ? fail_with(error) : 0;
	}

	if (pid < 0) {
		return fail_with(pid == -1 ? EPERM : ESRCH);
	}

	HANDLE process = OpenProcess(PROCESS_TERMINATE | SYNCHRONIZE, FALSE, static_cast<DWORD>(pid));

	if (!process) {
		return fail_with(GetLastError() == ERROR_ACCESS_DENIED ? EPERM : ESRCH);
	}

	int error = 0;

	if (number == SIGKILL || number == SIGTERM) {
		TerminateProcess(process, EXIT_BY_SIGNAL | number);

	} else if (number != 0) {
		error = EINVAL;
	}

	CloseHandle(process);
	return error ? fail_with(error) : 0;
}

// Masks

int pthread_sigmask(int how, const sigset_t *set, sigset_t *old_set)
{
	Thread &self = current();
	const sigset_t blocked = self.blocked;

	if (set) {
		if (how != SIG_BLOCK && how != SIG_UNBLOCK && how != SIG_SETMASK) {
			return EINVAL;
		}

		self.blocked = (how == SIG_BLOCK ? blocked | *set : how == SIG_UNBLOCK ? blocked & ~*set : *set) & ~NEVER_BLOCKED;
		run_signal_handlers(self); // POSIX: before the function returns
	}

	if (old_set) {
		*old_set = blocked;
	}

	return 0;
}

int sigprocmask(int how, const sigset_t *set, sigset_t *old_set)
{
	const int error = pthread_sigmask(how, set, old_set);
	return error ? fail_with(error) : 0;
}

int sigpending(sigset_t *set)
{
	const Thread &self = current();
	*set = (self.pending.set | process_pending.set) & self.blocked;
	return 0;
}

// Waiting

int sigsuspend(const sigset_t *set)
{
	wait_for(nullptr, 0, NEVER, Restart::never, set);
	return interrupted();
}

int pause(void)
{
	wait_for(nullptr, 0, NEVER, Restart::never);
	return interrupted();
}

int sigwait(const sigset_t *set, int *number)
{
	*number = wait_for_signal(*set, nullptr, NEVER, true);
	return 0;
}

int sigwaitinfo(const sigset_t *set, siginfo_t *info) { return wait_for_signal(*set, info, NEVER, false); }

int sigtimedwait(const sigset_t *set, siginfo_t *info, const struct timespec *timeout)
{
	if (timeout && !is_valid(timeout)) {
		return fail_with(EINVAL);
	}

	return wait_for_signal(*set, info, timeout ? deadline_after(deadline_at(CLOCK_MONOTONIC, *timeout).ns) : NEVER, false);
}

// Sets

int sigemptyset(sigset_t *set)
{
	*set = 0;
	return 0;
}

int sigfillset(sigset_t *set)
{
	*set = ~static_cast<sigset_t>(0);
	return 0;
}

int sigaddset(sigset_t *set, int number)
{
	if (!is_signal(number)) {
		return fail_with(EINVAL);
	}

	*set |= bit_of(number);
	return 0;
}

int sigdelset(sigset_t *set, int number)
{
	if (!is_signal(number)) {
		return fail_with(EINVAL);
	}

	*set &= ~bit_of(number);
	return 0;
}

int sigismember(const sigset_t *set, int number)
{
	if (!is_signal(number)) {
		return fail_with(EINVAL);
	}

	return (*set & bit_of(number)) != 0;
}
