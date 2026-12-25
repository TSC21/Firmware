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
 * @file strings.h
 *
 * <strings.h>, with the BSD functions that POSIX has removed and that much code still uses.
 */

#pragma once

#ifdef __GNUC__
#pragma GCC system_header // the compiler knows functions with some of these names
#endif

#include <string.h>

PX4_POSIX_C_BEGIN

int px4_posix_ffsll(unsigned long long value);

PX4_POSIX_C_END

PX4_POSIX_INLINE_BEGIN

PX4_POSIX_INLINE int ffs(int value) { return px4_posix_ffsll((unsigned int)value); }
PX4_POSIX_INLINE int ffsl(long value) { return px4_posix_ffsll((unsigned long)value); }
PX4_POSIX_INLINE int ffsll(long long value) { return px4_posix_ffsll((unsigned long long)value); }
PX4_POSIX_INLINE int strcasecmp(const char *a, const char *b) { return _stricmp(a, b); }
PX4_POSIX_INLINE int strncasecmp(const char *a, const char *b, size_t size) { return _strnicmp(a, b, size); }

PX4_POSIX_INLINE int bcmp(const void *a, const void *b, size_t size) { return memcmp(a, b, size); }
PX4_POSIX_INLINE void bcopy(const void *from, void *to, size_t size) { memmove(to, from, size); }
PX4_POSIX_INLINE void bzero(void *memory, size_t size) { memset(memory, 0, size); }
PX4_POSIX_INLINE char *index(const char *text, int character) { return (char *)strchr(text, character); }
PX4_POSIX_INLINE char *rindex(const char *text, int character) { return (char *)strrchr(text, character); }

PX4_POSIX_INLINE_END
