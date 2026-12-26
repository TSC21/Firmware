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
 * @file sitl_link.h
 *
 * What PX4 and a simulation program say to each other. Both sides are compiled
 * from this file. How the bytes travel is not its business: through a socket to
 * px4, or as a function call to PX4 in the same process.
 *
 * The program sends a request, PX4 sends a reply. Both have a header and then
 * messages with the same frame as in a ULog file: size, type, content. Where
 * ULog has a message for the purpose, it is the same one.
 */

#pragma once

#include <stdint.h>
#include <string.h>

#include <string>
#include <vector>

namespace sitl_link
{

static constexpr uint32_t VERSION = 1;

struct Header {
	uint32_t size; ///< of the messages that follow, in bytes
	uint16_t version;
	uint16_t is_step; ///< 0: PX4 answers and its time stands still
	uint64_t time_us; ///< request: simulated time after the step, 0 if PX4's own simulator knows it. Reply: simulated time
};

enum class Type : uint8_t {
	Subscribe = 'A', ///< instance, id, hash of the definition, name of a topic. The answer is the current message, Unknown, or Fields if the hash is another one
	Advertise = 'a', ///< the same for a topic that the program publishes
	Unknown = 'R', ///< id: there is no such topic, or the program cannot publish that instance
	Fields = 'F', ///< ULog: "name:type field;...", one for each message type. The first one is that of the topic
	Data = 'D', ///< ULog: id and message
	Parameter = 'P', ///< ULog: length of the key, key "float MC_ROLL_P", value. Without the value it is a question
	Command = 'C', ///< id and a line for the shell. The answer comes with a later reply: id, return value (int32_t), output
	Simulator = 'H', ///< MAVLink messages of the simulator interface: HIL_SENSOR, HIL_GPS and others
};

/** Adds messages to a request or a reply */
class Writer
{
public:
	explicit Writer(std::vector<uint8_t> &buffer) : _buffer(buffer) {}

	void begin(Type type)
	{
		_start = _buffer.size();
		_buffer.insert(_buffer.end(), {0, 0, static_cast<uint8_t>(type)});
	}

	void add(const void *data, size_t size)
	{
		const uint8_t *bytes = static_cast<const uint8_t *>(data);
		_buffer.insert(_buffer.end(), bytes, bytes + size);
	}

	template<typename Number>
	void add(Number number) { add(&number, sizeof(number)); }

	void end()
	{
		const uint16_t size = static_cast<uint16_t>(_buffer.size() - _start - 3);
		memcpy(&_buffer[_start], &size, sizeof(size));
	}

private:
	std::vector<uint8_t> &_buffer;
	size_t _start{0};
};

/** Goes through the messages of a request or a reply */
class Reader
{
public:
	Reader(const uint8_t *data, size_t size) : _next(data), _end(data + size) {}

	/** @return false at the end, or when the rest is not a message */
	bool next()
	{
		if (_end - _next < 3) {
			return false;
		}

		uint16_t size;
		memcpy(&size, _next, sizeof(size));

		if (_end - _next - 3 < size) {
			return false;
		}

		_type = static_cast<Type>(_next[2]);
		_data = _next + 3;
		_size = size;
		_next = _data + size;
		return true;
	}

	bool is_at_end() const { return _next == _end; }

	Type type() const { return _type; }
	const uint8_t *data() const { return _data; }
	size_t size() const { return _size; }

	/** Take a number from the front of the content. 0 if there is not enough */
	template<typename Number>
	Number take()
	{
		Number number{};

		if (_size >= sizeof(number)) {
			memcpy(&number, _data, sizeof(number));
			_data += sizeof(number);
			_size -= sizeof(number);
		}

		return number;
	}

	std::string take_text(size_t size)
	{
		size = size < _size ? size : _size;
		std::string text{reinterpret_cast<const char *>(_data), size};
		_data += size;
		_size -= size;
		return text;
	}

private:
	const uint8_t *_next;
	const uint8_t *_end;
	Type _type{};
	const uint8_t *_data{nullptr};
	size_t _size{0};
};

} // namespace sitl_link
