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
 * @file ioctl.h
 *
 * <sys/ioctl.h>: the requests that PX4 uses for descriptors, network interfaces and terminals. A
 * request that an object does not know fails with ENOTTY.
 */

#pragma once

#include <px4_posix/descriptors.h>

#include <stdarg.h>
#include <termios.h> // struct winsize

// PX4 numbers the requests to its own devices with _IO(). Word for word as in <winsock2.h>, so that a
// file can include both headers in any order
#define IOC_VOID 0x20000000
#define _IO(x,y) (IOC_VOID|((x)<<8)|(y))

// The values of Winsock, because a file that includes both headers may call ioctlsocket() with them
#define FIONREAD       0x4004667F // int *: bytes that can be read
#define FIONBIO        0x8004667E // int *: O_NONBLOCK
#define SIOCATMARK     0x40047307 // int *: 1 at the mark of out-of-band data

#define SIOCGIFCONF    0x8912 // struct ifconf *
#define SIOCGIFFLAGS   0x8913 // struct ifreq *, as the next ones
#define SIOCGIFADDR    0x8915
#define SIOCGIFBRDADDR 0x8919
#define SIOCGIFNETMASK 0x891b
#define SIOCGIFINDEX   0x8933

#define TIOCGWINSZ     0x5413 // struct winsize *
#define TIOCSWINSZ     0x5414
#define TIOCMGET       0x5415 // int *: the modem lines below
#define TIOCMBIS       0x5416
#define TIOCMBIC       0x5417
#define TIOCMSET       0x5418
#define TIOCOUTQ       0x5411 // int *: bytes that wait to be sent
#define TIOCEXCL       0x540C // a COM port is always exclusive
#define TIOCSBRK       0x5427
#define TIOCCBRK       0x5428

#define TIOCM_DTR      0x002
#define TIOCM_RTS      0x004
#define TIOCM_CTS      0x020
#define TIOCM_CAR      0x040
#define TIOCM_CD       TIOCM_CAR
#define TIOCM_RNG      0x080
#define TIOCM_RI       TIOCM_RNG
#define TIOCM_DSR      0x100

PX4_POSIX_INLINE_BEGIN

PX4_POSIX_INLINE int ioctl(int fd, unsigned long request, ...)
{
	va_list arguments;
	va_start(arguments, request);
	void *const argument = va_arg(arguments, void *);
	va_end(arguments);
	return px4_posix_ioctl(fd, request, argument);
}

PX4_POSIX_INLINE_END
