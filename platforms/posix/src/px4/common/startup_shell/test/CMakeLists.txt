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

px4_add_unit_gtest(SRC ShellTest.cpp LINKLIBS px4_shell)

# Runs scripts with the shell and with dash, which is /bin/sh of Debian and Ubuntu, and compares what they do
find_program(DASH dash)

if(DASH AND CMAKE_SYSTEM_NAME STREQUAL "Linux")
	add_executable(shell_runner EXCLUDE_FROM_ALL shell_runner.cpp fake_px4.cpp)
	target_link_libraries(shell_runner PRIVATE px4_shell)
	add_filtered_test_dependencies(shell_runner)

	set(COMPARE ${PYTHON_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/compare_with_sh.py --sh ${DASH} $<TARGET_FILE:shell_runner>)
	add_test(NAME shell_runner-constructs COMMAND ${COMPARE} constructs ${CMAKE_CURRENT_SOURCE_DIR}/constructs.txt)
	add_test(NAME shell_runner-startup COMMAND ${COMPARE} startup ${PX4_SOURCE_DIR})
endif()
