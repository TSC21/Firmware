/**
 * @file step_link.h
 *
 * The connection to the program that owns the simulation. It is the clock of
 * PX4: a simulator module asks it for the next step.
 * PROTOTYPE of the architecture study, not product code.
 */

#pragma once

#include <lockstep_host.h>
#include <step_protocol.h>

#include <atomic>
#include <memory>
#include <string>
#include <vector>

#include <uORB/Subscription.hpp>
#include <uORB/uORB.h>

class StepLink final : public LockstepHost
{
public:
	/** Connect to the program that has started px4, if there is one: it has set
	 *  PX4_SIM_STEP_FD, an open stream socket, or PX4_SIM_STEP_PORT, a TCP port of this computer */
	static bool open_from_environment();

	/** Called when the program has ended the connection, or does not exist any more */
	static void (*ended)();

	/** The startup script has ended. Until now simulated time has been 0. */
	static void boot_complete(bool success);

	bool next_step() override;
	bool next_step(const uint8_t *&messages, size_t &messages_size) override;
	void send(const uint8_t *message, size_t size) override;
	uint64_t time() const override { return _step.time; }

private:
	struct Publication {
		const orb_metadata *topic;
		uint8_t instance;
		orb_advert_t handle;
	};

	explicit StepLink(int fd) : _fd(fd) {}

	bool receive(void *data, size_t size);
	bool send_frame(step_protocol::Kind kind, uint64_t time, const std::vector<uint8_t> &topics = {}, const std::vector<uint8_t> &messages = {});
	void run_shell_line(const std::string &line, bool answer);
	void shut_down();
	bool read_topics();
	void collect_topics();
	void publish(const orb_metadata *topic, uint8_t topic_instance, const uint8_t *data);

	int _fd;
	std::atomic<int> _lines_running{0};
	step_protocol::Frame _step{};
	bool _in_step{false};
	std::vector<uint8_t> _input{};
	std::vector<uint8_t> _output_topics{};
	std::vector<uint8_t> _output_messages{};
	std::vector<std::unique_ptr<uORB::Subscription>> _subscriptions{};
	std::vector<Publication> _publications{};
};
