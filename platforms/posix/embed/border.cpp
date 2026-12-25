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
 * @file border.cpp
 *
 * C library functions that act on the whole process, for PX4 inside another
 * program. Everything linked into the library uses the versions in this file,
 * the program and its other libraries keep the original ones: none of the
 * names is exported.
 *
 *  - relative paths start at the vehicle's folder, not at the working folder
 *  - output goes to the log function of the program
 *  - exit() and abort() end PX4, not the program
 *  - PX4 sees its own environment, random numbers and signal handlers
 *  - all threads and all memory are known, so that nothing stays behind
 */

#include "border.h"

#include <algorithm>
#include <atomic>
#include <chrono>
#include <mutex>

#include <ctype.h>
#include <dirent.h>
#include <dlfcn.h>
#include <errno.h>
#include <fcntl.h>
#include <fenv.h>
#include <setjmp.h>
#include <signal.h>
#include <stdarg.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/stat.h>
#include <termios.h>
#include <time.h>
#include <unistd.h>

#if defined(__APPLE__)
#include <sys/mount.h>
#else
#include <sys/statfs.h>
#endif

namespace
{

border::Settings settings{};
int work_dir{AT_FDCWD};
int log_file{-1}; ///< if the program has no log function

/** The function of the C library, or of a sanitizer in front of it */
template<typename Function>
Function original(Function, const char *name)
{
	return reinterpret_cast<Function>(dlsym(RTLD_DEFAULT, name));
}

} // namespace

/*
 * Memory. Much of PX4's is freed only by the end of the process, so the library keeps a list of what it allocates and
 * frees the rest when it is unloaded. macOS never unloads it. Sanitizers get to see the original allocations.
 */

#if defined(__linux__) && !defined(__SANITIZE_ADDRESS__) && !defined(__SANITIZE_THREAD__)
#define BORDER_FREES_MEMORY
#endif

#if defined(BORDER_FREES_MEMORY)

namespace
{

struct alignas(16) Block {
	Block *previous;
	Block *next;
	uint64_t mark; ///< tells our blocks from those that the C library has allocated
};

constexpr uint64_t block_mark = 0x5058345f454d4244;

std::mutex blocks_mutex;
Block blocks{&blocks, &blocks, 0};
bool free_all_blocks{false};

void *add_block(Block *block)
{
	if (block == nullptr) {
		return nullptr;
	}

	const std::lock_guard<std::mutex> lock{blocks_mutex};
	block->mark = block_mark;
	block->previous = &blocks;
	block->next = blocks.next;
	block->next->previous = block;
	blocks.next = block;
	return block + 1;
}

/** @return null if the memory is not ours */
Block *remove_block(void *memory)
{
	Block *block = static_cast<Block *>(memory) - 1;

	if (block->mark != block_mark) {
		return nullptr;
	}

	const std::lock_guard<std::mutex> lock{blocks_mutex};
	block->mark = 0;
	block->previous->next = block->next;
	block->next->previous = block->previous;
	return block;
}

} // namespace

extern "C" void *malloc(size_t size)
{
	static const auto original_malloc = original(&malloc, "malloc");
	return (size > SIZE_MAX - sizeof(Block)) ? nullptr : add_block(static_cast<Block *>(original_malloc(size + sizeof(Block))));
}

extern "C" void free(void *memory)
{
	static const auto original_free = original(&free, "free");

	if (memory != nullptr) {
		Block *block = remove_block(memory);
		original_free(block ? block : memory);
	}
}

extern "C" void *calloc(size_t count, size_t size)
{
	if (size != 0 && count > SIZE_MAX / size) {
		return nullptr;
	}

	void *memory = malloc(count * size);
	return memory ? memset(memory, 0, count * size) : nullptr;
}

extern "C" void *realloc(void *memory, size_t size)
{
	static const auto original_realloc = original(&realloc, "realloc");

	if (memory == nullptr) {
		return malloc(size);
	}

	Block *block = remove_block(memory);

	if (block == nullptr) {
		return original_realloc(memory, size);
	}

	Block *moved = static_cast<Block *>(original_realloc(block, size + sizeof(Block)));
	void *result = add_block(moved ? moved : block);
	return moved ? result : nullptr;
}

extern "C" char *strdup(const char *text)
{
	const size_t size = strlen(text) + 1;
	void *copy = malloc(size);
	return copy ? static_cast<char *>(memcpy(copy, text, size)) : nullptr;
}

