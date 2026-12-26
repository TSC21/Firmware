/****************************************************************************
 *
 *   Copyright (c) 2015 Mark Charlebois. All rights reserved.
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
 * @file TopicLink.hpp
 *
 * uORB topics for the program that has started px4, on the connection of the simulator. The program names the topics that
 * it wants to have or to publish. What has changed at the end of a step goes out before the step's answer.
 *
 * A frame is a TopicHeader and `size` bytes. It stands between MAVLink messages, whose first byte is another one.
 */

#pragma once

#include <uORB/Subscription.hpp>
#include <uORB/uORB.h>

#include <map>
#include <stdint.h>
#include <string>
#include <vector>

struct TopicHeader {
	enum Kind : uint8_t {
		Subscribe = 'S', ///< to px4: the name of a topic, which has `number` from now on
		Advertise = 'A', ///< to px4: the same for a topic that the program publishes
		Data = 'D',      ///< both ways: the struct of the topic
		Unknown = 'U'    ///< to the program: this px4 has no such topic, or its struct has another size
	};

	static constexpr uint8_t MAGIC = 0xB0; // neither MAVLink 1 (0xFE) nor 2 (0xFD)

	uint8_t magic{MAGIC};
	uint8_t kind{0};
	uint8_t number{0};   ///< chosen by the program
	uint8_t instance{0}; ///< of a topic with several, such as the IMUs
	uint32_t size{0};    ///< of the data that follow. Subscribe and Advertise: of the struct, a name of up to 64 bytes follows
};

class TopicLink
{
public:
	~TopicLink();

	/** Takes a byte that is not part of a MAVLink message. @return false if it does not belong to a frame either */
	bool parse(uint8_t byte);

	/** Appends all topics that have changed */
	void take_updates(std::vector<uint8_t> &output);

private:
	static constexpr size_t NAME_SIZE = 64;

	void handle_frame(const TopicHeader &header, const uint8_t *data);

	struct Published {
		orb_id_t topic;
		orb_advert_t handle;
	};

	std::vector<uint8_t> _frame{};
	std::map<uint8_t, uORB::Subscription> _subscriptions{};
	std::map<uint8_t, Published> _published{};
	std::vector<uint8_t> _unknown{};
};
