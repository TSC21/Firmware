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

# PX4 as a library inside another program: same modules as the px4 executable,
# host.cpp and vehicle.cpp in place of main.cpp.

# What the startup script needs to find the commands. The library carries the text and writes it into the vehicle's folder.
px4_posix_generate_alias(
	OUT ${CMAKE_CURRENT_BINARY_DIR}/px4-alias.sh
	MODULE_LIST ${module_libraries}
	PREFIX ${PX4_SHELL_COMMAND_PREFIX}
	)
file(READ ${CMAKE_CURRENT_BINARY_DIR}/px4-alias.sh alias_script)
file(CONFIGURE OUTPUT alias_script.h CONTENT "static const char alias_script[] = R\"sh(@alias_script@)sh\";\n" @ONLY)

# for the simulator modules, also in the px4 executable of this build
target_sources(px4_layer PRIVATE
	${CMAKE_CURRENT_SOURCE_DIR}/host_session.cpp
	${CMAKE_CURRENT_SOURCE_DIR}/lockstep_host.cpp
	${CMAKE_CURRENT_SOURCE_DIR}/socket_host.cpp
	)

if(WIN32)
	add_library(px4_embed_memory OBJECT memory_windows.cpp)
	set_target_properties(px4_embed_memory PROPERTIES COMPILE_OPTIONS "" INCLUDE_DIRECTORIES "")
	set(border border_windows.cpp log.cpp $<TARGET_OBJECTS:px4_embed_memory>)
else()
	set(border border.cpp log.cpp)
endif()

add_library(px4_embed SHARED
	${border}
	host.cpp
	vehicle.cpp
	../apps.cpp
	)

target_compile_definitions(px4_embed PRIVATE PX4_EMBED_BUILD MODULE_NAME="px4")
target_include_directories(px4_embed
	PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}
	PRIVATE ${CMAKE_CURRENT_BINARY_DIR}
	${CMAKE_BINARY_DIR}/mavlink
	${CMAKE_BINARY_DIR}/mavlink/${CONFIG_MAVLINK_DIALECT}
	)
target_compile_options(px4_embed PRIVATE
	-Wno-address-of-packed-member -Wno-cast-align -Wno-double-promotion -Wno-shadow # MAVLink
	)
# It defines functions of the C library. A compiler that knows them as built-in functions makes them visible outside.
set_source_files_properties(border.cpp PROPERTIES COMPILE_OPTIONS "-fno-builtin;-U_FORTIFY_SOURCE")
target_link_libraries(px4_embed PRIVATE ${module_libraries} m parameters px4_shell uORB ${CMAKE_DL_LIBS})
set_target_properties(px4_embed PROPERTIES
	ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin # the import library of Windows
	LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
	)

if(APPLE)
	target_link_options(px4_embed PRIVATE LINKER:-exported_symbol,_px4_embed_*)

elseif(WIN32)
	set_target_properties(px4_embed PROPERTIES PREFIX "") # px4_embed.dll with every compiler

	if(MSVC)
		target_link_options(px4_embed PRIVATE LINKER:/Brepro LINKER:/INCREMENTAL:NO LINKER:/OPT:REF LINKER:/OPT:ICF) # as px4.exe
	else()
		# Visual C++ makes its import library from this: lib /def:px4_embed.def /machine:x64
		target_link_options(px4_embed PRIVATE LINKER:--output-def,${CMAKE_BINARY_DIR}/bin/px4_embed.def)

		# ld reads every static library once, and those of PX4 need each other
		string(REPLACE "<LINK_LIBRARIES>" "-Wl,--start-group <LINK_LIBRARIES> -Wl,--end-group"
			CMAKE_CXX_CREATE_SHARED_LIBRARY "${CMAKE_CXX_CREATE_SHARED_LIBRARY}")
	endif()

else()
	target_link_options(px4_embed PRIVATE
		-static-libstdc++ # the program may bring its own
		LINKER:-Bsymbolic
		LINKER:-z,defs
		LINKER:--version-script=${CMAKE_CURRENT_SOURCE_DIR}/exports.map
		)
	set_target_properties(px4_embed PROPERTIES LINK_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/exports.map)
endif()
add_dependencies(px4_embed mavlink_c_generate)

if(config_romfs_root)
	add_dependencies(px4_embed romfs_gen_files_target) # the etc folder
endif()

if(NOT WIN32)
	# The px4 program as a function: px4_main(argc, argv). One for each process (study)
	add_library(px4_main SHARED ../src/px4/common/main.cpp ../apps.cpp)
	target_compile_definitions(px4_main PRIVATE __PX4_SITL_MAIN_OVERRIDE SITL_MAIN=px4_main MODULE_NAME="px4")
	target_link_libraries(px4_main PRIVATE ${module_libraries} m parameters uORB ${CMAKE_DL_LIBS})
	set_target_properties(px4_main PROPERTIES LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

	if(NOT APPLE)
		target_link_options(px4_main PRIVATE LINKER:-Bsymbolic LINKER:--version-script=${CMAKE_CURRENT_SOURCE_DIR}/main_exports.map)
	endif()
endif()

# Tests: ctest --test-dir build/px4_sitl_embed/platforms/posix/embed
enable_testing()

add_subdirectory(example)

add_executable(px4_embed_test test/embed_test.cpp)
target_include_directories(px4_embed_test PRIVATE ${CMAKE_BINARY_DIR}/mavlink/${CONFIG_MAVLINK_DIALECT})
target_compile_options(px4_embed_test PRIVATE -Wno-address-of-packed-member -Wno-cast-align -Wno-double-promotion)
target_link_libraries(px4_embed_test PRIVATE px4_embed)
add_dependencies(px4_embed_test mavlink_c_generate)

add_executable(px4_embed_border_test test/border_test.cpp)
target_link_libraries(px4_embed_border_test PRIVATE ${CMAKE_DL_LIBS})

if(WIN32)
	target_link_libraries(px4_embed_test PRIVATE pthread) # the POSIX layer
	target_link_libraries(px4_embed_border_test PRIVATE pthread)
endif()

add_library(px4_embed_border_guest MODULE ${border} test/border_guest.cpp)

if(WIN32)
	target_link_libraries(px4_embed_border_guest PRIVATE pthread)
elseif(NOT APPLE)
	target_link_options(px4_embed_border_guest PRIVATE -static-libstdc++ LINKER:-Bsymbolic)
endif()

set(work_dir ${CMAKE_CURRENT_BINARY_DIR}/Testing)
add_test(NAME embed_border COMMAND px4_embed_border_test $<TARGET_FILE:px4_embed_border_guest> ${CMAKE_CURRENT_BINARY_DIR})
add_test(NAME embed_interface COMMAND px4_embed_test ${PX4_BINARY_DIR}/etc ${work_dir}/interface)
add_test(NAME embed_flights COMMAND px4_embed_host ${PX4_BINARY_DIR}/etc ${work_dir}/flights 10)
set_tests_properties(embed_border embed_interface embed_flights PROPERTIES TIMEOUT 180)
