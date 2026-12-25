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
 * @file linkage.h
 *
 * How the POSIX names reach the layer.
 *
 * read(), bind(), unlink() and many other names exist on Windows as well, as C functions of the
 * C runtime or of Winsock with other types and another behaviour. The headers of the layer define
 * them as inline functions that forward to functions with the prefix px4_posix_, so that the two
 * never meet in the linker:
 *
 *  - In C++ they have C++ linkage, also inside an extern "C" block of the including file. Every
 *    file sees the same function, and &read is the same address everywhere.
 *  - In C they are static inline functions.
 *
 * No macro renames anything: members called open(), close() or poll() stay what they are.
 */

#pragma once

#ifdef __cplusplus

#define PX4_POSIX_C_BEGIN extern "C" {
#define PX4_POSIX_C_END }

#define PX4_POSIX_INLINE_BEGIN extern "C++" {
#define PX4_POSIX_INLINE_END }
#define PX4_POSIX_INLINE inline

#else

#define PX4_POSIX_C_BEGIN
#define PX4_POSIX_C_END

#define PX4_POSIX_INLINE_BEGIN
#define PX4_POSIX_INLINE_END
#define PX4_POSIX_INLINE static inline

#endif

// Not _Noreturn: cl.exe has it from C11 on, and libraries are built as older C
#ifdef _MSC_VER
#define PX4_POSIX_NO_RETURN __declspec(noreturn)
#else
#define PX4_POSIX_NO_RETURN __attribute__((noreturn))
#endif
