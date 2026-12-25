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
 * @file terminal.h
 *
 * What <termios.h> needs from a terminal: a serial port or the console.
 */

#pragma once

#include "descriptor.h"

#include <termios.h>

#include <string>

namespace px4_posix
{

class Terminal : public Object
{
public:
	Terminal(Kind terminal_kind, int open_flags) : Object(terminal_kind, open_flags) {}

	/** The path that open() takes, for ttyname(). */
	virtual std::string name() const = 0;

	virtual int get_attributes(struct termios &attributes) = 0;

	/** Attributes that the terminal does not have stay unchanged, as POSIX wants. */
	virtual int set_attributes(const struct termios &attributes) = 0;

	/** True while bytes that were written have not left the computer. */
	virtual bool is_sending() = 0;

	/** Discards what has not been read or sent. */
	virtual int discard(bool input, bool output) = 0;

	/** @param action TCOOFF, TCOON, TCIOFF or TCION */
	virtual int flow(int action) = 0;

	/** Starts or ends a break. */
	virtual int set_break(bool on) = 0;

	virtual int get_size(struct winsize &size) = 0;
	virtual int set_size(const struct winsize &size) = 0;

	int ioctl(unsigned long request, void *argument) override;
	ssize_t blocking_read(void *buffer, size_t count) override;

protected:
	/** When a read() returns: VMIN, and VTIME in tenths of a second. */
	struct ReadRules {
		unsigned int minimum;
		unsigned int time;
	};

	virtual ReadRules read_rules() const = 0;

	/** How many bytes make the terminal READABLE. */
	int readable_bytes() const
	{
		// With VMIN and without VTIME, a read() blocks until so many bytes are there. While one
		// collects them itself, it wants to see every byte
		const ReadRules rules = read_rules();
		return _collecting || rules.time || !rules.minimum ? 1 : static_cast<int>(rules.minimum);
	}

private:
	std::atomic<int> _collecting{0}; ///< threads that are in blocking_read()
};

/** Opens a serial port. Null with errno, which is 0 if `path` is not the name of one. In serial.cpp. */
Terminal *open_serial_port(const char *path, int flags);
bool is_serial_port(const char *path);

/** Opens the console, as open_serial_port(). In console.cpp. */
Terminal *open_console(const char *path, int flags);
bool is_console(const char *path);

} // namespace px4_posix
