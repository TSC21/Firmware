############################################################################
#
#   Copyright (c) 2026 PX4 Development Team. All rights reserved.
#
# Redistribution and use in source and binary forms, with or without
# modification, are permitted provided that the following conditions
# are met:
#
# 1. Redistributions of source code must retain the above copyright
#    notice, this list of conditions and the following disclaimer.
# 2. Redistributions in binary form must reproduce the above copyright
#    notice, this list of conditions and the following disclaimer in
#    the documentation and/or other materials provided with the
#    distribution.
# 3. Neither the name PX4 nor the names of its contributors may be
#    used to endorse or promote products derived from this software
#    without specific prior written permission.
#
# THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS
# "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT
# LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS
# FOR A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE
# COPYRIGHT OWNER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT,
# INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING,
# BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS
# OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED
# AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT
# LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN
# ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE
# POSSIBILITY OF SUCH DAMAGE.
#
############################################################################

# The POSIX layer for Windows: one target with everything that belongs to it. PX4 takes the headers
# and definitions for all of its source files from here (platforms/posix/cmake/windows.cmake) and
# links the target into px4.exe.

add_library(px4_windows_posix OBJECT
	posix/fs/flock.cpp
	posix/fs/mman.cpp
	posix/lib/dlfcn.cpp
	posix/net/if_query.cpp
	posix/net/resolver.cpp
	posix/net/socket.cpp
	posix/proc/env.cpp
	posix/proc/ids.cpp
	posix/proc/sched.cpp
	posix/proc/user.cpp
	posix/sys/errno_map.cpp
	posix/sys/ioctl.cpp
	posix/sys/sysconf.cpp
	posix/sys/termios.cpp
	runtime/init.cpp
)

target_include_directories(px4_windows_posix SYSTEM PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/../../../include/windows_shim)
target_include_directories(px4_windows_posix PRIVATE include)

target_link_libraries(px4_windows_posix INTERFACE ws2_32 iphlpapi winmm dbghelp psapi)

if(MSVC OR CMAKE_CXX_SIMULATE_ID STREQUAL "MSVC")
	target_sources(px4_windows_posix PRIVATE
		posix/net/socket_msvc.cpp
		posix/proc/pthread.cpp
		posix/sys/time.cpp
	)

else()
	target_sources(px4_windows_posix PRIVATE posix/net/socket_wrap.cpp)
	target_compile_definitions(px4_windows_posix PUBLIC WINSOCK_API_LINKAGE=) # socket() and the others as plain symbols, for --wrap
	target_link_libraries(px4_windows_posix INTERFACE -lwinpthread)

	foreach(function socket bind listen accept connect setsockopt shutdown recv send recvfrom sendto strerror)
		target_link_options(px4_windows_posix INTERFACE LINKER:--wrap=${function})
	endforeach()
endif()
