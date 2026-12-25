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
 * @file network.h
 *
 * What Windows knows about names and interfaces, in types that need no header of Winsock. netdb.cpp,
 * netdb_files.cpp and net_interface.cpp make the structures of POSIX from it.
 */

#pragma once

#include "socket.h"

#include <string>
#include <vector>

namespace px4_posix
{

struct HostAddress {
	int family;
	int type;
	int protocol;
	Address address;
};

/**
 * Looks up a host and a service. Either may be null.
 *
 * @param flags AI_...
 * @return 0 or an error of Winsock
 */
int resolve(const char *host, const char *service, int flags, int family, int type, int protocol,
	    std::vector<HostAddress> &addresses, std::string &canonical_name);

/**
 * The names of an address.
 *
 * @param flags NI_...
 * @return 0 or an error of Winsock
 */
int resolve_address(const struct sockaddr *address, unsigned int length, int flags, std::string &host, std::string &service);

/** IPv6 addresses as text. The first function is false if the text is none. */
bool parse_ipv6(const char *text, unsigned char (&address)[16]);
std::string format_ipv6(const unsigned char (&address)[16]);

struct InterfaceAddress {
	Address address;
	Address netmask;
	Address broadcast; ///< length 0 if there is none
};

struct Interface {
	unsigned int index;
	std::string name;
	unsigned int flags; ///< IFF_...
	std::vector<InterfaceAddress> addresses;
};

std::vector<Interface> list_interfaces();

} // namespace px4_posix