/** Runs after the destructors of all static objects */
__attribute__((destructor(101))) static void free_blocks()
{
	while (free_all_blocks && blocks.next != &blocks) {
		free(blocks.next + 1);
	}
}

#endif // BORDER_FREES_MEMORY

/*
 * Files
 */

extern "C" int open(const char *path, int flags, ...)
{
	mode_t mode = 0;

	if (flags & O_CREAT) {
		va_list args;
		va_start(args, flags);
		mode = static_cast<mode_t>(va_arg(args, int));
		va_end(args);
	}

	return openat(work_dir, path, flags | O_CLOEXEC, mode);
}

extern "C" FILE *fopen(const char *path, const char *mode)
{
	int flags = strchr(mode, '+') ? O_RDWR : (mode[0] == 'r' ? O_RDONLY : O_WRONLY);
	flags |= (mode[0] == 'w') ? (O_CREAT | O_TRUNC) : ((mode[0] == 'a') ? (O_CREAT | O_APPEND) : 0);

	const int fd = open(path, flags, 0666);

	if (fd < 0) {
		return nullptr;
	}

	FILE *file = fdopen(fd, mode);

	if (file == nullptr) {
		::close(fd);
	}

	return file;
}

extern "C" DIR *opendir(const char *path)
{
	const int fd = open(path, O_RDONLY | O_DIRECTORY);

	if (fd < 0) {
		return nullptr;
	}

	DIR *dir = fdopendir(fd);

	if (dir == nullptr) {
		::close(fd);
	}

	return dir;
}

extern "C" int statfs(const char *path, struct statfs *info)
{
	const int fd = open(path, O_RDONLY);

	if (fd < 0) {
		return -1;
	}

	const int ret = fstatfs(fd, info);
	::close(fd);
	return ret;
}

extern "C" int remove(const char *path)
{
	if (unlinkat(work_dir, path, 0) == 0) {
		return 0;
	}

	return (errno == EISDIR || errno == EPERM) ? unlinkat(work_dir, path, AT_REMOVEDIR) : -1;
}

extern "C" int truncate(const char *path, off_t size)
{
	const int fd = open(path, O_WRONLY);

	if (fd < 0) {
		return -1;
	}

	const int ret = ftruncate(fd, size);
	::close(fd);
	return ret;
}

extern "C" int stat(const char *path, struct stat *info) { return fstatat(work_dir, path, info, 0); }
extern "C" int lstat(const char *path, struct stat *info) { return fstatat(work_dir, path, info, AT_SYMLINK_NOFOLLOW); }
extern "C" int access(const char *path, int mode) { return faccessat(work_dir, path, mode, 0); }
extern "C" int mkdir(const char *path, mode_t mode) { return mkdirat(work_dir, path, mode); }
extern "C" int rmdir(const char *path) { return unlinkat(work_dir, path, AT_REMOVEDIR); }
extern "C" int unlink(const char *path) { return unlinkat(work_dir, path, 0); }
extern "C" int rename(const char *from, const char *to) { return renameat(work_dir, from, work_dir, to); }
extern "C" char *getcwd(char *buffer, size_t size)
{
	if (settings.work_dir.size() >= size) {
		errno = ERANGE;
		return nullptr;
	}

	return strcpy(buffer, settings.work_dir.c_str());
}

extern "C" int symlink(const char *target, const char *path) { return symlinkat(target, work_dir, path); }

/*
 * Descriptors do not reach the child processes of the program
 */

extern "C" int socket(int domain, int type, int protocol)
{
	static const auto original_socket = original(&socket, "socket");
	const int fd = original_socket(domain, type, protocol);

	if (fd >= 0) {
		fcntl(fd, F_SETFD, FD_CLOEXEC);
	}

	return fd;
}

/*
 * Output
 */

FILE *stdout{nullptr};
FILE *stderr{nullptr};

