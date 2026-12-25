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
 * @file inet.h
 *
 * <arpa/inet.h>: addresses as text.
 */

#pragma once

#include <netinet/in.h>

#ifndef _WINSOCK2API_

PX4_POSIX_INLINE_BEGIN

/** Also takes the short forms of BSD: "127.1", "0x7f000001". Returns 0 for text that is no address. */
PX4_POSIX_INLINE int inet_aton(const char *text, struct in_addr *address)
{
	return px4_posix_inet_aton(text, &address->s_addr);
}

PX4_POSIX_INLINE in_addr_t inet_addr(const char *text)
{
	in_addr_t address;
	return px4_posix_inet_aton(text, &address) ? address : INADDR_NONE;
}

/** The text is valid until the next call in the same thread. */
PX4_POSIX_INLINE char *inet_ntoa(struct in_addr address) { return px4_posix_inet_ntoa(address.s_addr); }

PX4_POSIX_INLINE const char *inet_ntop(int family, const void *address, char *buffer, socklen_t size)
{
	return px4_posix_inet_ntop(family, address, buffer, size);
}

PX4_POSIX_INLINE int inet_pton(int family, const char *text, void *address)
{
	return px4_posix_inet_pton(family, text, address);
}

PX4_POSIX_INLINE_END

#endif // _WINSOCK2API_
