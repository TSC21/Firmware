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
 * @file px4_instance.cpp
 */

#include "px4_instance.h"

#include <errno.h>
#include <fcntl.h>
#include <limits.h>
#include <stdlib.h>
#include <string.h>
#include <sys/file.h>
#include <sys/stat.h>
#include <unistd.h>

#include <string>
#include <vector>

#include <px4_platform_common/defines.h>
#include <px4_platform_common/init.h>
#include <px4_platform_common/log.h>

#include "apps.h"
#include "startup_shell/shell.h"

#define MODULE_NAME "px4"

#if defined(__APPLE__)
#include <crt_externs.h>
#define environ (*_NSGetEnviron()) // a library cannot use the variable
#elif !defined(environ)
extern "C" char **environ;
#endif

static const char *LOCK_FILE_PATH = "/tmp/px4_lock";

#ifndef PATH_MAX
#define PATH_MAX 1024
#endif

namespace px4
{
void init_once();
}

static bool file_exists(const std::string &name)
{
	struct stat buffer;
	return (stat(name.c_str(), &buffer) == 0);
}

static bool dir_exists(const std::string &path)
{
	struct stat info;

	if (stat(path.c_str(), &info) != 0) {
		return false;

	} else if (info.st_mode & S_IFDIR) {
		return true;

	}

	return false;
}

static std::string pwd()
{
	char temp[PATH_MAX];
	return (getcwd(temp, PATH_MAX) ? std::string(temp) : std::string(""));
}

static int mkdir_p(const std::string &path)
{
	std::string tmp = path;

	for (size_t i = 1; i < tmp.size(); ++i) {
		if (tmp[i] == '/') {
			tmp[i] = '\0';

			if (mkdir(tmp.c_str(), S_IRWXU | S_IRWXG | S_IRWXO) != 0 && errno != EEXIST) {
				return -1;
			}

			tmp[i] = '/';
		}
	}

	if (mkdir(tmp.c_str(), S_IRWXU | S_IRWXG | S_IRWXO) != 0 && errno != EEXIST) {
		return -1;
	}

	return 0;
}

static int change_directory(const std::string &directory)
{
	// create directory (including intermediate components)
	if (!dir_exists(directory)) {
		if (mkdir_p(directory) != 0) {
			PX4_ERR("Error creating directory: %s (%s)", directory.c_str(), strerror(errno));
			return -1;
		}
	}

	// change directory
	int ret = chdir(directory.c_str());

	if (ret == -1) {
		PX4_ERR("Error changing current path to: %s (%s)", directory.c_str(), strerror(errno));
		return -1;
	}

	return PX4_OK;
}

static int create_symlinks_if_needed(std::string &data_path)
{
	std::string current_path = pwd();

	if (data_path.empty()) {
		// No data path given, we'll just try to use the current working dir.
		data_path = current_path;
		PX4_INFO("assuming working directory is rootfs, no symlinks needed.");
		return PX4_OK;
	}

	if (data_path == current_path) {
		// We are already running in the data path, so no need to symlink
		PX4_INFO("working directory seems to be rootfs, no symlinks needed");
		return PX4_OK;
	}

	const std::string path_sym_link = "etc";

	PX4_DEBUG("path sym link: %s", path_sym_link.c_str());

	std::string src_path = data_path;
	std::string dest_path = current_path + "/" + path_sym_link;

	struct stat info;

	if (lstat(dest_path.c_str(), &info) == 0) {
		if (S_ISLNK(info.st_mode)) {
			// recreate the symlink, as it might point to some other location than what we want now
			unlink(dest_path.c_str());

		} else if (S_ISDIR(info.st_mode)) {
			return PX4_OK;
		}

	}

	PX4_DEBUG("Creating symlink %s -> %s\n", src_path.c_str(), dest_path.c_str());

	// create sym-link
	int ret = symlink(src_path.c_str(), dest_path.c_str());

	if (ret != 0) {
		PX4_ERR("Error creating symlink %s -> %s", src_path.c_str(), dest_path.c_str());
		return ret;

	} else {
		PX4_DEBUG("Successfully created symlink %s -> %s", src_path.c_str(), dest_path.c_str());
	}

	return PX4_OK;
}

static int create_dirs()
{
	std::string current_path = pwd();

	// The storage directory holds everything PX4 writes, and is the only part of the
	// filesystem root that MAVLink FTP is allowed to write to.
	std::vector<std::string> dirs{PX4_STORAGEDIR, PX4_STORAGEDIR "/log", PX4_STORAGEDIR "/eeprom"};

	for (const auto &dir : dirs) {
		PX4_DEBUG("mkdir: %s", dir.c_str());;
		std::string dir_path = (dir[0] == '/') ? dir : current_path + "/" + dir;

		if (dir_exists(dir_path)) {
			continue;
		}

		// create dirs
		int ret = mkdir(dir_path.c_str(), S_IRWXU | S_IRWXG | S_IRWXO);

		if (ret != OK) {
			PX4_WARN("failed creating new dir: %s", dir_path.c_str());
			return ret;

		} else {
			PX4_DEBUG("Successfully created dir %s", dir_path.c_str());
		}
	}

	return PX4_OK;
}

