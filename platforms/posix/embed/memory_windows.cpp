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
 * @file memory_windows.cpp
 *
 * malloc() and its family with a heap of their own in every copy of the
 * library. Much of PX4's memory is freed only by the end of the process.
 * host.cpp destroys the heap when the copy has been unloaded.
 */

// This file defines functions of the C library, so <stdlib.h> must not hide them behind those of the POSIX layer
#define PX4_POSIX_RUNTIME_STDLIB
#define PX4_POSIX_RUNTIME_STDIO

#include "vehicle.h"

#include <errno.h>

#include <windows.h>

void *get_heap()
{
	static void *volatile heap{nullptr};

	if (heap == nullptr) { // the constructors of the library come first, before there is a second thread
		heap = HeapCreate(0, 0, 0);
	}

	return heap;
}

static void *allocate(DWORD flags, size_t size)
{
	void *const memory = HeapAlloc(get_heap(), flags, size);

	if (memory == nullptr) {
		errno = ENOMEM;
	}

	return memory;
}

extern "C" void *malloc(size_t size) { return allocate(0, size); }

extern "C" void *calloc(size_t count, size_t size)
{
	if (size != 0 && count > SIZE_MAX / size) {
		errno = ENOMEM;
		return nullptr;
	}

	return allocate(HEAP_ZERO_MEMORY, count * size);
}

extern "C" void *realloc(void *memory, size_t size)
{
	if (memory == nullptr) {
		return malloc(size);
	}

	void *const moved = HeapReAlloc(get_heap(), 0, memory, size);

	if (moved == nullptr) {
		errno = ENOMEM;
	}

	return moved;
}

extern "C" void free(void *memory)
{
	if (memory != nullptr) {
		HeapFree(get_heap(), 0, memory);
	}
}
