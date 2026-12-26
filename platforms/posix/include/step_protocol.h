/**
 * @file step_protocol.h
 *
 * What a simulation program (px4_sitl/autopilot.hpp) and px4 send each other.
 * PROTOTYPE of the architecture study, not product code.
 *
 * The program sends one frame for each simulation step and px4 answers with one:
 *
 *     Frame, then the topics (Topic, data)*, then MAVLink messages
 *
 * All numbers are little endian, as on every computer that runs PX4 SITL.
 */

#pragma once

#include <stdint.h>

namespace step_protocol
{

static constexpr uint32_t MAGIC = 0x34585031; // "1PX4": version 1

enum Kind : uint32_t {
	STEP = 0,   ///< program: move time to `time`. px4: done
	READY = 1,  ///< px4: booted, waits for the first step
	FAILED = 2, ///< px4: the startup script has failed
	SHELL = 3,  ///< program: a line for PX4's shell, in place of messages. px4: its output, and `time` is the return value
	END = 4     ///< program: close the log and end. px4: closes the connection
};

struct Frame {
	uint32_t magic;
	uint32_t kind;
	uint64_t time;          ///< [us] simulated time
	uint32_t topics_size;   ///< [B]
	uint32_t messages_size; ///< [B] MAVLink
};

struct Topic {
	uint32_t hash;    ///< orb_metadata::message_hash: both sides have the same message definition
	uint16_t id;      ///< orb_metadata::o_id
	uint16_t size;    ///< [B] of the data that follows. 0: the program wants to have this topic from now on
	uint8_t instance; ///< of a topic that has several
	uint8_t reserved[7];
};

static_assert(sizeof(Frame) == 24 && sizeof(Topic) == 16, "the same on all systems");

} // namespace step_protocol
