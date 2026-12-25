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
 * @file runtime.cpp
 */

#define PX4_POSIX_RUNTIME_STDIO // <stdio.h> declares the functions of the runtime in this file

#include "descriptor.h"
#include "runtime.h"

namespace px4_posix
{
namespace runtime
{

void clear_error(FILE *file) { clearerr(file); }

int close(FILE *file)
{
	forget(_fileno(file)); // the runtime closes the descriptor itself
	return fclose(file);
}

int flush(FILE *file) { return fflush(file); }
int get(FILE *file) { return getc(file); }
bool has_failed(FILE *file) { return ferror(file); }
bool is_at_end(FILE *file) { return feof(file); }
void lock(FILE *file) { _lock_file(file); }
int number(FILE *file) { return _fileno(file); }

size_t read(void *data, size_t count, FILE *file) { return fread(data, 1, count, file); }
int seek(FILE *file, off_t offset, int whence) { return _fseeki64(file, offset, whence); }
int set_buffer(FILE *file, char *buffer, int mode, size_t size) { return setvbuf(file, buffer, mode, size); }
off_t tell(FILE *file) { return _ftelli64(file); }
int unget(int character, FILE *file) { return ungetc(character, file); }
void unlock(FILE *file) { _unlock_file(file); }
size_t write(const void *data, size_t count, FILE *file) { return fwrite(data, 1, count, file); }

} // namespace runtime
} // namespace px4_posix