namespace
{

/** One of the two output streams */
struct Output {
	FILE *file{nullptr};
	std::string line{}; ///< the beginning of a line whose end is not there yet
	bool in_escape{false};
	std::atomic<int> redirected_to{-1}; ///< a MAVLink console shows the output instead of the log
	int backup{-1}; ///< what the console gets when it asks for a copy of the original descriptor
};

Output outputs[2] {};

ssize_t write_output(void *cookie, const char *data, size_t size)
{
	Output &output = *static_cast<Output *>(cookie);
	const int fd = output.redirected_to.load();

	if (fd >= 0) {
		return ::write(fd, data, size);
	}

	for (size_t i = 0; i < size; i++) {
		if (output.in_escape) {
			output.in_escape = !isalpha(data[i]);

		} else if (data[i] == '\033') {
			output.in_escape = true; // colors are for terminals

		} else if (data[i] != '\n') {
			output.line += data[i];

		} else {
			border::log(output.line.c_str());
			output.line.clear();
		}
	}

	return static_cast<ssize_t>(size);
}

FILE *open_output(Output &output)
{
#if defined(__APPLE__)
	output.file = funopen(&output, nullptr, [](void *cookie, const char *data, int size) {
		return static_cast<int>(write_output(cookie, data, static_cast<size_t>(size)));
	}, nullptr, nullptr);
#else
	cookie_io_functions_t functions {};
	functions.write = write_output;
	output.file = fopencookie(&output, "w", functions);
#endif

	if (output.file != nullptr) {
		setvbuf(output.file, nullptr, _IOLBF, BUFSIZ);
	}

	return output.file;
}

Output *find_output(int fd)
{
	return (fd == STDOUT_FILENO || fd == STDERR_FILENO) ? &outputs[fd - STDOUT_FILENO] : nullptr;
}

} // namespace

extern "C" int vprintf(const char *format, va_list args) { return vfprintf(stdout, format, args); }

extern "C" int printf(const char *format, ...)
{
	va_list args;
	va_start(args, format);
	const int ret = vfprintf(stdout, format, args);
	va_end(args);
	return ret;
}

extern "C" int __printf_chk(int, const char *format, ...)
{
	va_list args;
	va_start(args, format);
	const int ret = vfprintf(stdout, format, args);
	va_end(args);
	return ret;
}

extern "C" int puts(const char *text) { return fprintf(stdout, "%s\n", text); }
extern "C" int putchar(int c) { return fputc(c, stdout); }
extern "C" void perror(const char *text) { fprintf(stderr, "%s: %s\n", text, strerror(errno)); }

extern "C" int isatty(int fd)
{
	termios settings_unused;
	return (find_output(fd) == nullptr) && (tcgetattr(fd, &settings_unused) == 0);
}

// The MAVLink console swaps the descriptors 1 and 2 of the process for a pipe and back

extern "C" int dup(int fd)
{
	Output *output = find_output(fd);

	if (output != nullptr) {
		output->backup = open("/dev/null", O_WRONLY);
		return output->backup;
	}

	return fcntl(fd, F_DUPFD_CLOEXEC, 0);
}

extern "C" int dup2(int fd, int target)
{
	Output *output = find_output(target);

	if (output == nullptr) {
		errno = EBADF;
		return -1;
	}

	const int previous = output->redirected_to.exchange((fd == output->backup) ? -1 : fcntl(fd, F_DUPFD_CLOEXEC, 0));

	if (previous >= 0) {
		::close(previous);
	}

	return target;
}

/*
 * The process
 */

extern "C" char *getenv(const char *name)
{
	const size_t length = strlen(name);

	for (std::string &variable : settings.environment) {
		if (variable.compare(0, length, name) == 0 && variable[length] == '=') {
			return &variable[length + 1];
		}
	}

	return nullptr;
}

extern "C" int clock_settime(clockid_t, const struct timespec *)
{
	errno = EPERM;
	return -1;
}

namespace
{
std::mutex random_mutex;
unsigned random_state[31] {};
unsigned random_position{0};
} // namespace

// Same numbers as in the px4 executable: additive feedback generator of glibc
extern "C" void srand(unsigned seed)
{
	const std::lock_guard<std::mutex> lock{random_mutex};
	int64_t word = (seed == 0) ? 1 : seed;

	for (unsigned &state : random_state) {
		state = static_cast<unsigned>(word);
		word = (16807 * static_cast<int64_t>(static_cast<int32_t>(word))) % 2147483647;
		word += (word < 0) ? 2147483647 : 0;
	}

	random_position = 3;

	for (int i = 0; i < 310; i++) {
		random_state[random_position] += random_state[(random_position + 28) % 31];
		random_position = (random_position + 1) % 31;
	}
}

extern "C" int rand()
{
	const std::lock_guard<std::mutex> lock{random_mutex};
	random_state[random_position] += random_state[(random_position + 28) % 31];
	const unsigned value = random_state[random_position] >> 1;
	random_position = (random_position + 1) % 31;
	return static_cast<int>(value);
}

/*
 * Sleeping in wall time, which PX4 does until simulated time starts.
 * In px4 a signal ends such a sleep.
 */

namespace
{
std::atomic<unsigned> wakeups{0};
} // namespace

