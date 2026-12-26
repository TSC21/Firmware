/**
 * @file os.hpp
 *
 * All that the library needs from an operating system: a child process and a stream to it.
 * os_posix.cpp is for Linux, macOS and Android, os_windows.cpp for Windows.
 */

#pragma once

#include <chrono>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

/** Whatever PX4 runs in */
class Runner
{
public:
	virtual ~Runner() = default;
	virtual bool is_running() = 0;
	virtual std::string how_it_ended() const = 0;
};

/** A program that this object starts and ends */
class ChildProcess final : public Runner
{
public:
	/** @param variables NAME=value, on top of the environment of this process */
	ChildProcess(const std::string &program, const std::vector<std::string> &arguments, const std::vector<std::string> &variables,
		     const std::string &output_file);
	~ChildProcess() override; ///< gives it 3 s to end by itself

	bool is_running() override;
	std::string how_it_ended() const override;

private:
	struct Handle;
	std::unique_ptr<Handle> _handle;
};

/** A stream between two processes */
class Stream
{
public:
	Stream();
	Stream(Stream &&) noexcept;
	Stream &operator=(Stream &&) noexcept;
	~Stream();

	/** @param descriptor of a connection that is open already. Not on Windows */
	Stream(int descriptor, std::chrono::milliseconds timeout);

	/** @return false if the other side has closed it */
	bool send(const uint8_t *data, size_t size);

	enum class Received { Data, NothingInTime, End };
	Received receive(uint8_t *data, size_t size, size_t &received);

private:
	friend class Listener;
	struct Handle;
	std::unique_ptr<Handle> _handle;
};

/** Waits for the other side of a stream */
class Listener
{
public:
	/** @param address "tcp:ADDRESS:PORT" or, not on Windows, "unix:PATH". Empty: a free port, which is filled in */
	explicit Listener(std::string &address);
	~Listener();

	bool wait(std::chrono::milliseconds duration);

	/** @param timeout for each receive() */
	Stream accept(std::chrono::milliseconds timeout);

private:
	Stream _stream;
};

/** The folder of this library */
std::string find_own_folder();

/** @return the function of a shared library, or a Failure */
void *load_function(const std::string &library, const char *name);

void set_variable(const std::string &variable);

/** For the startup script */
std::string prepend_to_path(const std::string &folder);
void write_empty_file(const std::string &folder, const std::string &name);
