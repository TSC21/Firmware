#include "failure.hpp"
#include "os.hpp"

#include <cerrno>
#include <csignal>
#include <cstdlib>
#include <cstring>

#include <arpa/inet.h>
#include <dlfcn.h>
#include <fcntl.h>
#include <netinet/in.h>
#include <netinet/tcp.h>
#include <poll.h>
#include <spawn.h>
#include <sys/socket.h>
#include <sys/stat.h>
#include <sys/time.h>
#include <sys/un.h>
#include <sys/wait.h>
#include <unistd.h>

#if defined(__APPLE__)
#include <crt_externs.h>
#define environ (*_NSGetEnviron()) // a library cannot use the variable
#else
extern "C" char **environ;
#endif

#if defined(__APPLE__)
static constexpr const char *SHARED_LIBRARY_ENDING = ".dylib";
#else
static constexpr const char *SHARED_LIBRARY_ENDING = ".so";
#endif

struct ChildProcess::Handle {
	/** px4 leads a group with its startup script and the commands in it. What is left of them would go on in the next px4 with the same number */
	void end_group()
	{
		::kill(-pid, SIGKILL); // before waitpid(), after which the number may belong to somebody else
		::waitpid(pid, &status, 0);
		pid = -1;
	}

	pid_t pid{-1};
	int status{0};
};

ChildProcess::~ChildProcess()
{
	const auto deadline = std::chrono::steady_clock::now() + std::chrono::seconds(3);

	while (is_running() && std::chrono::steady_clock::now() < deadline) {
		::usleep(1000);
	}

	if (is_running()) {
		_handle->end_group();
	}
}

ChildProcess::ChildProcess(const std::string &program, const std::vector<std::string> &arguments, const std::vector<std::string> &variables,
			   const std::string &output_file) :
	_handle(new Handle)
{
	std::vector<char *> argv{const_cast<char *>(program.c_str())};
	std::vector<char *> environment;

	for (const std::string &argument : arguments) {
		argv.push_back(const_cast<char *>(argument.c_str()));
	}

	argv.push_back(nullptr);

	for (const std::string &variable : variables) {
		environment.push_back(const_cast<char *>(variable.c_str()));
	}

	for (char **variable = environ; *variable != nullptr; variable++) {
		const std::string name{*variable, std::strcspn(*variable, "=") + 1};
		bool is_replaced = false;

		for (const std::string &own : variables) {
			is_replaced = is_replaced || own.rfind(name, 0) == 0;
		}

		if (!is_replaced) {
			environment.push_back(*variable);
		}
	}

	environment.push_back(nullptr);

	posix_spawn_file_actions_t files;
	posix_spawn_file_actions_init(&files);
	posix_spawn_file_actions_addopen(&files, 0, "/dev/null", O_RDONLY, 0);
	posix_spawn_file_actions_addopen(&files, 1, output_file.c_str(), O_WRONLY | O_CREAT | O_TRUNC | O_APPEND, 0666);
	posix_spawn_file_actions_adddup2(&files, 1, 2);
	posix_spawnattr_t attributes;
	posix_spawnattr_init(&attributes);
	posix_spawnattr_setflags(&attributes, POSIX_SPAWN_SETPGROUP);
	const int ret = posix_spawn(&_handle->pid, program.c_str(), &files, &attributes, argv.data(), environment.data());
	posix_spawnattr_destroy(&attributes);
	posix_spawn_file_actions_destroy(&files);

	if (ret != 0) {
		_handle->pid = -1;
		throw Failure{PX4_SITL_ERROR_SYSTEM, "cannot start " + program + ": " + std::strerror(ret)};
	}
}

bool ChildProcess::is_running()
{
	siginfo_t ended{};

	if (_handle->pid > 0 && ::waitid(P_PID, static_cast<id_t>(_handle->pid), &ended, WEXITED | WNOHANG | WNOWAIT) == 0
	    && ended.si_pid == _handle->pid) {
		_handle->end_group();
	}

	return _handle->pid > 0;
}

std::string ChildProcess::how_it_ended() const
{
	const int status = _handle->status;

	if (WIFSIGNALED(status)) {
		return "PX4 has crashed with signal " + std::to_string(WTERMSIG(status)) + " (" + strsignal(WTERMSIG(status)) + ')';
	}

	return "PX4 has ended with exit code " + std::to_string(WEXITSTATUS(status));
}

struct Stream::Handle {
	explicit Handle(int descriptor) : fd(descriptor) { ::fcntl(fd, F_SETFD, FD_CLOEXEC); }
	~Handle() { ::close(fd); }
	int fd;
};

Stream::Stream() = default;
Stream::Stream(Stream &&) noexcept = default;
Stream &Stream::operator=(Stream &&) noexcept = default;
Stream::~Stream() = default;

#if defined(MSG_NOSIGNAL)
static constexpr int SEND_FLAGS = MSG_NOSIGNAL;
#else
static constexpr int SEND_FLAGS = 0; // macOS has SO_NOSIGPIPE, see Listener::accept()
#endif

