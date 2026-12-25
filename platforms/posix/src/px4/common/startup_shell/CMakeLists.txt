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

# The shell for px4.exe and for PX4 as a library, which cannot use /bin/sh. It does not depend on the rest of PX4. On Linux
# and macOS, px4 itself runs its startup scripts with /bin/sh.
add_library(px4_startup_shell STATIC
	arithmetic.cpp
	builtins.cpp
	expansion.cpp
	interpreter.cpp
	lexer.cpp
	parser.cpp
	programs.cpp
	shell.cpp
)

target_include_directories(px4_startup_shell INTERFACE ${CMAKE_CURRENT_SOURCE_DIR})

# PX4 builds with -fcheck-new for NuttX, where operator new returns null. Here it throws, and with that option GCC 15
# warns about std::map writing to a null pointer
target_compile_options(px4_startup_shell PRIVATE $<$<CXX_COMPILER_ID:GNU>:-fno-check-new>)

if(WIN32)
	target_link_libraries(px4_startup_shell PUBLIC px4_windows_posix)
else()
	find_package(Threads REQUIRED)
	target_link_libraries(px4_startup_shell PUBLIC Threads::Threads)
endif()

px4_add_unit_gtest(SRC test/ShellTest.cpp
	COMPILE_FLAGS -DPX4_SOURCE_DIR="${PX4_SOURCE_DIR}" $<$<CXX_COMPILER_ID:GNU>:-fno-check-new> # as above
	LINKLIBS px4_startup_shell)
