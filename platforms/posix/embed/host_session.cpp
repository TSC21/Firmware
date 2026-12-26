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
 * @file host_session.cpp
 */

#include "host_session.h"
#include "../src/px4/common/px4_daemon/server.h"

#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>

#include <drivers/drv_hrt.h>
#include <lib/parameters/param.h>
#include <px4_platform_common/log.h>
#include <uORB/topics/uORBTopics.hpp>
#include <uORB/uORBMessageFields.hpp>

using sitl_link::Reader;
using sitl_link::Type;
using sitl_link::Writer;

namespace
{

orb_id_t find_topic(const std::string &name)
{
	const orb_metadata *const *topics = orb_get_topics();

	for (size_t i = 0; i < orb_topics_count(); i++) {
		if (name == topics[i]->o_name) {
			return topics[i];
		}
	}

	return nullptr;
}

} // namespace

bool HostSession::begin(const uint8_t *request, size_t size)
{
	_reply.assign(sizeof(sitl_link::Header), 0);
	_simulator_messages.clear();
	_publications.clear();

	if (size < sizeof(_header)) {
		return false;
	}

	memcpy(&_header, request, sizeof(_header));

	if (_header.version != sitl_link::VERSION || _header.size != size - sizeof(_header)) {
		return false;
	}

	Reader message{request + sizeof(_header), _header.size};

	while (message.next()) {
		switch (message.type()) {
		case Type::Subscribe:
		case Type::Advertise:
			open_topic(message);
			break;

		case Type::Parameter:
			answer_parameter(message);
			break;

		case Type::Command:
			start_command(message);
			break;

		case Type::Data: {
				Writer writer{_publications};
				writer.begin(Type::Data);
				writer.add(message.data(), message.size());
				writer.end();
			}
			break;

		case Type::Simulator:
			_simulator_messages.insert(_simulator_messages.end(), message.data(), message.data() + message.size());
			break;

		default:
			return false;
		}
	}

	return message.is_at_end();
}

void HostSession::open_topic(Reader &message)
{
	const Type type = message.type();
	const uint8_t instance = message.take<uint8_t>();
	const uint16_t id = message.take<uint16_t>();
	const uint32_t hash = message.take<uint32_t>();
	const orb_id_t topic = find_topic(message.take_text(message.size()));
	orb_advert_t handle = nullptr;
	int given_instance = 0;

	if (type == Type::Advertise && topic != nullptr) {
		handle = (instance > 0) ? orb_advertise_multi(topic, nullptr, &given_instance) : orb_advertise(topic, nullptr);
	}

	if (topic == nullptr || (type == Type::Advertise && given_instance != instance)) { // uORB gives the next free instance and no other
		orb_unadvertise(handle);
		Writer writer{_reply};
		writer.begin(Type::Unknown);
		writer.add(id);
		writer.end();
		return;
	}

	if (hash != topic->message_hash) {
		add_fields(topic->o_id);
	}

	if (type == Type::Advertise) {
		_advertised.push_back({id, topic, handle});

	} else {
		_subscribed.push_back({id, uORB::Subscription{topic, instance}});
		add_updates(_subscribed.back());
	}
}

/** As the logger writes them, and those of nested messages too */
void HostSession::add_fields(orb_id_size_t orb_id)
{
	if (_fields.empty()) {
		read_fields();
	}

	const Fields &fields = _fields[orb_id];
	const char *name = get_orb_meta(static_cast<ORB_ID>(orb_id))->o_name;
	Writer writer{_reply};
	writer.begin(Type::Fields);
	writer.add(name, strlen(name));
	writer.add(':');
	writer.add(fields.text.data(), fields.text.size());
	writer.end();

	for (const orb_id_size_t nested : fields.nested) {
		add_fields(nested);
	}
}

void HostSession::read_fields()
{
	using State = uORB::MessageFormatReader::State;
	char buffer[uORB::orb_untokenized_fields_max_length + 500];
	uORB::MessageFormatReader reader{buffer, sizeof(buffer)};

	for (State state = reader.readMore(); state != State::Complete && state != State::Failure; state = reader.readMore()) {
		if (state == State::FormatComplete) {
			const unsigned length = reader.formatLength();
			const unsigned rest = reader.moveLeftoverToBufferEnd();
			const int expanded_length = uORB::MessageFormatReader::expandMessageFormat(buffer, length, sizeof(buffer) - rest);
			Fields fields{std::string{buffer, static_cast<size_t>(expanded_length)}, {}};

			for (const orb_id_size_t nested : reader.orbIDsDependencies()) {
				fields.nested.push_back(nested);
			}

			for (const orb_id_size_t orb_id : reader.orbIDs()) {
				_fields[orb_id] = fields;
			}

			reader.clearFormatAndRestoreLeftover();
		}
	}
}

