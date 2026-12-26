# The client library, the programs and the tests of px4/sitl.h (study)
#
#     python3 px_generate_uorb_topic_files.py ... has filled include/px4/topics
#     cmake -S . -B out -DPX4_BUILD_DIR=<build folder of px4_sitl_embed> && cmake --build out

cmake_minimum_required(VERSION 3.16)
project(px4_sitl CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${PX4_BUILD_DIR}/bin)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${PX4_BUILD_DIR}/bin)
get_filename_component(PX4_SOURCE_DIR ${PX4_BUILD_DIR}/../.. ABSOLUTE)
find_package(Threads REQUIRED)

add_library(px4_sitl SHARED src/instance.cpp src/log_file.cpp src/message_layout.cpp src/requests.cpp
	src/sensor_messages.cpp src/sitl.cpp src/socket_link.cpp src/topics.cpp)

if(WIN32)
	target_sources(px4_sitl PRIVATE src/os_windows.cpp)
	target_compile_definitions(px4_sitl PRIVATE _WIN32_WINNT=0x0A00 NOMINMAX WIN32_LEAN_AND_MEAN)
	target_link_libraries(px4_sitl PRIVATE ws2_32)
else()
	target_sources(px4_sitl PRIVATE src/os_posix.cpp src/library_link.cpp)
	target_link_libraries(px4_sitl PRIVATE ${CMAKE_DL_LIBS})
endif()

target_compile_definitions(px4_sitl PRIVATE PX4_SITL_BUILD)
target_include_directories(px4_sitl PUBLIC include PRIVATE src ${PX4_SOURCE_DIR}/platforms/posix/include ${PX4_SOURCE_DIR}/platforms/posix/embed)
target_include_directories(px4_sitl SYSTEM PRIVATE ${PX4_BUILD_DIR}/mavlink ${PX4_BUILD_DIR}/mavlink/common)
target_link_libraries(px4_sitl PRIVATE Threads::Threads)
set_target_properties(px4_sitl PROPERTIES CXX_VISIBILITY_PRESET hidden)

if(MSVC)
	add_compile_options(/W4 /permissive- /EHsc)
else()
	add_compile_options(-Wall -Wextra)
endif()

foreach(program physics_loop game_engine batch)
	add_executable(${program} programs/${program}.cpp)
	target_link_libraries(${program} PRIVATE px4_sitl Threads::Threads)
endforeach()

foreach(test interface_test measure)
	add_executable(${test} test/${test}.cpp)
	target_link_libraries(${test} PRIVATE px4_sitl Threads::Threads)
endforeach()

add_executable(layout_test test/layout_test.cpp src/message_layout.cpp)
target_include_directories(layout_test PRIVATE include)
