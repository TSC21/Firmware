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
 * @file test_file.cpp
 *
 * Regular files: opening, reading, writing, positions, sizes, attributes and names.
 */

#include "conformance.h"

#include <fcntl.h>

using File = conformance::TempFolder;

TEST_F(File, WhatIsWrittenCanBeReadBack)
{
	// GIVEN: a new file with four bytes, two of them line ends
	const std::string name = path("data");
	int fd = open(name.c_str(), O_CREAT | O_EXCL | O_RDWR, 0644);
	ASSERT_GE(fd, 0);
	EXPECT_EQ(write(fd, "a\nb\n", 4), 4);

	// WHEN: it is read from the start
	char data[8] {};
	EXPECT_EQ(lseek(fd, 0, SEEK_SET), 0);

	// THEN: the bytes are the same, and the next read reports the end of the file
	EXPECT_EQ(read(fd, data, sizeof(data)), 4);
	EXPECT_STREQ(data, "a\nb\n");
	EXPECT_EQ(read(fd, data, sizeof(data)), 0);
	EXPECT_EQ(close(fd), 0);
}

TEST_F(File, OpenReportsAMissingFile)
{
	EXPECT_ERRNO(open(path("missing").c_str(), O_RDONLY), ENOENT);
}