// In slices, not with a std::condition_variable: with libstdc++ 11 a thread that is cancelled in there ends in std::terminate()
extern "C" int usleep(useconds_t duration)
{
	using Clock = std::chrono::steady_clock;
	static constexpr std::chrono::nanoseconds longest_slice = std::chrono::milliseconds(10);
	const Clock::time_point end = Clock::now() + std::chrono::microseconds(duration);
	const unsigned before = wakeups.load();

	while (wakeups.load() == before && Clock::now() < end) {
		const std::chrono::nanoseconds slice = std::min<std::chrono::nanoseconds>(end - Clock::now(), longest_slice);
		const struct timespec time {0, static_cast<long>(std::max<int64_t>(slice.count(), 0))};
		nanosleep(&time, nullptr);
	}

	return 0;
}

extern "C" unsigned sleep(unsigned duration)
{
	usleep(duration * 1000000);
	return 0;
}

extern "C" void (*signal(int, void (*)(int)))(int) { return SIG_DFL; }

extern "C" int pthread_kill(pthread_t, int)
{
	border::wake_sleepers();
	return 0;
}

/*
 * Threads
 */

namespace
{

struct Thread {
	pthread_t id{};
	void *(*entry)(void *) {nullptr};
	void *argument{nullptr};
	jmp_buf start{}; ///< exit() and abort() go back to here
	std::atomic<bool> ended{false};
	bool detached{false};
};

std::mutex threads_mutex;
std::vector<Thread *> threads;

void thread_ended(void *thread)
{
	static_cast<Thread *>(thread)->ended.store(true);
}

void *call_entry(Thread &thread)
{
	if (_setjmp(thread.start) == 0) {
		return thread.entry(thread.argument);
	}

	return nullptr; // after exit() or abort()
}

void *run_thread(void *argument)
{
	Thread *thread = static_cast<Thread *>(argument);
	void *result = nullptr;

	// PX4 expects the default rounding and no floating point traps, whatever the program uses
	fesetenv(FE_DFL_ENV);

	pthread_cleanup_push(thread_ended, thread);
	result = call_entry(*thread);
	pthread_cleanup_pop(1);
	return result;
}

int original_join(pthread_t id, void **result)
{
	static const auto join = original(&pthread_join, "pthread_join");
	return join(id, result);
}

Thread *find_thread(pthread_t id)
{
	for (Thread *thread : threads) {
		if (pthread_equal(thread->id, id)) {
			return thread;
		}
	}

	return nullptr;
}

/** Threads that nobody waits for: free what is left of them */
void join_detached_threads()
{
	for (size_t i = 0; i < threads.size();) {
		if (threads[i]->detached && threads[i]->ended.load()) {
			original_join(threads[i]->id, nullptr);
			delete threads[i];
			threads.erase(threads.begin() + i);

		} else {
			i++;
		}
	}
}

} // namespace

extern "C" int pthread_create(pthread_t *id, const pthread_attr_t *attr, void *(*entry)(void *), void *argument)
{
	static const auto create = original(&pthread_create, "pthread_create");

	Thread *thread = new Thread{};
	thread->entry = entry;
	thread->argument = argument;

	const std::lock_guard<std::mutex> lock{threads_mutex};
	join_detached_threads();

	// Signals are for the threads of the program. This also turns SIGPIPE into EPIPE.
	sigset_t blocked;
	sigset_t previous;
	sigfillset(&blocked);

	for (int crash : {SIGSEGV, SIGBUS, SIGFPE, SIGILL, SIGABRT, SIGTRAP}) {
		sigdelset(&blocked, crash);
	}

	pthread_sigmask(SIG_SETMASK, &blocked, &previous);
	const int ret = create(&thread->id, attr, run_thread, thread);
	pthread_sigmask(SIG_SETMASK, &previous, nullptr);

	if (ret != 0) {
		delete thread;
		return ret;
	}

	*id = thread->id;
	threads.push_back(thread);
	return 0;
}

extern "C" int pthread_join(pthread_t id, void **result)
{
	const int ret = original_join(id, result);

	if (ret == 0) {
		const std::lock_guard<std::mutex> lock{threads_mutex};

		for (size_t i = 0; i < threads.size(); i++) {
			if (pthread_equal(threads[i]->id, id)) {
				delete threads[i];
				threads.erase(threads.begin() + i);
				break;
			}
		}
	}

	return ret;
}

