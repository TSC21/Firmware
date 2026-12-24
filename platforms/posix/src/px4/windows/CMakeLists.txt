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

# The POSIX layer for Windows. A program that links px4_windows_posix finds the
# POSIX headers of include/ in front of those of the C runtime. The folder has
# no other dependency, so it also builds outside PX4:
#
#   add_subdirectory(platforms/posix/src/px4/windows)
#   target_link_libraries(my_program PRIVATE px4_windows_posix)

file(GLOB sources CONFIGURE_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/posix/*.cpp)

add_library(px4_windows_posix STATIC ${sources})

target_compile_features(px4_windows_posix PRIVATE cxx_std_17)

target_include_directories(px4_windows_posix PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)

target_compile_definitions(px4_windows_posix
	PUBLIC
		# The headers of the C runtime offer ISO C only and leave the names of POSIX to the layer
		_CRT_DECLARE_NONSTDC_NAMES=0 # Microsoft's runtime
		NO_OLDNAMES                  # mingw-w64
	PRIVATE
		_CRT_SECURE_NO_WARNINGS # advice to use functions of Microsoft instead of ISO C
		_WIN32_WINNT=0x0A00     # Windows 10
		NOMINMAX
		WIN32_LEAN_AND_MEAN
)

target_link_libraries(px4_windows_posix
	PUBLIC
		iphlpapi        # network interfaces
		synchronization # WaitOnAddress
		ws2_32          # sockets
)
