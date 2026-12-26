/**
 * PX4's command server (px4_daemon/server.cpp) and its client (client.cpp) alone, to find out why a client
 * sometimes waits for ever on macOS. The loops are those of PX4, and the result of shutdown() is looked at.
 *
 *     clients NUMBER_OF_CLIENTS [fix]
 */

#include <arpa/inet.h>
#include <atomic>
#include <cerrno>
#include <csignal>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fcntl.h>
#include <map>
#include <poll.h>
#include <pthread.h>
#include <spawn.h>
#include <string>
#include <sys/ioctl.h>
#include <sys/socket.h>
#include <sys/un.h>
#include <sys/wait.h>
#include <unistd.h>
#include <vector>

extern char **environ;

static std::string path;
static int listener;
static pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
static std::map<int, pthread_t> fd_to_thread;
static bool with_fix = false;

// What the server knows of each client, for the report
static int missed = 0;
static std::atomic<int> accepted{0}, closed{0}, cancelled{0}, shutdown_failed{0}, last_fd{-1}, last_shutdown{-2}, last_errno{0};

static void *handle_client(void *arg)
{
	FILE *out = static_cast<FILE *>(arg);
	const int fd = fileno(out);
	std::string cmd;

	while (true) {
		const size_t n = cmd.size();
		cmd.resize(n + 1024);
		const ssize_t n_read = read(fd, &cmd[n], cmd.size() - n);

		if (n_read <= 0) { break; }

		cmd.resize(n + static_cast<size_t>(n_read));

		if (!cmd.empty() && cmd.back() < 2) { break; }
	}

	const char buf[2] = {0, 0};
	(void)!fwrite(buf, sizeof buf, 1, out);
	fflush(out);

	pthread_mutex_lock(&mutex);

	if (!with_fix) { // as PX4 does it
		fd_to_thread.erase(fd);
		pthread_mutex_unlock(&mutex);
	}

	errno = 0;
	const int ret = shutdown(fd, SHUT_RDWR);
	const int error = errno;

	if (with_fix) { // first the end of the connection: once the thread is not in the list, the server may close it
		fd_to_thread.erase(fd);
		pthread_mutex_unlock(&mutex);
	}

	last_fd = fd; last_shutdown = ret; last_errno = error;

	if (ret != 0) {
		if (shutdown_failed++ < 5) { fprintf(stderr, "  shutdown(%d) after %d clients: %s\n", fd, accepted.load(), strerror(error)); }
	}

	return nullptr;
}

static void *server_main(void *)
{
	std::vector<pollfd> poll_fds{pollfd{listener, POLLIN, 0}};
	std::vector<FILE *> stdouts;

	while (true) {
		int n_ready = poll(poll_fds.data(), static_cast<nfds_t>(poll_fds.size()), with_fix && poll_fds.size() > 1 ? 100 : -1);
		pthread_mutex_lock(&mutex);

		if (poll_fds[0].revents & POLLIN) {
			--n_ready;
			const int client = accept(listener, nullptr, nullptr);

			if (client == -1) { fprintf(stderr, "  accept: %s\n", strerror(errno)); pthread_mutex_unlock(&mutex); return nullptr; }

			FILE *thread_stdout = fdopen(client, "w");
			setvbuf(thread_stdout, nullptr, _IOLBF, BUFSIZ);
			pthread_t *thread = &fd_to_thread[client];
			accepted++;

			if (pthread_create(thread, nullptr, handle_client, thread_stdout) != 0) { fprintf(stderr, "  no thread\n"); }

			pthread_detach(*thread);
			poll_fds.push_back(pollfd{client, POLLHUP, 0});
			stdouts.push_back(thread_stdout);
		}

		{
			for (size_t i = 1; (with_fix || n_ready > 0) && i < poll_fds.size();) {
				const bool has_finished = with_fix && n_ready == 0 && fd_to_thread.count(poll_fds[i].fd) == 0;
				missed += has_finished; // poll() did not tell it in 100 ms

				if (poll_fds[i].revents || has_finished) {
					--n_ready;
					auto thread = fd_to_thread.find(poll_fds[i].fd);

					if (thread != fd_to_thread.end()) {
						if (cancelled++ < 5) { fprintf(stderr, "  thread of %d is cancelled after %d clients, revents 0x%x\n", poll_fds[i].fd, accepted.load(), poll_fds[i].revents); }

						pthread_cancel(thread->second);
						fd_to_thread.erase(thread);
					}

					fclose(stdouts[i - 1]); closed++;
					stdouts.erase(stdouts.begin() + static_cast<long>(i) - 1);
					poll_fds.erase(poll_fds.begin() + static_cast<long>(i));

				} else {
					++i;
				}
			}
		}

		pthread_mutex_unlock(&mutex);
	}
}

