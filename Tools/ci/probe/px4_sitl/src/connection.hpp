/**
 * @file connection.hpp
 *
 * A stream of bytes to one PX4 on this computer.
 */

#pragma once

#include <chrono>
#include <cstddef>
#include <cstdint>

namespace px4::sitl
{

/** An open socket, closed at the end */
class Socket
{
public:
#if defined(_WIN32)
	using Handle = std::uintptr_t;
#else
	using Handle = int;
#endif
	static constexpr Handle NONE = static_cast<Handle>(-1);

	Socket() = default;
	explicit Socket(Handle handle) : _handle(handle) {}
	~Socket() { close(); }
	Socket(Socket &&other) noexcept : _handle(other.release()) {}
	Socket &operator=(Socket &&other) noexcept;

	bool is_open() const { return _handle != NONE; }
	Handle handle() const { return _handle; }
	Handle release();
	void close();

private:
	Handle _handle{NONE};
};

#if !defined(_WIN32)
/** Two ends of a connection inside of this computer, without a port or a name */
bool make_pair(Socket &ours, Socket &theirs);
#endif

/** Waits for PX4 to connect */
class Listener
{
public:
	bool open(std::uint16_t port = 0); ///< on this port of this computer, 0: a free one. Not reachable from outside
	std::uint16_t port() const { return _port; }
	Socket accept(std::chrono::milliseconds timeout);

private:
	Socket _socket;
	std::uint16_t _port{0};
};

class Connection
{
public:
	enum class Result { ok, timeout, closed };

	Connection() = default;
	explicit Connection(Socket socket);

	bool is_open() const { return _socket.is_open(); }
	void close() { _socket.close(); }
	bool send(const void *data, std::size_t size);
	Result receive(void *data, std::size_t size, std::chrono::steady_clock::time_point deadline);

private:
	Socket _socket;
};

} // namespace px4::sitl
