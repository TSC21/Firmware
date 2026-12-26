/**
 * @file step_link.cpp
 * PROTOTYPE of the architecture study, not product code.
 */

#include "step_link.h"

#include <errno.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <netinet/tcp.h>
#include <sys/socket.h>

#include <drivers/drv_hrt.h>
#include <px4_platform_common/log.h>
#include <px4_platform_common/posix.h>
#include <turns.h>
#include "px4_daemon/pxh.h"
#include "px4_daemon/server.h"
#include <uORB/topics/uORBTopics.hpp>

using namespace step_protocol;

#if !defined(MSG_NOSIGNAL)
#define MSG_NOSIGNAL 0 // px4 ignores SIGPIPE
#endif

LockstepHost *LockstepHost::instance{nullptr};
static StepLink *link_instance{nullptr};
void (*StepLink::ended)() {nullptr};

bool StepLink::open_from_environment()
{
	const char *descriptor = getenv("PX4_SIM_STEP_FD");

	if (descriptor != nullptr) {
		instance = link_instance = new StepLink(atoi(descriptor));
		return true;
	}

	const char *port = getenv("PX4_SIM_STEP_PORT");

	if (port == nullptr) {
		return true;
	}

	const int fd = socket(AF_INET, SOCK_STREAM, 0);
	sockaddr_in address{};
	address.sin_family = AF_INET;
	address.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
	address.sin_port = htons(static_cast<uint16_t>(atoi(port)));
	const int yes = 1;

	if (fd < 0 || connect(fd, reinterpret_cast<sockaddr *>(&address), sizeof(address)) != 0
	    || setsockopt(fd, IPPROTO_TCP, TCP_NODELAY, &yes, sizeof(yes)) != 0) {
		PX4_ERR("no connection to the simulation program on port %s: %s", port, strerror(errno));
		return false;
	}

	instance = link_instance = new StepLink(fd);
	return true;
}

void StepLink::boot_complete(bool success)
{
	if (link_instance) {
		turns::enter();
		px4_lockstep_wait_for_components();
		turns::leave();
		turns::boot_is_over();
		link_instance->send_frame(success ? READY : FAILED, 0);
	}
}

bool StepLink::receive(void *data, size_t size)
{
	uint8_t *position = static_cast<uint8_t *>(data);

	while (size > 0) {
		const ssize_t received = ::recv(_fd, position, size, 0);

		if (received < 0 && errno == EINTR) {
			continue;
		}

		if (received <= 0) {
			return false; // the program has closed the connection, or does not exist any more
		}

		position += received;
		size -= static_cast<size_t>(received);
	}

	return true;
}

bool StepLink::send_frame(Kind kind, uint64_t time, const std::vector<uint8_t> &topics, const std::vector<uint8_t> &messages)
{
	const Frame frame{MAGIC, kind, time, static_cast<uint32_t>(topics.size()), static_cast<uint32_t>(messages.size())};
	const uint8_t *header = reinterpret_cast<const uint8_t *>(&frame);
	std::vector<uint8_t> bytes(header, header + sizeof(frame));
	bytes.insert(bytes.end(), topics.begin(), topics.end());
	bytes.insert(bytes.end(), messages.begin(), messages.end());

	static pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER; // the output of a shell line comes from another thread
	pthread_mutex_lock(&mutex);
	const bool sent = ::send(_fd, bytes.data(), bytes.size(), MSG_NOSIGNAL) == static_cast<ssize_t>(bytes.size());
	pthread_mutex_unlock(&mutex);
	return sent;
}

/** In the way in which the command server does it for px4-commander and the others */
void StepLink::run_shell_line(const std::string &text_, bool answer)
{
	struct Line { StepLink *link; std::string text; bool answer; };
	auto *line = new Line{this, text_, answer};
	_lines_running++;
	pthread_t thread;
	const int ret = pthread_create(&thread, nullptr, [](void *argument) -> void * {
		const std::unique_ptr<Line> own{static_cast<Line *>(argument)};
		char *text = nullptr;
		size_t size = 0;
		FILE *output = open_memstream(&text, &size);
		px4_daemon::Server::CmdThreadSpecificData data{output, false};
		pthread_setspecific(px4_daemon::Server::get_pthread_key(), &data);
		turns::enter();
		const int code = px4_daemon::Pxh::process_line(own->text, true);
		turns::leave();
		pthread_setspecific(px4_daemon::Server::get_pthread_key(), nullptr);

		fclose(output);

		if (own->answer) {
			own->link->send_frame(SHELL, static_cast<uint8_t>(code), {}, {text, text + size});
		}

		free(text);
		own->link->_lines_running--;
		return nullptr;
	}, line);

	if (ret == 0) {
		pthread_detach(thread);
	}
}

