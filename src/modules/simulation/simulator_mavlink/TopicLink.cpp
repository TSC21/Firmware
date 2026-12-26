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
 * @file TopicLink.cpp
 */

#include "TopicLink.hpp"

#include <drivers/drv_hrt.h>
#include <uORB/topics/uORBTopics.hpp>

#include <string.h>

namespace
{

orb_id_t find_topic(const char *name)
{
	for (size_t i = 0; i < orb_topics_count(); i++) {
		if (strcmp(orb_get_topics()[i]->o_name, name) == 0) {
			return orb_get_topics()[i];
		}
	}

	return nullptr;
}

} // namespace

TopicLink::~TopicLink()
{
	for (auto &item : _published) {
		orb_unadvertise(item.second.handle);
	}
}

bool TopicLink::parse(uint8_t byte)
{
	if (_frame.empty() && byte != TopicHeader::MAGIC) {
		return false;
	}

	_frame.push_back(byte);

	if (_frame.size() >= sizeof(TopicHeader)) {
		TopicHeader header;
		memcpy(&header, _frame.data(), sizeof(header));
		const size_t size = header.kind == TopicHeader::Data ? header.size : NAME_SIZE;

		if (_frame.size() == sizeof(header) + size) {
			handle_frame(header, _frame.data() + sizeof(header));
			_frame.clear();
		}
	}

	return true;
}

void TopicLink::handle_frame(const TopicHeader &header, const uint8_t *data)
{
	if (header.kind == TopicHeader::Data) {
		const auto published = _published.find(header.number);

		if (published == _published.end() || published->second.topic->o_size != header.size) {
			return;
		}

		// Every topic begins with its time stamp. The program can leave it to px4
		std::vector<uint64_t> message((header.size + sizeof(uint64_t) - 1) / sizeof(uint64_t));
		memcpy(message.data(), data, header.size);
		message[0] = message[0] != 0 ? message[0] : hrt_absolute_time();

		if (published->second.handle == nullptr) {
			published->second.handle = orb_advertise(published->second.topic, message.data());

		} else {
			orb_publish(published->second.topic, published->second.handle, message.data());
		}

		return;
	}

	const std::string name(reinterpret_cast<const char *>(data), strnlen(reinterpret_cast<const char *>(data), NAME_SIZE));
	const orb_id_t topic = find_topic(name.c_str());

	if (topic == nullptr || topic->o_size != header.size) {
		_unknown.push_back(header.number);

	} else if (header.kind == TopicHeader::Subscribe) {
		_subscriptions[header.number] = uORB::Subscription{topic, header.instance};

	} else {
		_published[header.number] = Published{topic, nullptr};
	}
}

void TopicLink::take_updates(std::vector<uint8_t> &output)
{
	const auto append = [&output](const TopicHeader & header) {
		const uint8_t *const bytes = reinterpret_cast<const uint8_t *>(&header);
		output.insert(output.end(), bytes, bytes + sizeof(header));
	};

	for (uint8_t number : _unknown) {
		append({TopicHeader::MAGIC, TopicHeader::Unknown, number, 0, 0});
	}

	_unknown.clear();

	for (auto &item : _subscriptions) {
		uORB::Subscription &subscription = item.second;

		if (subscription.updated()) {
			const uint32_t size = subscription.get_topic()->o_size;
			append({TopicHeader::MAGIC, TopicHeader::Data, item.first, subscription.get_instance(), size});
			output.resize(output.size() + size);
			subscription.copy(&output[output.size() - size]);
		}
	}
}