static int client_fd = -1, client_bytes = 0;

static void client_hangs(int)
{
	int pending = -1;
	ioctl(client_fd, FIONREAD, &pending);
	char byte;
	const ssize_t peek = recv(client_fd, &byte, 1, MSG_PEEK | MSG_DONTWAIT);
	fprintf(stderr, "  CLIENT HANGS: has read %d bytes, %d are waiting, a new recv gives %zd (%s)\n", client_bytes, pending, peek, peek < 0 ? strerror(errno) : "fine");
	_exit(3);
}

static int run_client(const char *server)
{
	client_fd = socket(AF_UNIX, SOCK_STREAM, 0);
	sockaddr_un addr{};
	addr.sun_family = AF_UNIX;
	strncpy(addr.sun_path, server, sizeof(addr.sun_path) - 1);

	if (connect(client_fd, reinterpret_cast<sockaddr *>(&addr), sizeof(addr)) < 0) { perror("  connect"); return 2; }

	signal(SIGALRM, client_hangs);
	alarm(5);
	const char command[] = "param greater SYS_AUTOCONFIG 0"; // with its zero at the end
	(void)!write(client_fd, command, sizeof(command));
	char buffer[1024];
	ssize_t n;

	while ((n = read(client_fd, buffer, sizeof(buffer))) > 0) { client_bytes += static_cast<int>(n); }

	return client_bytes == 2 ? 0 : 1;
}

int main(int argc, char **argv)
{
	if (argc > 2 && !strcmp(argv[1], "client")) { return run_client(argv[2]); }

	const int number = argc > 1 ? atoi(argv[1]) : 1000;
	with_fix = argc > 2;
	signal(SIGPIPE, SIG_IGN);
	path = "/tmp/clients-" + std::to_string(getpid());
	unlink(path.c_str());
	listener = socket(AF_UNIX, SOCK_STREAM, 0);
	sockaddr_un addr{};
	addr.sun_family = AF_UNIX;
	strncpy(addr.sun_path, path.c_str(), sizeof(addr.sun_path) - 1);

	if (bind(listener, reinterpret_cast<sockaddr *>(&addr), sizeof(addr)) != 0 || listen(listener, 10) != 0) { perror("bind"); return 1; }

	pthread_t server;
	pthread_create(&server, nullptr, server_main, nullptr);
	int good = 0, hanging = 0, other = 0;

	for (int i = 0; i < number; i++) {
		pid_t pid;
		char *arguments[] = {argv[0], const_cast<char *>("client"), const_cast<char *>(path.c_str()), nullptr};
		posix_spawn(&pid, argv[0], nullptr, nullptr, arguments, environ);
		int status = 0;
		waitpid(pid, &status, 0);
		const int code = WIFEXITED(status) ? WEXITSTATUS(status) : 99;
		good += code == 0;
		other += code != 0 && code != 3;

		if (code == 3) {
			hanging++;
			fprintf(stderr, "  server: accepted %d, closed %d, cancelled %d; last thread: fd %d, shutdown gave %d (%s)\n", accepted.load(), closed.load(), cancelled.load(),
				last_fd.load(), last_shutdown.load(), last_errno.load() ? strerror(last_errno) : "no error");
		}
	}

	printf("%s: %d clients: %d good, %d hanging, %d with another end; shutdown() failed %d times, %d threads cancelled, %d ends that poll() missed\n", with_fix ? "repaired" : "as in PX4", number, good,
	       hanging, other, shutdown_failed.load(), cancelled.load(), missed);
	unlink(path.c_str());
	return hanging != 0;
}
