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

# What a build for Windows needs before project(). The policies, the C runtime and the format of the debug
# information only matter to the compilers with the MSVC ABI (cl.exe, clang-cl, clang --target=*-windows-msvc).

if(CMAKE_HOST_WIN32 AND NOT CMAKE_CXX_COMPILER AND "$ENV{CXX}" STREQUAL "")
	find_program(PX4_ANY_COMPILER NAMES c++ g++ cl clang++ clang-cl)
	if(NOT PX4_ANY_COMPILER)
		message(FATAL_ERROR "No C++ compiler found. Run \"pixi run -m Tools\\setup\\windows powershell\" and build in that window, see "
			"https://docs.px4.io/main/en/dev_setup/dev_env_windows_native")
	endif()
endif()

# CMake starts these compilers with an unoptimized Debug build, and picks that before PX4 chooses
# its own default after project().
if(NOT CMAKE_BUILD_TYPE AND NOT PX4_SUBPROJECT)
	set(CMAKE_BUILD_TYPE "RelWithDebInfo" CACHE STRING "Build type")
endif()

foreach(policy
	CMP0091 # the C runtime comes from CMAKE_MSVC_RUNTIME_LIBRARY
	CMP0092 # no /W3 among the default flags, px4_windows_add_flags() sets the level
	CMP0141 # the debug format comes from CMAKE_MSVC_DEBUG_INFORMATION_FORMAT
	)
	if(POLICY ${policy})
		cmake_policy(SET ${policy} NEW)
	endif()
endforeach()

# The release C runtime DLL in every build type. The debug one is only on machines with Visual Studio
# and can't be redistributed, and prebuilt C++ libraries (such as those of conda-forge) use this one,
# which one process must not mix.
if(NOT DEFINED CMAKE_MSVC_RUNTIME_LIBRARY)
	set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreadedDLL")
endif()

# Debug information inside the object files, as with GCC: ccache can't cache a shared .pdb. The
# linker still writes px4.pdb.
if(NOT DEFINED CMAKE_MSVC_DEBUG_INFORMATION_FORMAT)
	set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT "Embedded")
endif()

# Zenoh doesn't build for Windows yet, boards/px4/sitl/mingw.px4board turns it off for the cross build
if(modules/zenoh IN_LIST config_module_list)
	message(STATUS "Zenoh is not available on Windows, px4 is built without it")
	list(REMOVE_ITEM config_module_list modules/zenoh)
endif()
set(CONFIG_MODULES_ZENOH "")
set(CONFIG_LIB_CDRSTREAM "")
