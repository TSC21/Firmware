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
 * @file lockstep_host.h
 *
 * The program that PX4 runs in, seen from the simulator modules
 * (platforms/posix/embed). It takes the place of the wall clock and of the
 * connection to the simulator.
 */

#pragma once

#include <stddef.h>
#include <stdint.h>

class LockstepHost
{
public:
	/**
	 * A simulator calls this when a step is complete. Blocks until the host wants the next one.
	 * @return false if the simulator has to end
	 */
	virtual bool next_step() = 0;

	/** The same for the MAVLink simulator, which gets the messages of the host */
	virtual bool next_step(const uint8_t *&input, size_t &input_size) = 0;

	/** A simulator calls this when it has moved the clock for a step, before it publishes its sensors */
	virtual void time_moved() {}

	/** A MAVLink message for the host, part of the current step */
	virtual void send(const uint8_t *message, size_t size) = 0;

	static LockstepHost *instance; ///< null in the px4 executable

protected:
	~LockstepHost() = default;
};