static int run_startup_script(const std::string &commands_file, const std::string &absolute_binary_path,
		       int instance)
{
	std::string shell_command("/bin/sh ");

	shell_command += commands_file + ' ' + std::to_string(instance);

	// Update the PATH variable to include the absolute_binary_path
	// (required for the px4-alias.sh script and px4-* commands).
	// They must be within the same directory as the px4 binary
	const char *path_variable = "PATH";
	std::string updated_path = absolute_binary_path;
	const char *path = getenv(path_variable);

	if (path) {
		std::string spath = path;

		// Check if absolute_binary_path already in PATH
		bool already_in_path = false;
		std::size_t current, previous = 0;
		current = spath.find(':');

		while (current != std::string::npos) {
			if (spath.substr(previous, current - previous) == absolute_binary_path) {
				already_in_path = true;
			}

			previous = current + 1;
			current = spath.find(':', previous);
		}

		if (spath.substr(previous, current - previous) == absolute_binary_path) {
			already_in_path = true;
		}

		if (!already_in_path) {
			// Prepend to path to prioritize PX4 commands over potentially already installed PX4 commands.
			updated_path = updated_path + ":" + path;
			setenv(path_variable, updated_path.c_str(), 1);
		}
	}


	PX4_INFO("startup script: %s", shell_command.c_str());

	int ret = 0;

	if (!shell_command.empty()) {
		ret = system(shell_command.c_str());

		if (ret == 0) {
			PX4_INFO("Startup script returned successfully");

		} else {
			PX4_ERR("Startup script returned with return value: %d", ret);
		}

	} else {
		PX4_INFO("Startup script empty");
	}

	return ret;
}

static int get_server_running(int instance, bool *is_server_running)
{
	const std::string file_lock_path = std::string(LOCK_FILE_PATH) + '-' + std::to_string(instance);
	int fd = open(file_lock_path.c_str(), O_RDWR | O_CREAT, 0666);

	if (fd < 0) {
		PX4_ERR("%s: failed to create lock file: %s, reason=%s", __func__, file_lock_path.c_str(), strerror(errno));
		return PX4_ERROR;
	}

	int status = PX4_OK;
	struct flock lock;
	memset(&lock, 0, sizeof(struct flock));

	// Exclusive write lock, cover the entire file (regardless of size)
	lock.l_type = F_WRLCK;
	lock.l_whence = SEEK_SET;

	if (fcntl(fd, F_GETLK, &lock) < 0) {
		PX4_ERR("%s: failed to get check for lock on file: %s, reason=%s", __func__, file_lock_path.c_str(), strerror(errno));
		status = PX4_ERROR;

	} else {
		// F_GETLK will set l_type to F_UNLCK if no one had a lock on the file. Otherwise,
		// it means that the server is running and has a lock on the file
		if (lock.l_type != F_UNLCK) {
			*is_server_running = true;

		} else {
			*is_server_running = false;
		}
	}

	close(fd);

	return status;
}

static int set_server_running(int instance)
{
	const std::string file_lock_path = std::string(LOCK_FILE_PATH) + '-' + std::to_string(instance);
	int fd = open(file_lock_path.c_str(), O_RDWR | O_CREAT, 0666);

	if (fd < 0) {
		PX4_ERR("%s: failed to create lock file: %s, reason=%s", __func__, file_lock_path.c_str(), strerror(errno));
		return PX4_ERROR;
	}

	int status = PX4_OK;

	struct flock lock;
	memset(&lock, 0, sizeof(struct flock));

	// Exclusive lock, cover the entire file (regardless of size).
	lock.l_type = F_WRLCK;
	lock.l_whence = SEEK_SET;

	if (fcntl(fd, F_SETLK, &lock) < 0) {
		PX4_ERR("%s: failed to set lock on file: %s, reason=%s", __func__, file_lock_path.c_str(), strerror(errno));
		status = PX4_ERROR;
		close(fd);
	}

	// note: server leaks the file handle, on purpose, in order to keep the lock on the file until the process terminates.
	// In this case we return false so the server code path continues now that we have the lock.

	return status;
}

int Px4Instance::is_running(int number, bool *is_server_running)
{
	return get_server_running(number, is_server_running);
}

