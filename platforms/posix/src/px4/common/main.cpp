/****************************************************************************
 *
 *   Copyright (C) 2015-2022 PX4 Development Team. All rights reserved.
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
 * @file main.cpp
 *
 * This is the main() of PX4 for POSIX.
 *
 * The application is designed as a daemon/server app with multiple clients.
 * Both, the server and the client is started using this main() function.
 *
 * If the executable is called with its usual name 'px4', it will start the
 * server. However, if it is started with an executable name (symlink) starting
 * with 'px4-' such as 'px4-navigator', it will start as a client and try to
 * connect to the server.
 *
 * The symlinks for all modules are created using the build system.
 *
 * @author Mark Charlebois <charlebm@gmail.com>
 * @author Roman Bapst <bapstroman@gmail.com>
 * @author Julian Oes <julian@oes.ch>
 * @author Beat Küng <beat-kueng@gmx.net>
 */

#include <string>
#include <algorithm>
#include <limits.h>
#include <signal.h>
#include <stdio.h>
#include <errno.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#if (_POSIX_MEMLOCK > 0)
#include <sys/mman.h>
#endif
#include <sys/stat.h>

#include <px4_platform_common/log.h>
#include <px4_platform_common/getopt.h>
#include <uORB/uORB.h>

#include "px4_daemon/client.h"
#include "px4_daemon/pxh.h"
#include "px4_instance.h"

#if defined(CONFIG_BOARD_EMBED)
#include "../../../embed/socket_host.h"
#endif // CONFIG_BOARD_EMBED

#define MODULE_NAME "px4"

static volatile bool _exit_requested = false;

static void sig_int_handler(int sig_num)
{
	fflush(stdout);
	printf("\nPX4 Exiting...\n");
	fflush(stdout);
	uorb_shutdown();
	px4_daemon::Pxh::stop();
	_exit_requested = true;
}

static void register_sig_handler()
{
	// SIGINT
	struct sigaction sig_int {};
	sig_int.sa_handler = sig_int_handler;
	sig_int.sa_flags = 0; // not SA_RESTART!

	// SIGPIPE
	// We want to ignore if a PIPE has been closed.
	struct sigaction sig_pipe {};
	sig_pipe.sa_handler = SIG_IGN;

#ifdef __PX4_CYGWIN
	// Do not catch SIGINT on Cygwin such that the process gets killed
	// TODO: All threads should exit gracefully see https://github.com/PX4/Firmware/issues/11027
	(void)sig_int; // this variable is unused
#else
	sigaction(SIGINT, &sig_int, nullptr);
#endif

	sigaction(SIGTERM, &sig_int, nullptr);
	sigaction(SIGPIPE, &sig_pipe, nullptr);

#ifdef __PX4_WINDOWS
	sigaction(SIGHUP, &sig_int, nullptr); // the console window is closed
#endif
}

static void set_cpu_scaling()
{
#if 0
	system("echo performance > /sys/devices/system/cpu/cpu0/cpufreq/scaling_governor");
	system("echo performance > /sys/devices/system/cpu/cpu3/cpufreq/scaling_governor");

	// Alternatively we could also raise the minimum frequency to save some power,
	// unfortunately this still lead to some drops.
	//system("echo 1190400 > /sys/devices/system/cpu/cpu0/cpufreq/scaling_min_freq");
#endif
}

static void wait_to_exit()
{
	while (!_exit_requested) {
		// needs to be a regular sleep not dependent on lockstep (not px4_usleep)
		usleep(100000);
	}
}

static void print_usage()
{
	printf("Usage for Server/daemon process: \n");
	printf("\n");
	printf("    px4 [-h|-d] [-s <startup_file>] [-t <test_data_directory>] [<rootfs_directory>] [-i <instance>] [-w <working_directory>]\n");
	printf("\n");
	printf("    -s <startup_file>      shell script to be used as startup (default=etc/init.d-posix/rcS)\n");
	printf("    <rootfs_directory>     directory where startup files and mixers are located,\n");
	printf("                           (if not given, CWD is used)\n");
	printf("    -i <instance>          px4 instance id to run multiple instances [0...N], default=0\n");
	printf("    -w <working_directory> directory to change to\n");
	printf("    -h                     help/usage information\n");
	printf("    -d                     daemon mode, don't start pxh shell\n");
	printf("\n");
	printf("Usage for client: \n");
	printf("\n");
	printf("    px4-MODULE [--instance <instance>] command using symlink.\n");
	printf("        e.g.: px4-commander status\n");
}