void HostSession::answer_parameter(Reader &message)
{
	const std::string key = message.take_text(message.take<uint8_t>());
	const size_t space = key.find(' ');
	const std::string name = (space == std::string::npos) ? key : key.substr(space + 1);
	const param_t param = param_find_no_notification(name.c_str());
	std::string answer{name};
	int32_t value = 0; // or the bits of a float
	const bool is_known = (param != PARAM_INVALID);

	if (is_known) {
		const char *type = (param_type(param) == PARAM_TYPE_FLOAT) ? "float" : "int32_t";
		answer = std::string{type} + ' ' + name;

		if (message.size() == sizeof(value) && key == answer) {
			value = message.take<int32_t>();
			param_set(param, &value);
		}

		param_get(param, &value);
	}

	Writer writer{_reply};
	writer.begin(Type::Parameter);
	writer.add(static_cast<uint8_t>(answer.size()));
	writer.add(answer.data(), answer.size());

	if (is_known) {
		writer.add(value);
	}

	writer.end();
}

void HostSession::start_command(Reader &message)
{
	const std::shared_ptr<Command> command{new Command};
	command->id = message.take<uint16_t>();
	command->line = message.take_text(message.size());
	_commands.push_back(command);
	auto *argument = new std::shared_ptr<Command> {command}; // the command can outlive this object
	pthread_t thread;

	if (pthread_create(&thread, nullptr, run_command, argument) == 0) {
		pthread_detach(thread);

	} else {
		delete argument;
		command->result = -1;
		command->has_ended = true;
	}
}

void *HostSession::run_command(void *argument)
{
	const std::unique_ptr<std::shared_ptr<Command>> owner{static_cast<std::shared_ptr<Command> *>(argument)};
	Command &command = **owner;
	char *text = nullptr;
	size_t size = 0;
	FILE *const output = open_memstream(&text, &size);
	command.result = px4_daemon::Server::run_command(command.line, output, false);
	fclose(output);
	command.output.assign(text, size);
	free(text);
	command.has_ended = true;
	return nullptr;
}

void HostSession::publish()
{
	Reader message{_publications.data(), _publications.size()};
	const hrt_abstime now = hrt_absolute_time();

	while (message.next()) {
		const uint16_t id = message.take<uint16_t>();

		for (const Advertised &advertised : _advertised) {
			if (advertised.id == id && message.size() == advertised.topic->o_size) {
				alignas(8) uint8_t data[1024];
				hrt_abstime timestamp; // the first field of every message
				memcpy(data, message.data(), message.size());
				memcpy(&timestamp, data, sizeof(timestamp));

				if (timestamp == 0 || timestamp > now) {
					memcpy(data, &now, sizeof(now));
				}

				orb_publish(advertised.topic, advertised.handle, data);
			}
		}
	}

	_publications.clear();
}

void HostSession::add_updates(Subscribed &subscribed)
{
	alignas(8) uint8_t data[1024];
	const orb_id_t topic = subscribed.topic.get_topic();

	for (unsigned i = 0; i < topic->o_queue && subscribed.topic.update(data); i++) {
		Writer writer{_reply};
		writer.begin(Type::Data);
		writer.add(subscribed.id);
		writer.add(data, topic->o_size);
		writer.end();
	}
}

const std::vector<uint8_t> &HostSession::end()
{
	if (is_step()) {
		for (Subscribed &subscribed : _subscribed) {
			add_updates(subscribed);
		}
	}

	for (size_t i = 0; i < _commands.size();) {
		if (_commands[i]->has_ended) {
			Writer writer{_reply};
			writer.begin(Type::Command);
			writer.add(_commands[i]->id);
			writer.add(_commands[i]->result);
			writer.add(_commands[i]->output.data(), std::min<size_t>(_commands[i]->output.size(), 60000));
			writer.end();
			_commands.erase(_commands.begin() + i);

		} else {
			i++;
		}
	}

	const sitl_link::Header header{static_cast<uint32_t>(_reply.size() - sizeof(sitl_link::Header)), sitl_link::VERSION, _header.is_step, hrt_absolute_time()};
	memcpy(_reply.data(), &header, sizeof(header));
	return _reply;
}
