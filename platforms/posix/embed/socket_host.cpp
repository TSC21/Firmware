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
 * @file socket_host.cpp
 */

#include "socket_host.h"

#include <errno.h>
#include <string.h>
#include <unistd.h>

#include <arpa/inet.h>
#include <netinet/in.h>
#include <netinet/tcp.h>
#include <sys/socket.h>
#include <sys/un.h>

#include <px4_platform_common/log.h>

#if !defined(MSG_NOSIGNAL)
#define MSG_NOSIGNAL 0 // macOS has SO_NOSIGPIPE, see connect()
#endif

SocketHost::~SocketHost()
{
	if (_fd >= 0) {
		::close(_fd);
	}
}

bool SocketHost::connect(const char *address, void (*ended)())
{
	_ended = ended;
	const std::string text{address};
	int ret = -1;

	if (text.rfind("fd:", 0) == 0) {
		_fd = atoi(text.c_str() + 3);
		ret = 0;

	} else if (text.rfind("unix:", 0) == 0) {
		sockaddr_un remote{};
		remote.sun_family = AF_UNIX;
		strncpy(remote.sun_path, text.c_str() + 5, sizeof(remote.sun_path) - 1);
		_fd = socket(AF_UNIX, SOCK_STREAM, 0);
		ret = ::connect(_fd, reinterpret_cast<const sockaddr *>(&remote), sizeof(remote));

	} else if (text.rfind("tcp:", 0) == 0 && text.rfind(':') > 4) {
		const size_t colon = text.rfind(':');
		sockaddr_in remote{};
		remote.sin_family = AF_INET;
		remote.sin_addr.s_addr = inet_addr(text.substr(4, colon - 4).c_str());
		remote.sin_port = htons(static_cast<uint16_t>(atoi(text.c_str() + colon + 1)));
		_fd = socket(AF_INET, SOCK_STREAM, 0);
		ret = ::connect(_fd, reinterpret_cast<const sockaddr *>(&remote), sizeof(remote));
		const int yes = 1;
		setsockopt(_fd, IPPROTO_TCP, TCP_NODELAY, reinterpret_cast<const char *>(&yes), sizeof(yes));
	}

	if (ret != 0) {
		PX4_ERR("no connection to the simulation program at %s: %s", address, strerror(errno));
		return false;
	}

#if defined(SO_NOSIGPIPE)
	const int yes = 1;
	setsockopt(_fd, SOL_SOCKET, SO_NOSIGPIPE, &yes, sizeof(yes)); // as a library PX4 must not end the program with a signal
#endif

	LockstepHost::instance = this;
	return true;
}

void SocketHost::set_ready()
{
	const std::lock_guard<std::mutex> lock{_mutex};
	_is_ready = true;
	_changed.notify_all();
}

bool SocketHost::receive(void *data, size_t size)
{
	char *next = static_cast<char *>(data);

	while (size > 0) {
		const ssize_t received = ::recv(_fd, next, size, 0);

		if (received < 0 && errno == EINTR) {
			continue;
		}

		if (received <= 0) {
			return false;
		}

		next += received;
		size -= static_cast<size_t>(received);
	}

	return true;
}

bool SocketHost::send_all(const std::vector<uint8_t> &data)
{
	size_t done = 0;

	while (done < data.size()) {
		const ssize_t sent = ::send(_fd, reinterpret_cast<const char *>(data.data()) + done, data.size() - done, MSG_NOSIGNAL);

		if (sent <= 0 && errno != EINTR) {
			return false;
		}

		done += sent > 0 ? static_cast<size_t>(sent) : 0;
	}

	return true;
}

/** Answers every request that is not a step. @return false if the program has gone */
bool SocketHost::wait_for_step()
{
	if (_is_in_step) {
		_is_in_step = false;

		if (!send_all(_session.end())) {
			return false;
		}
	}

	while (true) {
		sitl_link::Header header;
		_request.resize(sizeof(header));

		if (!receive(_request.data(), sizeof(header))) {
			return false;
		}

		memcpy(&header, _request.data(), sizeof(header));

		if (header.size > 1u << 20) {
			return false;
		}

		_request.resize(sizeof(header) + header.size);

		if (!receive(_request.data() + sizeof(header), header.size)) {
			return false;
		}

		{
			std::unique_lock<std::mutex> lock{_mutex};
			_changed.wait(lock, [this] { return _is_ready; });
		}

		if (!_session.begin(_request.data(), _request.size())) {
			PX4_ERR("the simulation program speaks another version of the link");
			return false;
		}

		if (_session.is_step()) {
			_is_in_step = true;
			return true;
		}

		if (!send_all(_session.end())) {
			return false;
		}
	}
}

bool SocketHost::next_step(const uint8_t *&input, size_t &input_size)
{
	if (!wait_for_step()) {
		_ended();
		return false;
	}

	input = _session.simulator_messages().data();
	input_size = _session.simulator_messages().size();
	return true;
}

bool SocketHost::next_step()
{
	const uint8_t *input;
	size_t input_size;
	return next_step(input, input_size);
}
