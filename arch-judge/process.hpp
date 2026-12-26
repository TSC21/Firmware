/**
 * @file process.hpp
 *
 * What the library needs from the operating system. process_posix.cpp is for Linux, macOS and Android,
 * process_windows.cpp for Windows.
 */
#pragma once

#include "px4_sitl.hpp"

#include <cstddef>
#include <utility>

namespace px4_sitl
{

/** Bytes in both directions, to a program on this computer. The end of one side, even by a crash, is seen by the other. */
class Stream
{
public:
	Stream() = default;
	explicit Stream(intptr_t handle, intptr_t output = NONE) : _handle(handle), _output(output) {}
	~Stream() { close(); }
	Stream(Stream &&other) noexcept { *this = std::move(other); }
	Stream &operator=(Stream &&other) noexcept { std::swap(_handle, other._handle); std::swap(_output, other._output); return *this; }

	/** Two ends of a new stream. No name, no port: nobody else can connect to it. */
	static bool create_pair(Stream &ours, Stream &for_child);

	/** The command server of a px4 */
	static Stream connect_to_commands(const std::string &folder, int instance);

	bool is_open() const { return _handle != NONE; }
	intptr_t release() { return std::exchange(_handle, NONE); }
	bool send(const void *data, size_t size);
	/** @return bytes, 0 if there are none after timeout_ms (-1: for ever), -1 at the end of the stream */
	int receive(void *data, size_t size, int timeout_ms);
	void close();
	/** Tell the other side that this is the end, even if another process has a copy of the handle */
	void end();

	static constexpr intptr_t NONE = -1;
	intptr_t handle() const { return _handle; }

private:
	intptr_t _handle{NONE}; ///< a descriptor, or a HANDLE of Windows
	intptr_t _output{NONE}; ///< only if the other direction has one of its own, as at px4.exe's command server
};

/** A program that this one has started. It gets a stream as its standard input, and writes its output into a file. */
class Process
{
public:
	~Process() { end(0); }

	Result start(const std::string &program, const std::vector<std::string> &arguments, const std::vector<std::string> &environment,
		     const Stream &input, const std::string &output_file);
	/** Runs the library px4_main in this process. It gets the stream for good. */
	static Result run_here(const std::string &library, const std::vector<std::string> &arguments, std::vector<std::string> environment, Stream input);

	ExitStatus status();
	int id() const { return _id; }
	bool is_ours() const; ///< false in a child after fork()

	/** Wait until it has ended. After timeout_ms it is made to. */
	void end(int timeout_ms);

private:
	intptr_t _process{0}; ///< a HANDLE of Windows
	int _id{0};
	int _owner{0};        ///< after a fork(), the child has a copy of this object, but not of the program
	bool _running{false};
	ExitStatus _status{};
};

/** Creates a folder and those above it. @return its absolute path, empty if that fails */
std::string make_folder(const std::string &path);

/** px4 has another working folder than this program. @return empty if there is nothing with this path */
std::string absolute_path(const std::string &path);

} // namespace px4_sitl
