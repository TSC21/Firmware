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
 * @file threads.h
 *
 * Types and functions of threads, signals and time that more than one POSIX header needs.
 *
 * The libstdc++ of MinGW GCC is compiled against winpthreads. std::mutex, std::condition_variable,
 * std::shared_mutex and std::thread contain the types below, and code inside libstdc++.a creates and
 * uses them. So they have the size and the initialisers of winpthreads, with every compiler. No
 * object owns memory or a handle: std::mutex never calls pthread_mutex_destroy().
 */

#pragma once

#include <px4_posix/linkage.h>

#include <stddef.h>
#include <stdint.h>

typedef int clockid_t;
typedef void *timer_t;
typedef uint64_t sigset_t; // signal n is bit n - 1

typedef uintptr_t pthread_t; // never 0, and never used twice
typedef intptr_t pthread_mutex_t;
typedef intptr_t pthread_cond_t;
typedef intptr_t pthread_rwlock_t;
typedef intptr_t pthread_barrier_t;
typedef intptr_t pthread_spinlock_t;
typedef long pthread_once_t;
typedef unsigned int pthread_key_t;

typedef unsigned int pthread_mutexattr_t;
typedef int pthread_condattr_t;
typedef int pthread_rwlockattr_t;
typedef int pthread_barrierattr_t;

typedef struct pthread_attr_t {
	size_t stack_size;
	size_t guard_size;
	int priority;
	unsigned char detach_state;
	unsigned char inherit_sched;
	unsigned char policy;
	unsigned char scope;
} pthread_attr_t;

// <limits.h>, except what the machine alone limits
#define PTHREAD_DESTRUCTOR_ITERATIONS 4
#define PTHREAD_KEYS_MAX              128
#define PTHREAD_STACK_MIN             16384
#define SEM_VALUE_MAX                 0x7fffffff
#define DELAYTIMER_MAX                0x7fffffff
#define TIMER_MAX                     64
#define NSIG_MAX                      65
#define RTSIG_MAX                     31
#define SIGQUEUE_MAX                  128

PX4_POSIX_C_BEGIN

// <unistd.h>
unsigned int sleep(unsigned int seconds);
int usleep(unsigned int microseconds);
int pause(void);

// <stdlib.h>
#ifdef __cplusplus
[[noreturn]]
#else
_Noreturn
#endif
void px4_posix_abort(void);

// For px4 as a library, see px4_posix/host.h

/**
 * Ends the calling thread as pthread_exit() does, but leaves the objects on its stack as they are.
 *
 * The functions that call exit() are not made for an exception that passes through them.
 */
#ifdef __cplusplus
[[noreturn]]
#else
_Noreturn
#endif
void px4_posix_end_thread(void);

/**
 * Finds the threads of pthread_create() that Windows still knows, detached ones too.
 *
 * @param ids gets the first `count` of their ids, for pthread_getname_np() for example
 * @return how many there are
 */
int px4_posix_get_threads(pthread_t *ids, int count);

/**
 * Frees what Windows holds for the threads and timers of the layer. The host may unload the library after that.
 *
 * It has to be the last call, when px4_posix_get_threads() finds none. The destructors of static objects may
 * still use the layer after it, and pthread_create() starts it again.
 */
void px4_posix_release_threads(void);

PX4_POSIX_C_END
