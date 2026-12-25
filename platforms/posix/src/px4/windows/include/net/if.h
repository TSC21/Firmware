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
 * @file if.h
 *
 * <net/if.h>: network interfaces and the requests SIOCGIF... of ioctl().
 *
 * An interface has the name that Windows shows, for example "Ethernet" or "Wi-Fi", in UTF-8. The
 * loopback interface is "lo" as on Linux, because MAVLink knows it by that name.
 */

#pragma once

#ifdef __GNUC__
#pragma GCC system_header // -Wshadow does not like a function with the name of a struct
#endif

#include <px4_posix/descriptors.h>

#include <sys/ioctl.h>

#define IF_NAMESIZE 256 // Windows allows long names
#define IFNAMSIZ    IF_NAMESIZE

struct if_nameindex {
	unsigned int if_index;
	char *if_name;
};

#ifndef _WINSOCK2API_

#include <sys/socket.h>

#define IFF_UP          0x0001
#define IFF_BROADCAST   0x0002
#define IFF_LOOPBACK    0x0008
#define IFF_POINTOPOINT 0x0010
#define IFF_RUNNING     0x0040
#define IFF_MULTICAST   0x1000

struct ifreq {
	char ifr_name[IFNAMSIZ];

	union {
		struct sockaddr ifru_addr;
		short ifru_flags;
		int ifru_ivalue;
	} ifr_ifru;
};

#define ifr_addr      ifr_ifru.ifru_addr
#define ifr_broadaddr ifr_ifru.ifru_addr
#define ifr_netmask   ifr_ifru.ifru_addr
#define ifr_flags     ifr_ifru.ifru_flags
#define ifr_ifindex   ifr_ifru.ifru_ivalue

struct ifconf {
	int ifc_len; ///< bytes

	union {
		char *ifcu_buf;
		struct ifreq *ifcu_req;
	} ifc_ifcu;
};

#define ifc_buf ifc_ifcu.ifcu_buf
#define ifc_req ifc_ifcu.ifcu_req

#endif // _WINSOCK2API_

PX4_POSIX_INLINE_BEGIN

PX4_POSIX_INLINE void if_freenameindex(struct if_nameindex *list) { px4_posix_if_freenameindex(list); }
PX4_POSIX_INLINE struct if_nameindex *if_nameindex(void) { return px4_posix_if_nameindex(); }

/** `name` has room for IF_NAMESIZE bytes. */
PX4_POSIX_INLINE char *if_indextoname(unsigned int index, char *name) { return px4_posix_if_indextoname(index, name); }
PX4_POSIX_INLINE unsigned int if_nametoindex(const char *name) { return px4_posix_if_nametoindex(name); }

PX4_POSIX_INLINE_END