static std::string file_basename(std::string const &pathname)
{
	struct MatchPathSeparator {
		bool operator()(char ch) const
		{
			return ch == '/';
		}
	};
	return std::string(std::find_if(pathname.rbegin(), pathname.rend(),
					MatchPathSeparator()).base(), pathname.end());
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

static std::string get_absolute_binary_path(const std::string &argv0)
{
	// On Linux we could also use readlink("/proc/self/exe", buf, bufsize) to get the absolute path

	std::size_t last_slash = argv0.find_last_of('/');

	if (last_slash == std::string::npos) {
		// either relative path or in PATH (PATH is ignored here)
		return pwd();
	}

	std::string base = argv0.substr(0, last_slash);

	if (base.length() > 0 && base[0] == '/') {
		// absolute path
		return base;
	}

#ifdef __PX4_WINDOWS
	// absolute path that starts with a drive
	return base;
#else
	// relative path
	return pwd() + "/" + base;
#endif
}

/** Run a command in the server that is running, see px4_daemon/client.h */
static int run_client(int argc, char **argv, size_t command_position)
{
	int instance = 0;

	if (argc >= 3 && strcmp(argv[1], "--instance") == 0) {
		instance = strtoul(argv[2], nullptr, 10);
		/* update argv so that "--instance <instance>" is not visible anymore */
		argc -= 2;

		for (int i = 1; i < argc; ++i) {
			argv[i] = argv[i + 2];
		}
	}

	PX4_DEBUG("instance: %i", instance);
	bool server_is_running = false;
	const int ret = Px4Instance::is_running(instance, &server_is_running);

	if (ret != PX4_OK) {
		PX4_ERR("PX4 client failed to get server status");
		return ret;
	}

	if (!server_is_running) {
		PX4_ERR("PX4 server not running");
		return PX4_ERROR;
	}

	/* Remove the path and prefix. */
	argv[0] += command_position;

	px4_daemon::Client client(instance);
	return client.process_args(argc, (const char **)argv);
}

/** @return false if the arguments are wrong */
static bool parse_arguments(int argc, char **argv, Px4Instance::Options &options, bool &is_daemon, bool &is_number_given)
{
	int myoptind = 1;
	int ch;
	const char *myoptarg = nullptr;

	while ((ch = px4_getopt(argc, argv, "hdt:s:i:w:", &myoptind, &myoptarg)) != EOF) {
		switch (ch) {
		case 'h':
			print_usage();
			exit(0);

		case 'd':
			is_daemon = true;
			break;

		case 't':
			options.test_data_path = myoptarg;
			break;

		case 's':
			options.commands_file = myoptarg;
			break;

		case 'i':
			options.number = strtoul(myoptarg, nullptr, 10);
			is_number_given = true;
			break;

		case 'w':
			options.working_directory = myoptarg;
			break;

		default:
			PX4_ERR("unrecognized flag");
			print_usage();
			return false;
		}
	}

	if (myoptind < argc) {
		std::string optional_arg = argv[myoptind];

		if (optional_arg.compare(0, 2, "__") != 0 || optional_arg.find(":=") == std::string::npos) {
			options.data_path = optional_arg;
		} // else: ROS argument (in the form __<name>:=<value>)
	}

	if (is_number_given) {
		PX4_INFO("instance: %i", options.number);
	}

	return true;
}

/** Without arguments px4 uses the folders that it was installed or built in */
static void add_default_folders(Px4Instance::Options &options, bool is_number_given)
{
	const bool commands_file_is_default = options.commands_file == Px4Instance::Options{}.commands_file;
	bool working_directory_default = false;

#if defined(PX4_INSTALL_PREFIX)

	// When installed as a .deb package, default to the baked-in install prefix.
	// Working directory defaults to XDG_DATA_HOME/px4/rootfs/<instance>.
	if (commands_file_is_default && options.data_path.empty() && options.working_directory.empty()
	    && dir_exists(PX4_INSTALL_PREFIX"/etc")
	   ) {
		options.data_path = PX4_INSTALL_PREFIX"/etc";

		const char *xdg_data_home = getenv("XDG_DATA_HOME");
		std::string state_base;

		if (xdg_data_home) {
			state_base = xdg_data_home;

		} else {
			const char *home = getenv("HOME");
			state_base = std::string(home ? home : "/tmp") + "/.local/share";
		}

		options.working_directory = state_base + "/px4/rootfs";
		working_directory_default = true;
	}

#endif // PX4_INSTALL_PREFIX

#if defined(PX4_BINARY_DIR)

	// options.data_path & options.working_directory: if no commands specified or in current working directory),
	//  rootfs, or working directory specified then default to build directory (if it still exists)
	if (commands_file_is_default && options.data_path.empty() && options.working_directory.empty()
	    && dir_exists(PX4_BINARY_DIR"/etc")
	   ) {
		options.data_path = PX4_BINARY_DIR"/etc";
		options.working_directory = PX4_BINARY_DIR"/rootfs";

		working_directory_default = true;
	}

#endif // PX4_BINARY_DIR

#if defined(PX4_SOURCE_DIR)

	// options.test_data_path: default to build source test_data directory (if it exists)
	if (options.test_data_path.empty() && dir_exists(PX4_SOURCE_DIR"/test_data")) {
		options.test_data_path = PX4_SOURCE_DIR"/test_data";
	}

#endif // PX4_SOURCE_DIR

	// if instance specified, but no working directory
	if (is_number_given && working_directory_default) {
		options.working_directory += "/" + std::to_string(options.number);
		PX4_INFO("working directory %s", options.working_directory.c_str());
	}
}

static void lock_memory()
{
#if (_POSIX_MEMLOCK > 0) && !defined(ENABLE_LOCKSTEP_SCHEDULER)

	// try to lock address space into RAM, to avoid page swap delay
// TODO: Check CAP_IPC_LOCK instead of euid
	if (geteuid() == 0) {   // root user
		if (mlockall(MCL_CURRENT | MCL_FUTURE)) {	// check if both works
			PX4_ERR("mlockall() failed! errno: %d (%s)", errno, strerror(errno));
			munlockall();	// avoid mlock limitation caused alloc failure in future

		} else {
			PX4_INFO("mlockall() enabled. PX4's virtual address space is locked into RAM.");
		}
	}

#endif // (_POSIX_MEMLOCK > 0) && !ENABLE_LOCKSTEP_SCHEDULER
}

#ifdef __PX4_SITL_MAIN_OVERRIDE
int SITL_MAIN(int argc, char **argv);

int SITL_MAIN(int argc, char **argv)
#else
int main(int argc, char **argv)
#endif
{
	Px4Instance::Options options;
	bool is_daemon = false;
	bool is_number_given = false;

	if (argc > 0) {
		/* The executed binary name could start with a path. Symlinks point to all commands that can be used as a client with a prefix. */
		const std::string prefix{PX4_SHELL_COMMAND_PREFIX};
		const std::string full_binary_name = argv[0];
		const std::string binary_name = file_basename(full_binary_name);

		if (binary_name.compare(0, prefix.length(), prefix) == 0) {
			return run_client(argc, argv, full_binary_name.length() - binary_name.length() + prefix.length());
		}

		options.binary_path = get_absolute_binary_path(full_binary_name);
	}

	lock_memory();

	if (!parse_arguments(argc, argv, options, is_daemon, is_number_given)) {
		return -1;
	}

	add_default_folders(options, is_number_given);

	if (getenv("PX4_OWN_SHELL") != nullptr) { // study: how long does /bin/sh take
		options.has_own_shell = true;
	}

	register_sig_handler();
	set_cpu_scaling();

#if defined(CONFIG_BOARD_EMBED)
	// A simulation program that wants to be PX4's clock tells where it is
	static SocketHost host;
	const char *const host_address = getenv("PX4_SIM_HOST");

	if (host_address != nullptr && !host.connect(host_address, [] { _exit_requested = true; })) {
		return PX4_ERROR;
	}

#endif // CONFIG_BOARD_EMBED

	{
		Px4Instance px4{options};
		const int ret = px4.start();

		if (ret != PX4_OK) {
			return ret > 0 ? PX4_ERROR : ret;
		}

#if defined(CONFIG_BOARD_EMBED)
		host.set_ready();
#endif // CONFIG_BOARD_EMBED

		// We now block here until we need to exit.
		if (is_daemon) {
			wait_to_exit();

		} else {
			px4_daemon::Pxh pxh;
			pxh.run_pxh();
		}
	}

	std::string cmd("shutdown");
	px4_daemon::Pxh::process_line(cmd, true);
	return PX4_OK;
}