int Px4Instance::prepare_folder()
{
	// change the CWD before setting up links and other directories
	if (!_options.working_directory.empty()) {
		const int ret = change_directory(_options.working_directory);

		if (ret != PX4_OK) {
			return ret;
		}
	}

	bool server_is_running = false;
	int ret = get_server_running(_options.number, &server_is_running);

	if (ret != PX4_OK) {
		PX4_ERR("Failed to get server status");
		return ret;
	}

	if (server_is_running) {
		// allow running multiple instances, but the server is only started for the first
		PX4_INFO("PX4 server already running for instance %i", _options.number);
		return PX4_ERROR;
	}

	ret = create_symlinks_if_needed(_options.data_path);

	if (ret != PX4_OK) {
		return ret;
	}

	if (!_options.test_data_path.empty()) {
		const std::string required_test_data_path = "./test_data";

		if (!dir_exists(required_test_data_path)) {
			ret = symlink(_options.test_data_path.c_str(), required_test_data_path.c_str());

			if (ret != PX4_OK) {
				return ret;
			}
		}
	}

	if (!file_exists(_options.commands_file)) {
		PX4_ERR("Error opening startup file, does not exist: %s", _options.commands_file.c_str());
		return -1;
	}

	return create_dirs();
}

int Px4Instance::start()
{
	int ret = prepare_folder();

	if (ret != PX4_OK) {
		return ret;
	}

	// Initialize PX4 (uORB, work queues, logging, ...) before starting the
	// daemon server. The server's client-handler thread spawns module tasks
	// (e.g. dataman), so platform init must happen-before that thread is
	// created. Otherwise those tasks race on globals such as the uORB::Manager
	// instance pointer and the log message advertisement.
	px4::init_once();
	px4::init(0, nullptr, "px4");

	_server.reset(new px4_daemon::Server(_options.number));
	_server->start();

	// Don't set this up until PX4 is up and running
	ret = set_server_running(_options.number);

	if (ret != PX4_OK) {
		return ret;
	}

	_is_locked = true;
	return _options.has_own_shell ? run_own_shell() : run_startup_script(_options.commands_file, _options.binary_path, _options.number);
}

/** px4-<command> --instance N ... runs in this process, as the server runs it for a client */
bool Px4Instance::run_script_command(int number, const std::vector<std::string> &words, int output, int &status)
{
	static const std::string prefix{PX4_SHELL_COMMAND_PREFIX};
	static const apps_map_type commands = [] { apps_map_type map; init_app_map(map); return map; }();
	const bool has_number = words.size() > 2 && words[1] == "--instance";

	if (words[0].compare(0, prefix.size(), prefix) != 0 || commands.count(words[0].substr(prefix.size())) == 0
	    || (has_number ? words[2] : "0") != std::to_string(number)) {
		return false; // another program, or a client for another instance
	}

	std::string line = words[0].substr(prefix.size());

	for (size_t i = has_number ? 3 : 1; i < words.size(); i++) {
		line += ' ' + words[i];
	}

	FILE *const stream = fdopen(dup(output), "w");

	if (stream == nullptr) {
		return false;
	}

	setvbuf(stream, nullptr, _IOLBF, BUFSIZ);
	status = px4_daemon::Server::run_command(line, stream, false) & 0xff;
	fclose(stream);
	return true;
}

int Px4Instance::run_own_shell()
{
	const int number = _options.number;
	const std::atomic<bool> &should_stop = _should_stop;

	// It stays until the process ends, because commands in the background can run longer than the script
	auto *shell = new px4_shell::Shell({
		[number](const px4_shell::Words & words, int output, int &status) { return run_script_command(number, words, output, status); },
		[&should_stop] { return should_stop.load(); }
	});

	px4_shell::Words environment;

	for (char **variable = environ; *variable != nullptr; variable++) {
		environment.push_back(*variable);
	}

	environment.push_back("PATH=" + std::string{getenv("PATH") ? getenv("PATH") : ""} + ':' + _options.binary_path);
	PX4_INFO("startup script: %s %d, in the shell of px4", _options.commands_file.c_str(), number);
	const int log = fileno(px4_daemon::Server::get_log());
	return shell->run_script(_options.commands_file, {std::to_string(number)}, environment, {STDIN_FILENO, log, log});
}

Px4Instance::~Px4Instance()
{
	if (_is_locked) {
		const std::string file_lock_path = std::string(LOCK_FILE_PATH) + '-' + std::to_string(_options.number);
		int fd_flock = open(file_lock_path.c_str(), O_RDWR, 0666);

		if (fd_flock >= 0) {
			unlink(file_lock_path.c_str());
			flock(fd_flock, LOCK_UN);
			close(fd_flock);
		}
	}
}