bool Stream::send(const uint8_t *data, size_t size)
{
	while (size > 0) {
		const ssize_t sent = ::send(_handle->fd, data, size, SEND_FLAGS);

		if (sent < 0 && errno != EINTR) {
			return false;
		}

		data += sent > 0 ? sent : 0;
		size -= sent > 0 ? static_cast<size_t>(sent) : 0;
	}

	return true;
}

Stream::Received Stream::receive(uint8_t *data, size_t size, size_t &received)
{
	while (true) {
		const ssize_t count = ::recv(_handle->fd, data, size, 0);

		if (count > 0) {
			received = static_cast<size_t>(count);
			return Received::Data;
		}

		if (count == 0 || (errno != EAGAIN && errno != EINTR)) {
			return Received::End;
		}

		if (errno == EAGAIN) {
			return Received::NothingInTime;
		}
	}
}

Listener::Listener(std::string &address)
{
	bool is_good = false;

	if (address.rfind("unix:", 0) == 0) {
		sockaddr_un local{};
		local.sun_family = AF_UNIX;
		std::strncpy(local.sun_path, address.c_str() + 5, sizeof(local.sun_path) - 1);
		::unlink(local.sun_path);
		_stream._handle = std::make_unique<Stream::Handle>(::socket(AF_UNIX, SOCK_STREAM, 0));
		is_good = ::bind(_stream._handle->fd, reinterpret_cast<const sockaddr *>(&local), sizeof(local)) == 0;

	} else {
		sockaddr_in local{};
		local.sin_family = AF_INET;
		local.sin_addr.s_addr = htonl(INADDR_LOOPBACK);

		if (!address.empty()) {
			const size_t colon = address.rfind(':');
			local.sin_addr.s_addr = ::inet_addr(address.substr(4, colon - 4).c_str());
			local.sin_port = htons(static_cast<uint16_t>(std::stoi(address.substr(colon + 1))));
		}

		_stream._handle = std::make_unique<Stream::Handle>(::socket(AF_INET, SOCK_STREAM, 0));
		const int yes = 1;
		::setsockopt(_stream._handle->fd, SOL_SOCKET, SO_REUSEADDR, &yes, sizeof(yes));
		is_good = ::bind(_stream._handle->fd, reinterpret_cast<const sockaddr *>(&local), sizeof(local)) == 0;
		socklen_t size = sizeof(local);
		::getsockname(_stream._handle->fd, reinterpret_cast<sockaddr *>(&local), &size);
		address = "tcp:127.0.0.1:" + std::to_string(ntohs(local.sin_port));
	}

	if (!is_good || ::listen(_stream._handle->fd, 1) != 0) {
		throw Failure{PX4_SITL_ERROR_SYSTEM, "cannot listen at " + address + ": " + std::strerror(errno)};
	}
}

Listener::~Listener() = default;

bool Listener::wait(std::chrono::milliseconds duration)
{
	pollfd item{_stream._handle->fd, POLLIN, 0};
	return ::poll(&item, 1, static_cast<int>(duration.count())) > 0;
}

Stream::Stream(int descriptor, std::chrono::milliseconds timeout) : _handle(new Handle{descriptor})
{
	const int yes = 1;
	::setsockopt(descriptor, IPPROTO_TCP, TCP_NODELAY, &yes, sizeof(yes)); // refused by a local socket, which has no delay
#if defined(SO_NOSIGPIPE)
	::setsockopt(descriptor, SOL_SOCKET, SO_NOSIGPIPE, &yes, sizeof(yes));
#endif
	timeval limit {};
	limit.tv_sec = static_cast<decltype(limit.tv_sec)>(timeout.count() / 1000);
	limit.tv_usec = static_cast<decltype(limit.tv_usec)>(timeout.count() % 1000 * 1000);
	::setsockopt(descriptor, SOL_SOCKET, SO_RCVTIMEO, &limit, sizeof(limit));
}

Stream Listener::accept(std::chrono::milliseconds timeout)
{
	return Stream{::accept(_stream._handle->fd, nullptr, nullptr), timeout};
}

std::string find_own_folder()
{
	Dl_info self{};
	dladdr(reinterpret_cast<void *>(&find_own_folder), &self);
	const std::string file{self.dli_fname};
	return file.substr(0, file.rfind('/'));
}

void *load_function(const std::string &library, const char *name)
{
	void *const handle = dlopen((library + SHARED_LIBRARY_ENDING).c_str(), RTLD_NOW | RTLD_LOCAL);
	void *const function = handle ? dlsym(handle, name) : nullptr;

	if (function == nullptr) {
		throw Failure{PX4_SITL_ERROR_SYSTEM, dlerror()};
	}

	return function;
}

void set_variable(const std::string &variable)
{
	const size_t equals = variable.find('=');
	::setenv(variable.substr(0, equals).c_str(), variable.c_str() + equals + 1, 1);
}

std::string prepend_to_path(const std::string &folder)
{
	const char *path = std::getenv("PATH");
	return "PATH=" + folder + ':' + (path ? path : "/bin:/usr/bin");
}

void write_empty_file(const std::string &folder, const std::string &name)
{
	::mkdir(folder.c_str(), 0777);
	::close(::open((folder + '/' + name).c_str(), O_WRONLY | O_CREAT | O_TRUNC, 0666));
}
