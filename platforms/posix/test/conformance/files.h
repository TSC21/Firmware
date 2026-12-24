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
 * @file files.h
 *
 * Small helpers for tests with files.
 */

#pragma once

#include "conformance.h"

#include <dirent.h>
#include <fcntl.h>
#include <string.h>
#include <sys/stat.h>

#include <algorithm>

namespace conformance
{

/** Creates a file or replaces its content. */
inline void write_file(const std::string &path, const std::string &content)
{
	const Fd fd{open(path.c_str(), O_CREAT | O_TRUNC | O_WRONLY, 0666)};
	EXPECT_GE(fd, 0) << path << ": " << strerror(errno);
	EXPECT_EQ(write(fd, content.data(), content.size()), static_cast<ssize_t>(content.size()));
}

inline std::string read_file(const std::string &path)
{
	const Fd fd{open(path.c_str(), O_RDONLY)};
	EXPECT_GE(fd, 0) << path << ": " << strerror(errno);
	std::string content;
	char block[4096];
	ssize_t length;

	while ((length = read(fd, block, sizeof(block))) > 0) {
		content.append(block, length);
	}

	EXPECT_EQ(length, 0);
	return content;
}

inline bool exists(const std::string &path)
{
	struct stat status {};
	return lstat(path.c_str(), &status) == 0;
}

inline struct stat status_of(const std::string &path)
{
	struct stat status {};
	EXPECT_EQ(stat(path.c_str(), &status), 0) << path << ": " << strerror(errno);
	return status;
}

inline off_t size_of(const std::string &path) { return status_of(path).st_size; }

/** The names in a folder without "." and "..", sorted. */
inline std::vector<std::string> names_in(const std::string &path)
{
	std::vector<std::string> names;
	DIR *const stream = opendir(path.c_str());
	EXPECT_NE(stream, nullptr) << path << ": " << strerror(errno);

	if (stream) {
		while (const dirent *entry = readdir(stream)) {
			if (strcmp(entry->d_name, ".") != 0 && strcmp(entry->d_name, "..") != 0) {
				names.emplace_back(entry->d_name);
			}
		}

		EXPECT_EQ(closedir(stream), 0);
	}

	std::sort(names.begin(), names.end());
	return names;
}

/** Permissions do not stop the superuser, as in many containers. */
inline bool permissions_apply() { return geteuid() != 0; }

} // namespace conformance
