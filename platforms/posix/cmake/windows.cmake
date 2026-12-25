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

# The Windows side of the POSIX platform: everything the build needs that the other systems don't.
#
# Compilers, told apart by what they are rather than by name:
#   MSVC				set by CMake for the command line of cl.exe: cl.exe and clang-cl
#   CMAKE_CXX_SIMULATE_ID = "MSVC"	Clang with the C++ ABI and the C runtime of Visual C++: clang-cl
#					and clang --target=*-windows-msvc, which takes the options of GCC
#   neither				MinGW-w64: GCC, or clang --target=*-windows-gnu

# The generators get their file lists on the command line, which ends at 32767 characters. With a
# longer path than this the longest one no longer fits.
set(PX4_WINDOWS_MAX_PATH_LENGTH 50)
string(LENGTH "${PX4_SOURCE_DIR}" path_length)

if(CMAKE_HOST_WIN32 AND path_length GREATER PX4_WINDOWS_MAX_PATH_LENGTH)
	message(FATAL_ERROR "The path of the PX4 directory has ${path_length} characters, Windows builds take up to "
		"${PX4_WINDOWS_MAX_PATH_LENGTH}: ${PX4_SOURCE_DIR}\nMove it to a shorter path, for example C:/src/PX4-Autopilot")
endif()

# The libraries that PX4 links on Linux. The threads are in the POSIX layer, the C runtime has the
# rest. As targets they keep the target_link_libraries() calls the same on every system.
foreach(library m rt pthread dl)
	if(NOT TARGET ${library})
		add_library(${library} INTERFACE IMPORTED GLOBAL)
	endif()
endforeach()

set_property(TARGET pthread PROPERTY INTERFACE_LINK_LIBRARIES px4_windows_posix)

#=============================================================================
#
#	px4_windows_add_flags
#
#	Compile options for the whole tree, after px4_add_common_flags().
#
function(px4_windows_add_flags)

	add_compile_definitions(__PX4_WINDOWS)

	if(MSVC OR CMAKE_CXX_SIMULATE_ID STREQUAL "MSVC")
		add_compile_definitions(_CRT_SECURE_NO_WARNINGS) # advice to use functions that only Microsoft has

	else()
		add_compile_options(-mno-ms-bitfields) # bit-fields of packed structs as on Linux

		# programs and modules run without the DLLs of the compiler
		add_link_options(-static)
	endif()

	# To GCC for Windows, "printf" means the formats of msvcrt.dll, which has no %zu. PX4's log functions
	# print with the POSIX layer. "gnu_printf" are the formats of ISO C
	if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
		add_compile_definitions(__printf__=__gnu_printf__)
	endif()

	# The warning level comes from px4_add_common_flags(), see windows_msvc_options.cmake
	if(MSVC)
		add_compile_options(
			/utf-8
			/bigobj
			/permissive-
			/Zc:__cplusplus
			/Zc:inline
			/Zc:preprocessor
		)
	endif()

	if(CMAKE_CXX_COMPILER_ID STREQUAL "MSVC")
		add_compile_options(
			/w14302 /w14311 /w14312 # a pointer cut to 32 bits: long has 32 bits here

			/wd4127 # conditional expression is constant
			/wd4200 # flexible array members
			/wd4201 # anonymous structs
			/wd4244 /wd4245 /wd4267 /wd4305 /wd4310 # conversions, -Wconversion is off for GCC too
			/wd4324 # padding from alignas
		)
	endif()

	# The POSIX layer. Every source file sees its headers in front of those of the compiler. The folders are
	# written out, because the build of Micro-XRCE-DDS-Client gets the include folders of PX4 as options
	add_subdirectory(${PX4_SOURCE_DIR}/platforms/posix/src/px4/windows ${PX4_BINARY_DIR}/platforms/posix/src/px4/windows)
	get_target_property(include_dirs px4_windows_posix INTERFACE_INCLUDE_DIRECTORIES)
	get_target_property(definitions px4_windows_posix INTERFACE_COMPILE_DEFINITIONS)
	include_directories(BEFORE SYSTEM ${include_dirs})
	add_compile_definitions(${definitions})

endfunction()

#=============================================================================
#
#	px4_windows_configure_executable
#
#	Link settings of px4.exe.
#
#	Usage:
#		px4_windows_configure_executable(<target>)
#
function(px4_windows_configure_executable target)

	set(source_dir ${PX4_SOURCE_DIR}/platforms/posix/src/px4/windows/px4)
	target_sources(${target} PRIVATE ${source_dir}/main.cpp ${source_dir}/startup_script.cpp)
	target_compile_definitions(${target} PRIVATE __PX4_SITL_MAIN_OVERRIDE SITL_MAIN=px4_main) # called by the main() there
	target_link_libraries(${target} PRIVATE px4_shell)

	if(MSVC OR CMAKE_CXX_SIMULATE_ID STREQUAL "MSVC")
		set_target_properties(${target} PROPERTIES WINDOWS_EXPORT_ALL_SYMBOLS ON)

		# the modules loaded at run time also use these, which come from a static library
		foreach(symbol px4_log_error px4_log_info px4_log_modulename px4_log_warn)
			target_link_options(${target} PRIVATE LINKER:/EXPORT:${symbol})
		endforeach()

		# the same input gives the same file: no time of the link in it
		target_link_options(${target} PRIVATE LINKER:/Brepro LINKER:/INCREMENTAL:NO LINKER:/OPT:REF LINKER:/OPT:ICF)

	else()
		target_link_options(${target} PRIVATE LINKER:--export-all-symbols)

		# ld reads every static library once, and those of PX4 need each other
		set(CMAKE_CXX_LINK_EXECUTABLE "${CMAKE_CXX_LINK_EXECUTABLE}")
		string(REPLACE "<LINK_LIBRARIES>" "-Wl,--start-group <LINK_LIBRARIES> -Wl,--end-group"
			CMAKE_CXX_LINK_EXECUTABLE "${CMAKE_CXX_LINK_EXECUTABLE}")
		set(CMAKE_CXX_LINK_EXECUTABLE "${CMAKE_CXX_LINK_EXECUTABLE}" PARENT_SCOPE)
	endif()

	# run the tests of a cross build with Wine
	if(CMAKE_CROSSCOMPILING AND NOT CMAKE_HOST_WIN32)
		find_program(PX4_WINE NAMES wine wine64)

		if(PX4_WINE)
			set_target_properties(${target} PROPERTIES CROSSCOMPILING_EMULATOR ${PX4_WINE})
		endif()
	endif()

