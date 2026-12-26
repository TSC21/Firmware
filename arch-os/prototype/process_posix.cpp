/**
 * @file process_posix.cpp
 *
 * Linux, macOS and Android (API 28, for posix_spawn()).
 */
#include "process.hpp"

#include <cerrno>
#include <csignal>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <dlfcn.h>
#include <fcntl.h>
#include <poll.h>
#include <spawn.h>
#include <sys/socket.h>
#include <sys/stat.h>
#include <sys/un.h>
#include <sys/wait.h>
#include <thread>
#include <unistd.h>

extern char **environ;

namespace px4_sitl
{

namespace
{

/** Not for children, or px4 would hold the end of our side open. And a px4 that has gone is no reason for a signal. */
int prepare(int fd)
{
	fcntl(fd, F_SETFD, FD_CLOEXEC);
#if defined(SO_NOSIGPIPE)
	const int yes = 1;
	setsockopt(fd, SOL_SOCKET, SO_NOSIGPIPE, &yes, sizeof(yes));
#endif
	return fd;
}

#if !defined(MSG_NOSIGNAL)
constexpr int MSG_NOSIGNAL = 0; // macOS, see SO_NOSIGPIPE
#endif
#if !defined(SOCK_CLOEXEC)
constexpr int SOCK_CLOEXEC = 0; // macOS: a program that another thread starts in this moment inherits the socket
#endif

} // namespace

bool Stream::create_pair(Stream &ours, Stream &for_child)
{
	int ends[2];

	if (socketpair(AF_UNIX, SOCK_STREAM | SOCK_CLOEXEC, 0, ends) != 0) {
		return false;
	}

	ours = Stream(prepare(ends[0]));
	for_child = Stream(prepare(ends[1]));
	return true;
}

Stream Stream::connect_to_commands(const std::string &folder, int instance)
{
	const std::string path = folder + "/px4-sock-" + std::to_string(instance);
	sockaddr_un address{};
	address.sun_family = AF_UNIX;
	Stream stream(prepare(socket(AF_UNIX, SOCK_STREAM | SOCK_CLOEXEC, 0)));

	if (path.size() >= sizeof(address.sun_path)) {
		return Stream();
	}

	memcpy(address.sun_path, path.c_str(), path.size() + 1);
	return connect(static_cast<int>(stream._handle), reinterpret_cast<sockaddr *>(&address), sizeof(address)) == 0 ? std::move(stream) : Stream();
}

bool Stream::send(const void *data, size_t size)
{
	const char *next = static_cast<const char *>(data);

	while (size > 0) {
		const ssize_t sent = ::send(static_cast<int>(_handle), next, size, MSG_NOSIGNAL);

		if (sent > 0) {
			next += sent;
			size -= static_cast<size_t>(sent);

		} else if (errno != EINTR) {
			return false;
		}
	}

	return true;
}

int Stream::receive(void *data, size_t size, int timeout_ms)
{
	for (;;) {
		// A wait for ever needs no second system call
		if (timeout_ms >= 0) {
			pollfd wait{static_cast<int>(_handle), POLLIN, 0};
			const int ready = poll(&wait, 1, timeout_ms);

			if (ready <= 0) {
				return ready == 0 || errno == EINTR ? 0 : -1;
			}
		}

		const ssize_t received = recv(static_cast<int>(_handle), data, size, 0);

		if (received > 0) {
			return static_cast<int>(received);
		}

		if (received == 0 || errno != EINTR) {
			return -1;
		}
	}
}

void Stream::end()
{
	if (is_open()) {
		shutdown(static_cast<int>(_handle), SHUT_RDWR);
	}

	close();
}

void Stream::close()
{
	if (is_open()) {
		::close(static_cast<int>(_handle));
		_handle = NONE;
	}
}

Result Process::start(const std::string &program, const std::vector<std::string> &arguments, const std::vector<std::string> &environment,
		      const Stream &input, const std::string &output_file)
{
	std::vector<char *> argv{const_cast<char *>(program.c_str())};
	std::vector<char *> envp;

	for (const std::string &argument : arguments) { argv.push_back(const_cast<char *>(argument.c_str())); }

	// The first of a name counts
	for (const std::string &variable : environment) { envp.push_back(const_cast<char *>(variable.c_str())); }

	for (char **variable = environ; *variable != nullptr; variable++) { envp.push_back(*variable); }

	argv.push_back(nullptr);
	envp.push_back(nullptr);

	posix_spawn_file_actions_t files;
	posix_spawn_file_actions_init(&files);
	posix_spawn_file_actions_adddup2(&files, static_cast<int>(input.handle()), STDIN_FILENO);
	posix_spawn_file_actions_addopen(&files, STDOUT_FILENO, output_file.c_str(), O_WRONLY | O_CREAT | O_TRUNC, 0666);
	posix_spawn_file_actions_adddup2(&files, STDOUT_FILENO, STDERR_FILENO);

	// A program may block or ignore signals. And Ctrl-C in its terminal is for the program, which then ends px4
	posix_spawnattr_t attributes;
	posix_spawnattr_init(&attributes);
	sigset_t none, all;
	sigemptyset(&none);
	sigfillset(&all);
	sigdelset(&all, SIGKILL); // these two have no other action, and Android's posix_spawn() gives up when it cannot set them
	sigdelset(&all, SIGSTOP);
	posix_spawnattr_setsigmask(&attributes, &none);
	posix_spawnattr_setsigdefault(&attributes, &all);
	posix_spawnattr_setpgroup(&attributes, 0);
	short flags = POSIX_SPAWN_SETSIGMASK | POSIX_SPAWN_SETSIGDEF | POSIX_SPAWN_SETPGROUP;
#if defined(POSIX_SPAWN_CLOEXEC_DEFAULT)
	flags |= POSIX_SPAWN_CLOEXEC_DEFAULT; // macOS: px4 gets nothing else that this program has open
#endif
	posix_spawnattr_setflags(&attributes, flags);

	pid_t id = 0;
	const int error = posix_spawn(&id, program.c_str(), &files, &attributes, argv.data(), envp.data());
	posix_spawn_file_actions_destroy(&files);
	posix_spawnattr_destroy(&attributes);

	if (error != 0) {
		return {Error::System, "cannot start " + program + ": " + strerror(error)};
	}

	_id = id;
	_owner = getpid();
	_running = true;
	return {};
}

Result Process::run_here(const std::string &library, const std::vector<std::string> &arguments, std::vector<std::string> environment, Stream input)
{
	static std::vector<std::string> variables, values; // px4 keeps using them
	void *const loaded = values.empty() ? dlopen(library.c_str(), RTLD_NOW | RTLD_LOCAL) : nullptr;
	const auto run = loaded != nullptr ? reinterpret_cast<int (*)(int, char **)>(dlsym(loaded, "px4_run")) : nullptr;

	if (run == nullptr) {
		return {Error::System, values.empty() ? "cannot load " + library + ": " + dlerror() : "there can be only one px4 in a process"};
	}

	environment.push_back("PX4_SIM_FD=" + std::to_string(input.release()));
	variables = std::move(environment);
	values = arguments;
	values.insert(values.begin(), library);

	for (std::string &variable : variables) { putenv(&variable[0]); }

	std::thread([run] {
		std::vector<char *> argv;

		for (std::string &value : values) { argv.push_back(&value[0]); }

		argv.push_back(nullptr);
		run(static_cast<int>(argv.size()) - 1, argv.data());
	}).detach();
	return {};
}

bool Process::is_ours() const { return _owner == getpid(); }

ExitStatus Process::status()
{
	int status = 0;

	if (_running && waitpid(_id, &status, WNOHANG) != 0) { // -1: somebody else has waited for all children
		_running = false;
		_status.code = WIFEXITED(status) ? WEXITSTATUS(status) : 0;
		_status.signal = WIFSIGNALED(status) ? WTERMSIG(status) : 0;
	}

	_status.running = _running;
	return _status;
}

void Process::end(int timeout_ms)
{
	if (!is_ours()) {
		_running = false;
	}

	for (; status().running && timeout_ms > 0; timeout_ms--) {
		const timespec ms{0, 1000000};
		nanosleep(&ms, nullptr);
	}

	if (_running) {
		kill(_id, SIGKILL);
		int status = 0;
		waitpid(_id, &status, 0);
		_status.signal = SIGKILL;
		_running = false;
	}
}

std::string make_folder(const std::string &path)
{
	for (size_t i = 1; i < path.size(); i++) {
		if (path[i] == '/') { mkdir(path.substr(0, i).c_str(), 0777); }
	}

	mkdir(path.c_str(), 0777);
	return absolute_path(path);
}

std::string absolute_path(const std::string &path)
{
	char *const absolute = realpath(path.c_str(), nullptr);
	const std::string result = absolute != nullptr ? absolute : "";
	free(absolute);
	return result;
}

} // namespace px4_sitl
