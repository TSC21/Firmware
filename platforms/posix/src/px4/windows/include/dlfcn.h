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
 * @file dlfcn.h
 *
 * <dlfcn.h>: libraries that a program loads while it runs.
 *
 * Limits against POSIX:
 *
 *  - Windows binds all functions of a library when it is loaded, and to one library by its name. So
 *    RTLD_LAZY and RTLD_NOW are the same, and so are RTLD_LOCAL and RTLD_GLOBAL.
 *  - A program or library has only the symbols that it exports. dladdr() finds no others.
 *  - No library stands in front of another one with the same symbol, so RTLD_NEXT is not declared.
 *  - A name without a slash is looked for in the directory of the program and in that of Windows.
 */

#pragma once

#include <px4_posix/linkage.h>

#define RTLD_LOCAL  0x000
#define RTLD_LAZY   0x001
#define RTLD_NOW    0x002
#define RTLD_GLOBAL 0x100

#define RTLD_DEFAULT ((void *)0) // the program and everything it has loaded

typedef struct {
	const char *dli_fname; // file of the program or library
	void *dli_fbase;       // where it is in memory
	const char *dli_sname; // the exported symbol at or before the address, or null
	void *dli_saddr;       // its address
} Dl_info;

typedef Dl_info Dl_info_t; // the name in POSIX

PX4_POSIX_C_BEGIN

int px4_posix_dladdr(const void *address, Dl_info *information);
int px4_posix_dlclose(void *library);
char *px4_posix_dlerror(void);
void *px4_posix_dlopen(const char *path, int flags);
void *px4_posix_dlsym(void *library, const char *name);

PX4_POSIX_C_END

PX4_POSIX_INLINE_BEGIN

PX4_POSIX_INLINE int dladdr(const void *address, Dl_info *information) { return px4_posix_dladdr(address, information); }
PX4_POSIX_INLINE int dlclose(void *library) { return px4_posix_dlclose(library); }
PX4_POSIX_INLINE char *dlerror(void) { return px4_posix_dlerror(); }
PX4_POSIX_INLINE void *dlopen(const char *path, int flags) { return px4_posix_dlopen(path, flags); }
PX4_POSIX_INLINE void *dlsym(void *library, const char *name) { return px4_posix_dlsym(library, name); }

PX4_POSIX_INLINE_END