/** Returns when the thread has left PX4's code. ModuleBase deletes the module of a cancelled thread right afterwards. */
extern "C" int pthread_cancel(pthread_t id)
{
	static const auto cancel = original(&pthread_cancel, "pthread_cancel");
	static constexpr int limit_ms = 2000; // it may wait for a lock that the caller holds

	for (int waited_ms = 0; waited_ms < limit_ms; waited_ms++) {
		{
			const std::lock_guard<std::mutex> lock{threads_mutex};
			const Thread *thread = find_thread(id);

			if (thread == nullptr) {
				return ESRCH;
			}

			if (thread->ended.load()) {
				return 0;
			}

			if (waited_ms == 0) {
				cancel(id);
			}
		}

		usleep(1000);
	}

	return 0;
}

extern "C" int pthread_detach(pthread_t id)
{
	const std::lock_guard<std::mutex> lock{threads_mutex};
	Thread *thread = find_thread(id);

	if (thread == nullptr) {
		return ESRCH;
	}

	thread->detached = true;
	return 0;
}

namespace
{

/**
 * PX4 ends, the program goes on. The thread returns to its start without unwinding the stack: the callers of exit() are
 * compiled for a function that never comes back, and the C++ runtime would call abort().
 */
[[noreturn]] void end_px4(const char *reason)
{
	border::log(reason);

	if (settings.ended) {
		settings.ended();
	}

	std::unique_lock<std::mutex> lock{threads_mutex};
	Thread *thread = find_thread(pthread_self());
	lock.unlock();

	if (thread == nullptr) {
		original(&abort, "abort")(); // a thread of the program
	}

	_longjmp(thread->start, 1);
}

} // namespace

extern "C" void exit(int) { end_px4("PX4 has ended"); }

/** Also the end of an uncaught exception, whose text the C++ runtime has written to the log */
extern "C" void abort() { end_px4("PX4 has aborted"); }

namespace border
{

int open(const Settings &new_settings)
{
	settings = new_settings;
	work_dir = openat(AT_FDCWD, settings.work_dir.c_str(), O_RDONLY | O_DIRECTORY | O_CLOEXEC);

	if (work_dir < 0) {
		return errno;
	}

	if (settings.log == nullptr) {
		log_file = ::open("px4.log", O_WRONLY | O_CREAT | O_TRUNC | O_APPEND, 0666);
	}

	stdout = open_output(outputs[0]);
	stderr = open_output(outputs[1]);
	srand(1);
	return (stdout == nullptr || stderr == nullptr) ? ENOMEM : 0;
}

void close()
{
	for (Output &output : outputs) {
		if (output.file != nullptr) {
			fclose(output.file);
			output.file = nullptr;
		}
	}

	stdout = nullptr;
	stderr = nullptr;

	if (work_dir >= 0) {
		::close(work_dir);
		work_dir = AT_FDCWD;
	}

	if (log_file >= 0) {
		::close(log_file);
		log_file = -1;
	}

#if defined(BORDER_FREES_MEMORY)
	free_all_blocks = true;
#endif // BORDER_FREES_MEMORY
}

void wake_sleepers()
{
	wakeups++;
}

int running_threads(const char *without)
{
	const std::lock_guard<std::mutex> lock{threads_mutex};
	int count = 0;

	for (const Thread *thread : threads) {
		if (!thread->ended.load() && !pthread_equal(thread->id, pthread_self())) {
			char name[16] {};
			pthread_getname_np(thread->id, name, sizeof(name));
			count += without == nullptr || strncmp(name, without, strlen(without)) != 0;
		}
	}

	return count;
}

std::string running_thread_names()
{
	const std::lock_guard<std::mutex> lock{threads_mutex};
	std::string names;

	for (const Thread *thread : threads) {
		if (!thread->ended.load()) {
			char name[16] {};
			pthread_getname_np(thread->id, name, sizeof(name));
			names += names.empty() ? name : (std::string{", "} + name);
		}
	}

	return names;
}

void join_threads(const pthread_t *except)
{
	std::vector<Thread *> ending;
	{
		const std::lock_guard<std::mutex> lock{threads_mutex};

		for (size_t i = 0; i < threads.size();) {
			if (except != nullptr && pthread_equal(threads[i]->id, *except)) {
				i++;

			} else {
				ending.push_back(threads[i]);
				threads.erase(threads.begin() + i);
			}
		}
	}

	for (Thread *thread : ending) {
		original_join(thread->id, nullptr);
		delete thread;
	}
}

void log(const char *line)
{
	if (settings.log) {
		settings.log(settings.log_user, line);

	} else if (log_file >= 0) {
		dprintf(log_file, "%s\n", line);
	}
}

} // namespace border