/** Threads need simulated time to end, and the program does not move it any more */
void StepLink::shut_down()
{
	run_shell_line("logger stop", false);
	uint64_t time = hrt_absolute_time();

	for (int steps = 0; _lines_running > 0 && steps < 5000; steps++) {
		struct timespec ts;
		abstime_to_ts(&ts, time += 4000);
		px4_clock_settime(CLOCK_MONOTONIC, &ts);
		px4_lockstep_wait_for_components();
		turns::wall_sleep(100);
	}
}

bool StepLink::next_step()
{
	const uint8_t *messages;
	size_t messages_size;
	return next_step(messages, messages_size);
}

bool StepLink::next_step(const uint8_t *&messages, size_t &messages_size)
{
	if (_in_step) {
		collect_topics();
		send_frame(STEP, _step.time, _output_topics, _output_messages);
		_output_topics.clear();
		_output_messages.clear();
	}

	turns::leave(); // while this thread waits for the program

	do {
		_in_step = receive(&_step, sizeof(_step)) && _step.magic == MAGIC;

		if (_in_step) {
			_input.resize(_step.topics_size + _step.messages_size);
			_in_step = receive(_input.data(), _input.size());
		}

		if (_in_step && _step.kind == SHELL) {
			run_shell_line(std::string(_input.begin(), _input.end()), true);
		}
	} while (_in_step && _step.kind == SHELL);

	turns::enter();

	if (_in_step && _step.kind != STEP) {
		shut_down();
		_in_step = false;
	}

	_in_step = _in_step && read_topics();

	if (!_in_step) {
		ended();
		return false;
	}

	messages = _input.data() + _step.topics_size;
	messages_size = _step.messages_size;
	return true;
}

void StepLink::send(const uint8_t *message, size_t size)
{
	_output_messages.insert(_output_messages.end(), message, message + size);
}

/** Commands and other topics of the program. They arrive before time moves on. */
bool StepLink::read_topics()
{
	bool published = false;

	for (size_t position = 0; position < _step.topics_size;) {
		Topic topic;
		memcpy(&topic, &_input[position], sizeof(topic));
		position += sizeof(topic);

		const orb_metadata *meta = topic.id < ORB_TOPICS_COUNT ? orb_get_topics()[topic.id] : nullptr;

		if (meta == nullptr || meta->message_hash != topic.hash || (topic.size != 0 && topic.size != meta->o_size)) {
			PX4_ERR("topic %u of the simulation program is not the one of this px4: build both from the same PX4", topic.id);
			return false;
		}

		if (topic.size == 0) {
			_subscriptions.emplace_back(new uORB::Subscription(meta, topic.instance));

		} else {
			publish(meta, topic.instance, &_input[position]);
			position += topic.size;
			published = true;
		}
	}

	if (published) {
		px4_lockstep_wait_for_components();
	}

	return true;
}

void StepLink::publish(const orb_metadata *topic, uint8_t topic_instance, const uint8_t *data)
{
	std::vector<uint8_t> message(data, data + topic->o_size);
	const uint64_t now = hrt_absolute_time();
	memcpy(message.data(), &now, sizeof(now)); // every topic starts with its timestamp

	for (const Publication &publication : _publications) {
		if (publication.topic == topic && publication.instance == topic_instance) {
			orb_publish(topic, publication.handle, message.data());
			return;
		}
	}

	_publications.push_back({topic, topic_instance, orb_advertise(topic, message.data())});
}

void StepLink::collect_topics()
{
	for (const std::unique_ptr<uORB::Subscription> &subscription : _subscriptions) {
		const orb_metadata *meta = subscription->get_topic();
		uint8_t data[4096];

		if (meta->o_size <= sizeof(data) && subscription->update(data)) {
			const Topic topic{meta->message_hash, meta->o_id, meta->o_size, subscription->get_instance(), {}};
			const uint8_t *header = reinterpret_cast<const uint8_t *>(&topic);
			_output_topics.insert(_output_topics.end(), header, header + sizeof(topic));
			_output_topics.insert(_output_topics.end(), data, data + meta->o_size);
		}
	}
}
