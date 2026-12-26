/**
 * @file instance.hpp
 *
 * One PX4 as the program sees it, wherever it runs: puts requests together from what the
 * program does between two steps, and hands out what the replies bring.
 */

#pragma once

#include "failure.hpp"
#include "link.hpp"
#include "log_file.hpp"
#include "requests.hpp"
#include "topics.hpp"

#include <atomic>
#include <map>

#include <sitl_link.h>

struct px4_sitl {
public:
	void start(const px4_sitl_options_t &options);
	void stop();

	/** PX4 is gone, whoever ended it. From here on every function fails with this reason */
	void set_ended(const std::string &reason);

	/** @param sensors empty for a model that PX4's own simulator flies */
	void begin_step(const std::vector<px4_sitl_sensors_t> &sensors);
	px4_sitl_outputs_t end_step();

	uint32_t open_topic(const px4_topic_t &topic, Topics::Direction direction, uint32_t instance);
	bool read(uint32_t id, void *message, size_t size) { return _topics.read(id, message, size); }
	void publish(uint32_t id, const void *message, size_t size);
	const char *topic_fields(const std::string &name);

	px4_sitl_value_t parameter(const std::string &name, const px4_sitl_value_t *new_value);

	uint32_t command(uint32_t command, const double (&parameters)[7]);
	uint32_t takeoff();
	uint32_t shell(const std::string &line);
	const Requests::Request &request(uint32_t id);

	const char *log() { return _log.read(); }

	std::string error{}; ///< why the last function failed
	std::atomic_flag is_in_use = ATOMIC_FLAG_INIT;

private:
	void check_running() const;
	void check_no_step() const;

	/** One exchange without a step */
	void ask();
	void send(bool is_step, uint64_t time_us);
	void receive();
	void handle(sitl_link::Reader &message);
	void send_command(const px4::vehicle_command_s &command);

	std::unique_ptr<Link> _link{}; ///< null when PX4 is gone
	std::string _end_reason{};
	std::vector<uint8_t> _request{}; ///< messages for the next exchange
	bool _is_in_step{false};
	bool _has_own_physics{false};
	uint64_t _time_us{0};

	Topics _topics{};
	Requests _requests{};
	LogFile _log{};

	/** What the last exchange has brought besides messages of topics */
	struct Answer {
		bool is_unknown_topic{false};
		std::string fields{};
		std::map<std::string, px4_sitl_value_t> parameters{};
	};

	Answer _answer{};

	/** Our own topics and what they said last */
	uint32_t _outputs_id{0};
	uint32_t _armed_id{0};
	uint32_t _answers_id{0};
	uint32_t _commands_id{0};
	float _outputs[16] {};
	bool _is_armed{false};
	uint32_t _system_id{0};
};
