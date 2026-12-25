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
 * @file terminals.h
 *
 * Two connected terminals for tests: what is written to one can be read from the other.
 */

#pragma once

#include "conformance.h"

#include <fcntl.h>
#include <stdlib.h>
#include <string.h>
#include <termios.h>

namespace conformance
{

/**
 * Where the system has pseudo terminals, `port` is one and `peer` its other side. Windows has none that are opened by
 * name. There the environment variable CONFORMANCE_TERMINALS names two serial ports that are connected with each
 * other, for example "COM33,COM34", and without it the tests that need a terminal are skipped.
 */
struct TerminalPair {
	TerminalPair()
	{
#ifdef _WIN32
		const char *const names = getenv("CONFORMANCE_TERMINALS");
		const char *const comma = names ? strchr(names, ',') : nullptr;

		if (comma) {
			name.assign(names, comma);
			port.reset(open(name.c_str(), O_RDWR | O_NOCTTY));
			peer.reset(open(comma + 1, O_RDWR | O_NOCTTY));
		}

#else
		peer.reset(posix_openpt(O_RDWR | O_NOCTTY));

		if (peer >= 0 && grantpt(peer) == 0 && unlockpt(peer) == 0) {
			name = ptsname(peer);
			port.reset(open(name.c_str(), O_RDWR | O_NOCTTY));
		}

#endif
	}

	bool available() const { return port >= 0 && peer >= 0; }

	/** Bytes go through unchanged, and a read waits for the first one. */
	void make_raw() const
	{
		for (int fd : {static_cast<int>(port), static_cast<int>(peer)}) {
			termios settings{};

			if (tcgetattr(fd, &settings) == 0) {
				cfmakeraw(&settings);
				settings.c_cflag |= CREAD | CLOCAL;
				settings.c_cc[VMIN] = 1;
				settings.c_cc[VTIME] = 0;
				EXPECT_EQ(tcsetattr(fd, TCSANOW, &settings), 0);
			}
		}
	}

	std::string name;
	Fd port;
	Fd peer;
};

} // namespace conformance
