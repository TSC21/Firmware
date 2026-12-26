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
 * @file host_session.h
 *
 * PX4's half of sitl_link.h: topics and parameters for the program that PX4 is
 * simulated by. It does not know how the bytes travel, and no module knows it.
 */

#pragma once

#include <uORB/Subscription.hpp>
#include <uORB/uORB.h>

#include <stdint.h>

#include <atomic>
#include <map>
#include <memory>
#include <string>
#include <vector>

#include <sitl_link.h>

class HostSession
{
public:
	/**
	 * Take a request apart. Answers what needs no time, and keeps the messages of the
	 * program until publish()
	 * @return false if it is not understood
	 */
	bool begin(const uint8_t *request, size_t size);

	bool is_step() const { return _header.is_step != 0; }
	uint64_t time_us() const { return _header.time_us; }

	/** MAVLink messages of the simulator interface in this request */
	const std::vector<uint8_t> &simulator_messages() const { return _simulator_messages; }

	/** The clock has moved: publish what the program has for this step */
	void publish();

	/** The step is complete: add the topics that have changed. @return the whole reply */
	const std::vector<uint8_t> &end();

private:
	struct Subscribed {
		uint16_t id;
		uORB::Subscription topic;
	};

	struct Advertised {
		uint16_t id;
		orb_id_t topic;
		orb_advert_t handle;
	};

	/** A line for the shell, which runs on a thread of its own as it does for the clients of px4_daemon::Server */
	struct Command {
		uint16_t id;
		std::string line;
		std::string output{};
		int32_t result{0};
		std::atomic<bool> has_ended{false};
	};

	static void *run_command(void *argument);

	void start_command(sitl_link::Reader &message);
	void open_topic(sitl_link::Reader &message);
	void answer_parameter(sitl_link::Reader &message);
	void add_fields(orb_id_size_t orb_id);
	void read_fields();
	void add_updates(Subscribed &subscribed);

	struct Fields {
		std::string text;
		std::vector<orb_id_size_t> nested;
	};

	std::map<orb_id_size_t, Fields> _fields{}; ///< of all topics, when the first one is needed: PX4 has them in one compressed block

	sitl_link::Header _header{};
	std::vector<uint8_t> _reply{};
	std::vector<uint8_t> _simulator_messages{};
	std::vector<uint8_t> _publications{}; ///< Data messages that wait for publish()
	std::vector<Subscribed> _subscribed{};
	std::vector<Advertised> _advertised{};
	std::vector<std::shared_ptr<Command>> _commands{}; ///< that have not been answered
};
