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
 * @file aligned_memory.cpp
 *
 * Memory with an alignment.
 *
 * malloc() of the runtime gives multiples of 16. For more there is _aligned_malloc(), but then only
 * _aligned_free() takes the memory back, and POSIX promises that free() and realloc() do. So the layer
 * has these two as well. They look whether a block is one of those, and pass on all others.
 */

#define PX4_POSIX_RUNTIME_STDLIB // <stdlib.h> declares the functions of the runtime in this file,
#define PX4_POSIX_RUNTIME_STDIO  // and so does <stdio.h>, because perror() is in both

#include <errno.h>
#include <malloc.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include <algorithm>
#include <atomic>
#include <unordered_map>

#include <windows.h>

namespace
{

constexpr size_t kUsualAlignment = 16;

using Blocks = std::unordered_map<void *, size_t>;

SRWLOCK lock = SRWLOCK_INIT;
std::atomic<size_t> count{0}; ///< without such a block free() has nothing to look for

/** The blocks with a larger alignment and their sizes. They stay until the end, because objects can free memory after main(). */
Blocks &blocks()
{
	static Blocks *const all = new Blocks;
	return *all;
}

class Locked
{
public:
	Locked() { AcquireSRWLockExclusive(&lock); }
	~Locked() { count = blocks().size(); ReleaseSRWLockExclusive(&lock); }
};

bool can_be_aligned(void *memory) { return count != 0 && reinterpret_cast<uintptr_t>(memory) % (2 * kUsualAlignment) == 0; }

} // namespace

extern "C" void *px4_posix_aligned_alloc(size_t alignment, size_t size)
{
	if (alignment == 0 || (alignment & (alignment - 1)) != 0) {
		errno = EINVAL;
		return nullptr;
	}

	if (alignment <= kUsualAlignment) {
		return malloc(size);
	}

	void *const memory = _aligned_malloc(std::max<size_t>(size, 1), alignment);

	if (memory == nullptr) {
		errno = ENOMEM;
		return nullptr;
	}

	const Locked guard;
	blocks()[memory] = size;
	return memory;
}

extern "C" int px4_posix_posix_memalign(void **memory, size_t alignment, size_t size)
{
	const int error = errno; // the result says it all
	void *const block = alignment % sizeof(void *) == 0 ? px4_posix_aligned_alloc(alignment, size) : (errno = EINVAL, nullptr);
	const int reason = errno;
	errno = error;

	if (block == nullptr) {
		return reason;
	}

	*memory = block;
	return 0;
}

extern "C" void px4_posix_free(void *memory)
{
	if (can_be_aligned(memory)) {
		const Locked guard;

		if (blocks().erase(memory) != 0) {
			_aligned_free(memory);
			return;
		}
	}

	free(memory);
}

extern "C" void *px4_posix_realloc(void *memory, size_t size)
{
	size_t old_size = SIZE_MAX;

	if (can_be_aligned(memory)) {
		const Locked guard;
		const auto found = blocks().find(memory);
		old_size = found != blocks().end() ? found->second : SIZE_MAX;
	}

	const bool is_aligned = old_size != SIZE_MAX;
	void *const result = is_aligned ? malloc(size) : realloc(memory, size); // the alignment is lost, as on other systems

	if (result == nullptr && size != 0) {
		errno = ENOMEM; // Wine does not say so
	}

	if (is_aligned && result != nullptr) {
		memcpy(result, memory, std::min(old_size, size));
		px4_posix_free(memory);
	}

	return result;
}
