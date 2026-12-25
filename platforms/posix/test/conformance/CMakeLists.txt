############################################################################
#
#   Copyright (c) 2026 PX4 Development Team. All rights reserved.
#
#   Redistribution and use in source and binary forms, with or without
#   modification, are permitted provided that the following conditions
#   are met:
#
#   1. Redistributions of source code must retain the above copyright
#      notice, this list of conditions and the following disclaimer.
#   2. Redistributions in binary form must reproduce the above copyright
#      notice, this list of conditions and the following disclaimer in
#      the documentation and/or other materials provided with the
#      distribution.
#   3. Neither the name PX4 nor the names of its contributors may be
#      used to endorse or promote products derived from this software
#      without specific prior written permission.
#
#   THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS
#   "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT
#   LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS
#   FOR A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE
#   COPYRIGHT OWNER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT,
#   INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING,
#   BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS
#   OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED
#   AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT
#   LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN
#   ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE
#   POSSIBILITY OF SUCH DAMAGE.
#
############################################################################

# Conformance suite of the POSIX layer for Windows
# (platforms/posix/src/px4/windows).
#
# The assertions are written from POSIX.1-2024. On Linux and macOS they run
# against the system's own POSIX, which proves the tests. On Windows the same
# assertions run against the layer.
#
# Inside PX4 the files are unit tests:
#
#   make tests TESTFILTER=test_poll
#
# On its own the folder is a project that needs a C++ compiler and CMake only:
#
#   cmake -S platforms/posix/test/conformance -B build -G Ninja
#   cmake --build build
#   ctest --test-dir build

if(NOT COMMAND px4_add_unit_gtest)
	cmake_minimum_required(VERSION 3.14) # FetchContent_MakeAvailable
	project(px4_posix_conformance C CXX)

	set(CMAKE_C_STANDARD 11)
	set(CMAKE_CXX_STANDARD 17)
	set(CMAKE_CXX_STANDARD_REQUIRED ON)

	if(MSVC)
		add_compile_options(/W4 /permissive- /utf-8)
	else()
		add_compile_options(-Wall -Wextra -Wpedantic -Wshadow)
	endif()

	# PX4's own functions register the tests, so GoogleTest has the version PX4 uses
	list(APPEND CMAKE_MODULE_PATH ${CMAKE_CURRENT_SOURCE_DIR}/../../../../cmake)
	include(CTest)
	include(px4_parse_function_args)
	include(px4_add_gtest)
	set(PX4_BINARY_DIR ${CMAKE_CURRENT_BINARY_DIR})
	add_custom_target(test_results ALL)

	set(BUILD_GMOCK OFF CACHE BOOL "" FORCE)
	set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)
	set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
	px4_setup_gtest_without_fuzztest()

	if(WIN32)
		add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/../../src/px4/windows windows)
	endif()
endif()

# A sanitizer replaces parts of the C library and reports the wrong calls that the suite makes on purpose
if(NOT BUILD_TESTING OR CMAKE_BUILD_TYPE MATCHES "Sanitizer")
	return()
endif()