endfunction()

#=============================================================================
#
#	px4_windows_create_command_links
#
#	Create a hard link to the executable for every module command. Symbolic
#	links need a privilege on Windows, hard links don't.
#
#	Usage:
#		px4_windows_create_command_links(<target> <name>...)
#
function(px4_windows_create_command_links target)

	# The linker replaces the executable, so the links of an earlier build still hold the old one
	list(TRANSFORM ARGN APPEND ".exe" OUTPUT_VARIABLE links)
	add_custom_command(TARGET ${target} POST_BUILD
		COMMAND ${CMAKE_COMMAND} -E rm -f ${links}
		WORKING_DIRECTORY ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}
	)

	foreach(link ${links})
		add_custom_command(TARGET ${target} POST_BUILD
			COMMAND ${CMAKE_COMMAND} -E create_hardlink ${target}.exe ${link}
			WORKING_DIRECTORY ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}
		)
	endforeach()

endfunction()

#=============================================================================
#
#	px4_windows_nested_project
#
#	What the nested build of Micro-XRCE-DDS-Client needs to use the POSIX layer.
#
#	Usage:
#		px4_windows_nested_project(<out-var> <flags-var>...)
#
#	Input:
#		flags-var	: variables with compiler flags, gets the definitions of the layer
#
#	Output:
#		out-var		: arguments for ExternalProject_Add()
#
function(px4_windows_nested_project out_var)

	get_target_property(definitions px4_windows_posix INTERFACE_COMPILE_DEFINITIONS)
	list(TRANSFORM definitions PREPEND "-D")
	string(JOIN " " definitions ${definitions})

	foreach(flags_var ${ARGN})
		string(REPLACE "/DWIN32" "" flags "${${flags_var}}") # a default of CMake
		set(${flags_var} "${flags} ${definitions} -UWIN32" PARENT_SCOPE) # the name by which it chooses the clock of Windows
	endforeach()

	# It chooses its transports by the name of the system. PX4 works with the descriptors of those for POSIX
	set(include_file ${CMAKE_CURRENT_BINARY_DIR}/posix_system.cmake)
	file(WRITE ${include_file} "set(CMAKE_SYSTEM_NAME POSIX)\n")
	set(args CMAKE_ARGS -DCMAKE_PROJECT_microxrcedds_client_INCLUDE=${include_file}
		-DCMAKE_POLICY_DEFAULT_CMP0091=NEW -DCMAKE_MSVC_RUNTIME_LIBRARY=${CMAKE_MSVC_RUNTIME_LIBRARY})

	# A generator based on make. This project configures itself again in the directory it is building in. Ninja
	# keeps its log there open, which that second configure replaces, and Windows refuses to replace an open file.
	if(CMAKE_HOST_WIN32)
		if(MSVC OR CMAKE_CXX_SIMULATE_ID STREQUAL "MSVC")
			# GNU make, which starts the build of PX4, hands its options to every child in MAKEFLAGS. nmake
			# reads that variable too, and stops at the first dash.
			set(build ${CMAKE_COMMAND} -E env --unset=MAKEFLAGS ${CMAKE_COMMAND} --build .)
			list(APPEND args CMAKE_GENERATOR "NMake Makefiles" BUILD_COMMAND ${build} INSTALL_COMMAND ${build} --target install)
		else()
			find_program(PX4_MINGW_MAKE NAMES mingw32-make make REQUIRED)
			list(APPEND args -DCMAKE_MAKE_PROGRAM=${PX4_MINGW_MAKE} CMAKE_GENERATOR "MinGW Makefiles")
		endif()
	endif()

	set(${out_var} ${args} PARENT_SCOPE)

endfunction()

#=============================================================================
#
#	px4_windows_link_directory
#
#	Create a junction: a link to a directory that needs no privilege, which
#	symbolic links do.
#
#	Usage:
#		px4_windows_link_directory(<directory> <link>)
#
function(px4_windows_link_directory directory link)

	if(NOT EXISTS ${link})
		file(TO_NATIVE_PATH ${directory} directory)
		file(TO_NATIVE_PATH ${link} native_link)
		execute_process(COMMAND cmd /c mklink /J ${native_link} ${directory} OUTPUT_QUIET RESULT_VARIABLE result)

		if(NOT result EQUAL 0)
			message(FATAL_ERROR "Could not link ${link} to ${directory}")
		endif()
	endif()

endfunction()
