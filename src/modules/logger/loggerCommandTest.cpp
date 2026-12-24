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
 * 'logger start' returns before the logger task has created its instance. The tests stand in for that
 * task: Logger::desc says that it runs, and the instance comes late or not at all.
 */

#include <gtest/gtest.h>

#include <thread>

#include "logger.h"

using namespace px4::logger;

static int logger_on()
{
	char command[] = "on";
	char *argv[] = {command, nullptr};
	return Logger::custom_command(1, argv);
}

TEST(LoggerCommandTest, WaitsForInstance)
{
	// GIVEN: a started logger whose instance is not there yet
	Logger::desc.task_id = 1;
	std::thread task([] {
		px4_usleep(20'000);
		Logger::desc.object.store(new Logger(LogWriter::BackendFile, 1024, 1000, nullptr, Logger::LogMode::while_armed, false, 1.f));
	});

	// WHEN: logging is switched on
	const int ret = logger_on();

	// THEN: the command reaches the instance
	EXPECT_EQ(ret, 0);
	EXPECT_NE(Logger::desc.object.load(), nullptr);

	task.join();
	ModuleBase::exit_and_cleanup(Logger::desc);
}

TEST(LoggerCommandTest, FailsWithoutInstance)
{
	// GIVEN: a started logger that fails to create its instance
	Logger::desc.task_id = 1;

	// WHEN: logging is switched on
	const int ret = logger_on();

	// THEN: the command gives up with an error
	EXPECT_NE(ret, 0);

	ModuleBase::exit_and_cleanup(Logger::desc);
}
