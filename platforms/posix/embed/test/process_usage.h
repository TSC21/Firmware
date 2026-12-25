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
 * @file process_usage.h
 *
 * What this process has at the moment, to find what a library leaves behind.
 * What the system does not tell is 0.
 */

#pragma once

#include <stddef.h>

#if defined(__linux__)
#include <dirent.h>
#include <malloc.h>
#elif defined(_WIN32)
#include <algorithm>
#include <stdint.h>
#include <windows.h>
#include <tlhelp32.h>
#endif

struct ProcessUsage {
	int threads;
	int files; ///< open files, on Windows all handles
	size_t memory; ///< of malloc(), in bytes
};

#if defined(__linux__)

inline int count_entries(const char *folder)
{
	DIR *dir = opendir(folder);
	int count = 0;

	while (dir && readdir(dir)) {
		count++;
	}

	closedir(dir);
	return count;
}

inline ProcessUsage get_process_usage()
{
	size_t memory = 0; // with a sanitizer too, which reports leaks itself
#if defined(__GLIBC__) && __GLIBC_PREREQ(2, 33)
	const struct mallinfo2 info = mallinfo2();
	memory = info.uordblks + info.hblkhd;
#endif
	return {count_entries("/proc/self/task"), count_entries("/proc/self/fd"), memory};
}

#elif defined(_WIN32)

inline ProcessUsage get_process_usage()
{
	ProcessUsage usage{};
	const HANDLE snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPTHREAD, 0);
	THREADENTRY32 thread{};
	thread.dwSize = sizeof(thread);

	for (BOOL found = Thread32First(snapshot, &thread); found; found = Thread32Next(snapshot, &thread)) {
		usage.threads += thread.th32OwnerProcessID == GetCurrentProcessId();
	}

	CloseHandle(snapshot);

	for (uintptr_t handle = 4; handle < 0x10000; handle += 4) { // GetProcessHandleCount() of Wine returns 0
		DWORD flags;
		usage.files += GetHandleInformation(reinterpret_cast<HANDLE>(handle), &flags) != 0;
	}

	HANDLE heaps[100];
	const DWORD heap_count = std::min<DWORD>(GetProcessHeaps(100, heaps), 100);

	for (DWORD i = 0; i < heap_count; i++) {
		PROCESS_HEAP_ENTRY entry{};
		HeapLock(heaps[i]);

		while (HeapWalk(heaps[i], &entry)) {
			usage.memory += (entry.wFlags & PROCESS_HEAP_ENTRY_BUSY) ? entry.cbData : 0;
		}

		HeapUnlock(heaps[i]);
	}

	return usage;
}

#else

inline ProcessUsage get_process_usage() { return {}; }

#endif
