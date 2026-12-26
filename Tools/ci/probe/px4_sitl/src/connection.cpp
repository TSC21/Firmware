#include "connection.hpp"

#include <algorithm>
#include <utility>

#if defined(_WIN32)
#include <winsock2.h>
#include <ws2tcpip.h>
using socklen_t = int;
using Size = int;
#else
#include <arpa/inet.h>
#include <cerrno>
#include <fcntl.h>
#include <netinet/in.h>
#include <netinet/tcp.h>
#include <poll.h>
#include <sys/socket.h>
#include <unistd.h>
using Size = std::size_t;
#endif

namespace px4::sitl
{

namespace
{

#if defined(_WIN32)
constexpr int NO_SIGNAL = 0;
bool interrupted() { return false; }
int wait_readable(Socket::Handle handle, int timeout_ms)
{
	WSAPOLLFD fd{handle, POLLRDNORM, 0};
	return WSAPoll(&fd, 1, timeout_ms);
}
struct Library {
	Library() { WSADATA data; WSAStartup(MAKEWORD(2, 2), &data); }
	~Library() { WSACleanup(); }
};
#else
#if defined(MSG_NOSIGNAL)
constexpr int NO_SIGNAL = MSG_NOSIGNAL;
#else
constexpr int NO_SIGNAL = 0; // macOS: SO_NOSIGPIPE below
#endif
bool interrupted() { return errno == EINTR; }
int wait_readable(Socket::Handle handle, int timeout_ms)
{
	pollfd fd{handle, POLLIN, 0};
	return ::poll(&fd, 1, timeout_ms);
}
#endif

void prepare(Socket::Handle handle)
{
	const int yes = 1;
	setsockopt(handle, IPPROTO_TCP, TCP_NODELAY, reinterpret_cast<const char *>(&yes), sizeof(yes));
#if defined(SO_NOSIGPIPE)
	setsockopt(handle, SOL_SOCKET, SO_NOSIGPIPE, &yes, sizeof(yes));
#endif
}

Socket::Handle new_socket()
{
#if defined(_WIN32)
	static const Library library;
	return ::WSASocketW(AF_INET, SOCK_STREAM, 0, nullptr, 0, WSA_FLAG_OVERLAPPED | WSA_FLAG_NO_HANDLE_INHERIT);
#elif defined(SOCK_CLOEXEC)
	return ::socket(AF_INET, SOCK_STREAM | SOCK_CLOEXEC, 0);
#else
	return ::socket(AF_INET, SOCK_STREAM, 0);
#endif
}

} // namespace

Socket &Socket::operator=(Socket &&other) noexcept
{
	if (this != &other) {
		close();
		_handle = other.release();
	}

	return *this;
}

Socket::Handle Socket::release()
{
	return std::exchange(_handle, NONE);
}

void Socket::close()
{
	const Handle handle = release();

	if (handle != NONE) {
#if defined(_WIN32)
		::closesocket(handle);
#else
		::close(handle);
#endif
	}
}

#if !defined(_WIN32)
bool make_pair(Socket &ours, Socket &theirs)
{
	int ends[2];

	if (::socketpair(AF_UNIX, SOCK_STREAM, 0, ends) != 0) {
		return false;
	}

	ours = Socket{ends[0]};
	theirs = Socket{ends[1]};
	return ::fcntl(ends[0], F_SETFD, FD_CLOEXEC) == 0 && ::fcntl(ends[1], F_SETFD, FD_CLOEXEC) == 0;
}
#endif

bool Listener::open(std::uint16_t port)
{
	_socket = Socket{new_socket()};
	sockaddr_in address{};
	address.sin_family = AF_INET;
	address.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
	address.sin_port = htons(port);
	socklen_t size = sizeof(address);

	if (port != 0) { // it may have belonged to the last flight a moment ago
		const int yes = 1;
		setsockopt(_socket.handle(), SOL_SOCKET, SO_REUSEADDR, reinterpret_cast<const char *>(&yes), sizeof(yes));
	}

	if (!_socket.is_open() || ::bind(_socket.handle(), reinterpret_cast<sockaddr *>(&address), size) != 0
	    || ::listen(_socket.handle(), 1) != 0
	    || ::getsockname(_socket.handle(), reinterpret_cast<sockaddr *>(&address), &size) != 0) {
		return false;
	}

	_port = ntohs(address.sin_port);
	return true;
}

Socket Listener::accept(std::chrono::milliseconds timeout)
{
	if (wait_readable(_socket.handle(), static_cast<int>(timeout.count())) <= 0) {
		return Socket{};
	}

#if defined(SOCK_CLOEXEC) && !defined(_WIN32) && !defined(__APPLE__)
	return Socket{static_cast<Socket::Handle>(::accept4(_socket.handle(), nullptr, nullptr, SOCK_CLOEXEC))};
#else
	return Socket{static_cast<Socket::Handle>(::accept(_socket.handle(), nullptr, nullptr))};
#endif
}

Connection::Connection(Socket socket) : _socket(std::move(socket))
{
	prepare(_socket.handle());
}

bool Connection::send(const void *data, std::size_t size)
{
	const char *position = static_cast<const char *>(data);

	while (size > 0) {
		const auto sent = ::send(_socket.handle(), position, static_cast<Size>(size), NO_SIGNAL);

		if (sent <= 0) {
			if (sent < 0 && interrupted()) {
				continue;
			}

			return false;
		}

		position += sent;
		size -= static_cast<std::size_t>(sent);
	}

	return true;
}

Connection::Result Connection::receive(void *data, std::size_t size, std::chrono::steady_clock::time_point deadline)
{
	char *position = static_cast<char *>(data);

	while (size > 0) {
		const auto left = std::chrono::duration_cast<std::chrono::milliseconds>(deadline - std::chrono::steady_clock::now()).count();
		const int ready = wait_readable(_socket.handle(), static_cast<int>(std::max<long long>(left, 0)));

		if (ready == 0) {
			return Result::timeout;
		}

		const auto received = (ready > 0) ? ::recv(_socket.handle(), position, static_cast<Size>(size), 0) : -1;

		if (received <= 0) {
			if (interrupted() && received < 0) {
				continue;
			}

			return Result::closed;
		}

		position += received;
		size -= static_cast<std::size_t>(received);
	}

	return Result::ok;
}

} // namespace px4::sitl