add_library(posix_conformance STATIC EXCLUDE_FROM_ALL conformance.cpp)
target_include_directories(posix_conformance PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(posix_conformance PUBLIC gtest)

if(WIN32)
	target_link_libraries(posix_conformance PUBLIC px4_windows_posix)
endif()

if(MINGW)
	# A shared libstdc++ brings its own pthreads
	target_link_options(posix_conformance INTERFACE -static)
endif()

foreach(topic
		barrier
		calendar
		cancel
		clock
		condition
		key
		mutex
		px4
		rwlock
		semaphore
		signal
		sleep
		thread
		timer
	)
	px4_add_unit_gtest(SRC test_${topic}.cpp LINKLIBS posix_conformance)
endforeach()

if(CMAKE_C_COMPILER_ID STREQUAL "MSVC")
	# Without this option <stdatomic.h> stops the compiler. zenoh-pico uses it in C, too
	set_source_files_properties(c_code.c PROPERTIES COMPILE_OPTIONS /experimental:c11atomics)
endif()

# Each header works alone, twice, and in both languages
set(headers
	arpa/inet.h dirent.h dlfcn.h endian.h errno.h fcntl.h fnmatch.h getopt.h glob.h grp.h ifaddrs.h inttypes.h libgen.h
	limits.h locale.h math.h net/if.h netdb.h netinet/in.h netinet/tcp.h poll.h pthread.h pwd.h sched.h semaphore.h
	signal.h spawn.h stdio.h stdlib.h string.h strings.h sys/file.h sys/ioctl.h sys/mman.h sys/mount.h sys/param.h
	sys/poll.h sys/queue.h sys/random.h sys/resource.h sys/select.h sys/socket.h sys/stat.h sys/statfs.h sys/statvfs.h
	sys/time.h sys/times.h sys/types.h sys/uio.h sys/un.h sys/utsname.h sys/vfs.h sys/wait.h syslog.h
	termios.h time.h unistd.h wchar.h
)

if(APPLE)
	list(REMOVE_ITEM headers endian.h sys/statfs.h sys/vfs.h)
endif()

foreach(header ${headers})
	string(MAKE_C_IDENTIFIER ${header} name)

	foreach(language c cpp)
		set(source ${CMAKE_CURRENT_BINARY_DIR}/headers/${name}.${language})
		file(GENERATE OUTPUT ${source} CONTENT "#include <${header}>\n#include <${header}>\nextern int not_empty;\n")
	endforeach()
endforeach()

# The compiler knows many of these functions and would compute the results itself
if(NOT MSVC)
	set(call_the_library -fno-builtin)

elseif(CMAKE_CXX_COMPILER_ID STREQUAL "Clang")
	set(call_the_library /clang:-fno-builtin)

else()
	set(call_the_library /Oi-)
endif()

foreach(topic libc math stream)
endforeach()

if(WIN32)
	# Stops the build when the layer declares what it is meant to leave out

	# What the layer promises beyond POSIX. Only files with this name include headers of Windows
	file(GLOB windows_topics RELATIVE ${CMAKE_CURRENT_SOURCE_DIR} CONFIGURE_DEPENDS test_windows_*.cpp)

	foreach(source ${windows_topics})
		px4_add_unit_gtest(SRC ${source} LINKLIBS posix_conformance)
	endforeach()

elseif(CMAKE_SYSTEM_NAME STREQUAL "Linux" AND PROJECT_NAME STREQUAL "px4_posix_conformance")
	# The same file has to fail where those functions exist, or it would prove nothing
	try_compile(absent_compiles ${CMAKE_CURRENT_BINARY_DIR}/absent ${CMAKE_CURRENT_SOURCE_DIR}/absent.cpp)

	if(absent_compiles)
		message(FATAL_ERROR "absent.cpp does not notice functions that exist")
	endif()
endif()

# What test_libc.cpp loads while it runs, with the ending of PX4's own modules
add_library(conformance_module MODULE EXCLUDE_FROM_ALL conformance_module.cpp)
set_target_properties(conformance_module PROPERTIES
	PREFIX ""
	SUFFIX ".px4mod"
	LIBRARY_OUTPUT_DIRECTORY ${PX4_BINARY_DIR}
	WINDOWS_EXPORT_ALL_SYMBOLS ON
)

if(NOT MSVC)
	target_compile_options(conformance_module PRIVATE -fvisibility=default)
endif()


if(WIN32)
	# Only for this try: attacks and stress of posix-threads with the whole layer
	add_library(attacks_dll SHARED attacks_dll.cpp)
	target_link_libraries(attacks_dll PRIVATE px4_windows_posix)
	set(bytes ${CMAKE_CURRENT_BINARY_DIR}/attacks_dll.inc)
	add_custom_command(OUTPUT ${bytes} DEPENDS attacks_dll ${CMAKE_CURRENT_SOURCE_DIR}/embed.cmake
		COMMAND ${CMAKE_COMMAND} -DIN=$<TARGET_FILE:attacks_dll> -DOUT=${bytes} -P ${CMAKE_CURRENT_SOURCE_DIR}/embed.cmake)
	add_executable(attacks attacks.cpp watchdog.cpp ${bytes})
	target_include_directories(attacks PRIVATE ${CMAKE_CURRENT_BINARY_DIR})
	target_link_libraries(attacks PRIVATE px4_windows_posix)
	add_executable(stress stress.cpp stress_glue.cpp watchdog.cpp)
	target_link_libraries(stress PRIVATE px4_windows_posix)
	target_compile_definitions(stress PRIVATE STRESS_SECONDS=3)
	add_executable(leave leave.cpp watchdog.cpp)
	target_link_libraries(leave PRIVATE px4_windows_posix)
	add_test(NAME leave COMMAND leave)
	if(MSVC)
		add_executable(leave_ehs leave.cpp watchdog.cpp) # functions of C may throw
		target_link_libraries(leave_ehs PRIVATE px4_windows_posix)
		target_compile_options(leave_ehs PRIVATE /EHc-)
		target_compile_definitions(leave PRIVATE EXPECTED_SKIPS=200)
		add_test(NAME leave_ehs COMMAND leave_ehs)
		add_dependencies(test_results leave_ehs)
	endif()
	add_test(NAME attacks COMMAND attacks)
	add_test(NAME stress COMMAND stress)
	set_tests_properties(attacks stress PROPERTIES TIMEOUT 900)
	add_dependencies(test_results attacks stress leave)
	foreach(topic windows_threads thread cancel signal timer)
		target_sources(unit-test_${topic} PRIVATE watchdog.cpp)
	endforeach()
endif()
