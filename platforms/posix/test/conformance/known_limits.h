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
 * @file known_limits.h
 *
 * Where Windows allows only a part of what POSIX describes. Everything else that the layer declares behaves as the
 * standard says, and what Windows cannot do at all is not declared (absent.cpp).
 *
 * A test that meets a limit asserts the behaviour given here when the limit applies, and the full behaviour of
 * POSIX elsewhere. The documentation of the port takes its list from this table.
 */

#pragma once

namespace conformance
{

/** Where a limit applies: in every build for Windows, or only with the C++ runtime of Microsoft (MSVC, clang-cl). */
enum class Where { Windows, MicrosoftRuntime };

struct Limit {
	const char *interfaces;
	const char *behaviour;
	const char *reason;
	Where where{Where::Windows};
};

/** Whether the limit applies here. Says so in the output of the test. */
bool applies(const Limit &limit);

namespace limits
{

constexpr Limit unix_datagram{
	"socket() with AF_UNIX and SOCK_DGRAM",
	"fails with EPROTOTYPE; SOCK_STREAM works, and so does socketpair() with both types",
	"Windows has stream sockets only in this family"};

constexpr Limit socketpair_address{
	"getsockname() on a socket of socketpair()",
	"reports AF_INET",
	"Windows has no socketpair(); the layer connects two loopback sockets"};

constexpr Limit process_shared{
	"sem_init() with pshared",
	"fails with ENOSYS; the attributes for sharing other objects between processes are not declared",
	"WaitOnAddress() works within one process"};

constexpr Limit signal_delivery{
	"pthread_kill(), kill() and sigqueue() to a thread that computes",
	"the handler runs when the thread next calls a function of the layer that can block or that changes its mask",
	"Windows cannot make a running thread call a function"};

constexpr Limit thread_ends{
	"pthread_create() and pthread_join() while a thread_local destructor of another thread runs",
	"wait until that destructor has ended",
	"The runtime of Microsoft calls these destructors while Windows lets no other thread start or end",
	Where::MicrosoftRuntime};

constexpr Limit signals_to_others{
	"kill() to another process",
	"takes 0, SIGKILL and SIGTERM only and ends the process at once for the last two; other signals fail with EINVAL",
	"Windows can only end another process"};

constexpr Limit signals_of_the_system{
	"SIGCHLD, SIGPIPE, SIGALRM and other signals that a system sends",
	"are never sent by Windows; the functions report EPIPE and the like as errors",
	"Windows reports these events only to those who ask"};

constexpr Limit alignment{
	"aligned_alloc() and posix_memalign() with an alignment above 16 bytes",
	"fail with EINVAL and ENOMEM",
	"The C runtime of Windows has no such memory that free() could take back"};

constexpr Limit time_zones{
	"tzset(), localtime() and mktime() with a rule for summer time or a name such as Europe/Paris in TZ",
	"use the offset of the rule, but not its dates for the change",
	"The C runtime of Windows reads the offset only and applies the rules of the United States"};

constexpr Limit priority_steps{
	"nice(), getpriority() and setpriority()",
	"move between six levels, so that a small step may have no effect",
	"Windows has six priority classes for a process instead of 40 values"};

constexpr Limit set_clock{
	"clock_settime()",
	"fails with EPERM for every user",
	"The clock of the PC is not PX4's to set; in simulation PX4 keeps its own time"};

constexpr Limit process_clock{
	"clock_getcpuclockid() with the number of another process",
	"fails with EPERM or ESRCH",
	"A clock is a number, and Windows reads the time of another process only through a handle that somebody has to close"};

constexpr Limit file_names{
	"open(), mkdir(), rename() and symlink() with a new name that contains one of : ? * < > | \"",
	"fail with EILSEQ",
	"Windows gives these characters a meaning of their own"};

constexpr Limit letter_case{
	"names that differ only in the case of their letters",
	"name the same file; the case is kept as it was written first",
	"NTFS compares names without their case"};

constexpr Limit symlink_permission{
	"symlink() and symlinkat()",
	"fail with EPERM unless the user is an administrator or Developer Mode is on",
	"Windows allows symbolic links only with a privilege that ordinary users do not have"};

constexpr Limit lock_owner{
	"fcntl() with F_GETLK",
	"reports that a lock is there, with -1 as l_pid",
	"Windows does not tell who holds a lock"};

constexpr Limit permission_bits{
	"chmod(), umask() and the mode given to open() and mkdir()",
	"decide only whether the file can be written",
	"A Windows file has access lists instead of permission bits; the layer keeps the read-only attribute"};

constexpr Limit execute_permission{
	"access() with X_OK",
	"succeeds for every existing file",
	"NTFS has no permission bit that says whether a script can be run"};

constexpr Limit ownership{
	"chown(), fchown(), lchown() and fchownat()",
	"succeed only for the present owner and group",
	"Windows identifies owners by security identifiers, not by numbers"};

} // namespace limits

} // namespace conformance
