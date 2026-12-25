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
 * @file filesystem.h
 *
 * What more than one file of the layer needs to know about the entries of a directory.
 */

#pragma once

#include "path.h"

#include <sys/stat.h>

namespace px4_posix
{

/** The type of a file, S_IFREG and so on, from its attributes and the tag of its reparse point. */
mode_t file_type(DWORD attributes, DWORD reparse_tag);

/** The type of an open file, or 0 if Windows does not tell. */
mode_t file_type(HANDLE handle);

/** The target of a link as readlink() returns it. False if the open file is not a link. */
bool link_target(HANDLE link, std::string &target);

/** True if umask() leaves the owner the right to write in a file that is created with this mode. */
bool is_created_writable(mode_t mode);

/** Fills in what stat() returns for an open file or directory. */
int stat_handle(HANDLE handle, struct stat &status);

/** Removes a file or an empty directory at once, also while it is open. Needs DELETE access. */
bool remove_name(HANDLE handle);

/** A name that no other file has, from 128 random bits. For files that no program looks for by name. */
std::wstring unique_name();

} // namespace px4_posix
