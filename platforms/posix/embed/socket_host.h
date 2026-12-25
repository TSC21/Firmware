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
 * @file socket_host.h
 *
 * The program that PX4 is simulated by, when it is another process: px4 connects
 * to it and gets its steps through a socket.
 */

#pragma once

#include "host_session.h"

#include <condition_variable>
#include <mutex>
#include <vector>

#include <lockstep_host.h>

class SocketHost final : public LockstepHost
{
public:
	~SocketHost();

	/**
	 * @param address "tcp:127.0.0.1:4560", "unix:/path/to/socket" or "fd:3" for a connection that is open already
	 * @param ended is called when the program has gone
	 */
	bool connect(const char *address, void (*ended)());

	/** The startup script has ended. The program gets no answer before that */
	void set_ready();

	bool next_step() override;
	bool next_step(const uint8_t *&input, size_t &input_size) override;
	void time_moved() override { _session.publish(); }
	void send(const uint8_t *, size_t) override {} // the program reads the outputs as topics

private:
	bool receive(void *data, size_t size);
	bool send_all(const std::vector<uint8_t> &data);
	bool wait_for_step();

	int _fd{-1};
	void (*_ended)() {nullptr};
	HostSession _session{};
	std::vector<uint8_t> _request{};
	bool _is_in_step{false};

	std::mutex _mutex{};
	std::condition_variable _changed{};
	bool _is_ready{false};
};
