/****************************************************************************
 *
 *   Copyright (c) 2026 PX4 Development Team. All rights reserved.
 *
 *   Redistribution and use in source and binary forms, with or without
 *   modification, are permitted provided that the following conditions
 *   are met:
 *
 *   1. Redistributions of source code must retain the above copyright
 *      notice, this list of conditions and the following disclaimer.
 *   2. Redistributions in binary form must reproduce the above copyright
 *      notice, this list of conditions and the following disclaimer in
 *      the documentation and/or other materials provided with the
 *      distribution.
 *   3. Neither the name PX4 nor the names of its contributors may be
 *      used to endorse or promote products derived from this software
 *      without specific prior written permission.
 *
 *   THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS
 *   "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT
 *   LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS
 *   FOR A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE
 *   COPYRIGHT OWNER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT,
 *   INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING,
 *   BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS
 *   OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED
 *   AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT
 *   LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN
 *   ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE
 *   POSSIBILITY OF SUCH DAMAGE.
 *
 ****************************************************************************/

/**
 * @file reference_gaps.h
 *
 * What the reference systems lack or do in another way than the standard says, so that the rest can be tested there.
 *
 * Windows never appears in this file: on Windows every interface is required, and a test that uses a missing one
 * fails to compile. What the layer leaves out on purpose is in absent.cpp, what it does in part in known_limits.h.
 */

#pragma once

#include <stdlib.h>

#if defined(__APPLE__)

// Functions, options and flags that are not there
#define LACKS_ACCEPT4
#define LACKS_BARRIERS
#define LACKS_CLOCK_GETCPUCLOCKID
#define LACKS_CLOCK_NANOSLEEP
#define LACKS_COND_CLOCKWAIT
#define LACKS_CONDATTR_CLOCK
#define LACKS_DUP3
#define LACKS_ENDIAN
#define LACKS_FDATASYNC
#define LACKS_GETRANDOM
#define LACKS_GETRESUID
#define LACKS_O_RSYNC
#define LACKS_PIPE2
#define LACKS_POSIX_CLOSE
#define LACKS_POSIX_FALLOCATE
#define LACKS_POSIX_GETDENTS
#define LACKS_POSIX_QSORT_R
#define LACKS_PPOLL
#define LACKS_PROCESS_SCHEDULING
#define LACKS_PSIGINFO
#define LACKS_PTHREAD_GETCPUCLOCKID
#define LACKS_PTHREAD_SETSCHEDPRIO
#define LACKS_REALLOCARRAY
#define LACKS_REALTIME_SIGNALS
#define LACKS_ROBUST_MUTEX
#define LACKS_SECURE_GETENV
#define LACKS_SEM_CLOCKWAIT
#define LACKS_SIG2STR
#define LACKS_SIOCGIFCONF_SIZE
#define LACKS_SIOCGIFINDEX
#define LACKS_SO_DOMAIN
#define LACKS_SOCK_FLAGS
#define LACKS_SPAWN_CHDIR
#define LACKS_SPIN_LOCKS
#define LACKS_STATFS
#define LACKS_STRERROR_L
#define LACKS_TCGETWINSIZE
#define LACKS_TCP_KEEPIDLE
#define LACKS_THREAD_NAMES
#define LACKS_TIMED_LOCKS
#define LACKS_TIMERS
#define LACKS_UNNAMED_SEMAPHORES
#define LACKS_VERSIONSORT

// Members of struct stat that have another name
#define st_atim st_atimespec
#define st_mtim st_mtimespec

