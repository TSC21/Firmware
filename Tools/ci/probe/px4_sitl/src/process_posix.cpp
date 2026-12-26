#include "process.hpp"

#include <cerrno>
#include <csignal>
#include <cstring>
#include <map>
#include <thread>

#include <fcntl.h>
#include <spawn.h>
#include <sys/wait.h>
#include <unistd.h>

extern char **environ;

namespace px4::sitl
{

bool Process::start(const ProcessConfig &config, std::string &error)
{
	std::map<std::string, std::string> variables;

	for (char **entry = environ; *entry != nullptr; entry++) {
		const std::string text{*entry};
		const std::size_t separator = text.find('=');
		variables[text.substr(0, separator)] = separator == std::string::npos ? "" : text.substr(separator + 1);
	}

	for (const auto &[name, value] : config.environment) {
		variables[name] = value;
	}

	std::vector<std::string> strings;

	for (const auto &[name, value] : variables) {
		strings.push_back(name + '=' + value);
	}

	std::vector<char *> environment;

	for (std::string &string : strings) {
		environment.push_back(string.data());
	}

	environment.push_back(nullptr);

	std::string program = config.program.string();
	std::vector<std::string> texts{config.arguments};
	std::vector<char *> arguments{program.data()};

	for (std::string &text : texts) {
		arguments.push_back(text.data());
	}

	arguments.push_back(nullptr);

	posix_spawn_file_actions_t files;
	posix_spawn_file_actions_init(&files);
	posix_spawn_file_actions_addopen(&files, 0, "/dev/null", O_RDONLY, 0);
	posix_spawn_file_actions_addopen(&files, 1, config.output.c_str(), O_WRONLY | O_CREAT | O_TRUNC | O_APPEND, 0644);
	posix_spawn_file_actions_adddup2(&files, 1, 2);

	if (config.descriptor >= 0) {
		posix_spawn_file_actions_adddup2(&files, config.descriptor, 3);
	}

#if defined(__GLIBC__)
#if __GLIBC_PREREQ(2, 34)
	posix_spawn_file_actions_addclosefrom_np(&files, 4); // nothing else of this program is for px4
#endif
#endif

	// The signals of a fresh process, and a Ctrl-C in the terminal is for this program
	posix_spawnattr_t attributes;
	posix_spawnattr_init(&attributes);
	sigset_t none, all;
	sigemptyset(&none);
	sigfillset(&all);
	posix_spawnattr_setsigmask(&attributes, &none);
	posix_spawnattr_setsigdefault(&attributes, &all);
	posix_spawnattr_setpgroup(&attributes, 0);
	short flags = POSIX_SPAWN_SETSIGMASK | POSIX_SPAWN_SETSIGDEF | POSIX_SPAWN_SETPGROUP;
#if defined(__APPLE__)
	flags |= POSIX_SPAWN_CLOEXEC_DEFAULT;
#endif
	posix_spawnattr_setflags(&attributes, flags);

	pid_t id = 0;
	const int result = posix_spawn(&id, program.c_str(), &files, &attributes, arguments.data(), environment.data());
	posix_spawnattr_destroy(&attributes);
	posix_spawn_file_actions_destroy(&files);

	if (result != 0) {
		error = program + ": " + std::strerror(result);
		return false;
	}

	_id = id;
	return true;
}

std::optional<std::string> Process::wait(std::chrono::milliseconds timeout)
{
	const auto end = std::chrono::steady_clock::now() + timeout;

	while (_id != 0) {
		int status = 0;
		const pid_t result = ::waitpid(static_cast<pid_t>(_id), &status, WNOHANG);

		if (result == 0) {
			if (std::chrono::steady_clock::now() >= end) {
				return std::nullopt;
			}

			std::this_thread::sleep_for(std::chrono::milliseconds(1));
			continue;
		}

		_id = 0;

		if (result > 0 && WIFEXITED(status)) {
			return "exit code " + std::to_string(WEXITSTATUS(status));
		}

		if (result > 0 && WIFSIGNALED(status)) {
			return "signal " + std::to_string(WTERMSIG(status)) + " (" + ::strsignal(WTERMSIG(status)) + ")";
		}
	}

	return "it is gone";
}

void Process::kill()
{
	if (_id != 0) {
		::kill(-static_cast<pid_t>(_id), SIGKILL); // with the shell of its startup script
		(void)wait(std::chrono::milliseconds(5000));
	}
}

} // namespace px4::sitl