// Behaviour that is not that of the standard
#define LACKS_ACCESS_EINVAL         // access() accepts any mode
#define LACKS_ADDRINFO_ERRORS       // unknown services, types and flags give other errors or none
#define LACKS_CANONNAME_OF_NUMBER   // a numeric address has no canonical name
#define LACKS_COND_WAIT_EPERM       // waiting without the mutex fails with EINVAL
#define LACKS_EMPTY_NEEDLE          // memmem() does not find a sequence without bytes
#define LACKS_EPIPE_WITHOUT_READER  // sending succeeds although the peer has shut down its receiving side
#define LACKS_EXACT_GUARD_SIZE      // pthread_attr_getguardsize() returns the size rounded to pages
#define LACKS_EMPTY_READS           // read() of 0 bytes takes a datagram
#define LACKS_FCNTL_EINVAL          // an unknown command for a pipe fails with EBADF
#define LACKS_FILENO_EBADF          // fileno() leaves errno alone for a stream without a descriptor
#define LACKS_FOPEN_CLOEXEC         // the letter e in the mode of fopen() is ignored
#define LACKS_FSYNC_EINVAL          // flushing a pipe fails with ENOTSUP
#define LACKS_FULL_BUFFER_ERROR     // a stream of fmemopen() that is full reports no error number
#define LACKS_HANGUP_WAKEUP         // a poll() that is waiting for POLLHUP only misses one now and then
#define LACKS_HANGUP_WITHOUT_PEER   // poll() waits on a UNIX socket that is not connected
#define LACKS_HOURS_BEFORE_MIDNIGHT // a rule for summer time with a negative hour means UTC
#define LACKS_LARGE_COUNTS          // read() refuses counts above INT_MAX
#define LACKS_LETTER_CASE           // names that differ only in case are the same file
#define LACKS_MAXRSS_IN_KB          // ru_maxrss counts bytes
#define LACKS_MKSTEMP_EINVAL        // any template is accepted
#define LACKS_MKTIME_EOVERFLOW      // mktime() leaves errno when the date does not fit
#define LACKS_NULL_ENVIRON          // setenv() crashes if environ is a null pointer
#define LACKS_NULL_RESOLUTION       // clock_getres() crashes without a place for the result
#define LACKS_ONE_TIME_LIMIT        // SO_RCVTIMEO starts again with each piece that MSG_WAITALL collects
#define LACKS_OPEN_CREAT_EISDIR     // a folder can be opened with O_CREAT
#define LACKS_OPTION_LEVELS         // an option of TCP can be asked for on a UNIX socket
#define LACKS_PENDING_CANCEL        // a request from the time when it was disabled is seen by few functions
#define LACKS_POLLPRI               // urgent data of a TCP socket is not reported
#define LACKS_POLL_OF_DEVICES       // poll() reports POLLNVAL for /dev/null
#define LACKS_POLL_WITHOUT_EVENTS   // an entry with no events gets no POLLHUP or POLLNVAL either
#define LACKS_POSIX_MADVISE_ERROR   // posix_madvise() returns -1 instead of the error
#define LACKS_PSELECT_EINVAL        // a thousand million nanoseconds are taken as a second
#define LACKS_PSIGNAL_TEXT          // psignal() and strsignal() use different texts
#define LACKS_REALPATH_ENOTDIR      // a slash behind the name of a file is ignored
#define LACKS_RECONNECTING          // a socket is of no use after a connect() that failed
#define LACKS_RWLOCK_EBUSY          // a writer that tries its own lock gets EDEADLK
#define LACKS_SAFE_COND_DESTROY     // a woken thread hangs now and then if the condition variable is destroyed at once
#define LACKS_SCHEDULING_CHECKS     // any number is a policy and a priority
#define LACKS_SC_MONOTONIC_CLOCK    // sysconf() denies the clock that is there
#define LACKS_SENDTO_EISCONN        // an address for a connected UNIX socket is ignored
#define LACKS_SEND_DONTWAIT         // sending waits for room in spite of MSG_DONTWAIT
#define LACKS_SHARED_PORTS          // SO_REUSEADDR alone does not let two sockets share a port
#define LACKS_SIGNAL_AFTER_CANCEL   // a cancelled waiter takes a signal away from the others
#define LACKS_SIGNAL_SET_CHECKS     // any number is a signal for sigaddset(), sigdelset() and sigismember()
#define LACKS_SO_ACCEPTCONN         // the option is defined, but asking for it fails
#define LACKS_STRFTIME_ERANGE       // strftime() leaves errno when the text does not fit
#define LACKS_STRFTIME_SIGN         // strftime() knows no flags
#define LACKS_STRFTIME_WIDTHS       // strftime() knows no widths
#define LACKS_TCFLOW_CHARACTERS     // tcflow() sends nothing in raw mode
#define LACKS_UTIMENSAT_FLAGS       // utimensat() accepts any flag
#define LACKS_UTIMENS_EINVAL        // a thousand million nanoseconds are accepted
#define LACKS_WEEK_BASED_YEARS      // strptime() does not know %g and %G
#define LACKS_ZOMBIE_THREADS        // pthread_kill() fails with ESRCH for a thread that has ended

#elif defined(__linux__)

// Functions that glibc 2.39 does not have, or has in another form
#define LACKS_POSIX_CLOSE
#define LACKS_POSIX_GETDENTS
#define LACKS_POSIX_STRERROR_R
#define LACKS_SIG2STR
#define LACKS_TCGETWINSIZE

#if defined(__GLIBC__) && !__GLIBC_PREREQ(2, 38)
#define LACKS_STRLCPY
#else
#define LACKS_EXIT_DURING_INPUT       // exit() waits for a thread in getchar(), and px4 goes on after "shutdown"
#endif

// Functions of glibc that got their names before POSIX had them
#define posix_spawn_file_actions_addchdir posix_spawn_file_actions_addchdir_np
#define posix_spawn_file_actions_addfchdir posix_spawn_file_actions_addfchdir_np

// The filter of Docker answers some system calls with EPERM before Linux looks at their arguments
#define LACKS_UNFILTERED_CALLS

#define LACKS_EXACT_SOCKET_TIMES      // SO_RCVTIMEO and SO_SNDTIMEO count in ticks of 1 to 4 ms, and the first one may be short
#define LACKS_FORMER_POLICY           // sched_setscheduler() returns 0, "BUGS" in sched_setscheduler(2)
#define LACKS_FULL_BUFFER_ERROR       // a stream of fmemopen() that is full reports no error number
#define LACKS_GETENTROPY_EINVAL       // too long a request fails with EIO
#define LACKS_ONE_WAKEUP_PER_SIGNAL   // sigtimedwait() fails with EINTR now and then while several threads wait
#define LACKS_PWRITE_BESIDE_APPEND    // a file with O_APPEND is written at its end, "BUGS" in pwrite(2)
#define LACKS_STRFTIME_ERANGE         // strftime() leaves errno when the text does not fit
#define LACKS_STRFTIME_SIGN           // strftime() does not know the plus sign as a flag
#define LACKS_STRPTIME_SUMMER         // strptime() reads %Z and leaves tm_isdst alone
#define LACKS_STRPTIME_WIDTHS         // strptime() knows no flags and widths
#define LACKS_SUMMER_TIME_AT_NEW_YEAR // the rule for the year in UTC decides, not that for the local year

#endif
