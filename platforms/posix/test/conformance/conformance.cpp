/****************************************************************************
 *
 *   Copyright (c) 2026 PX4 Development Team. All rights reserved.
 *
 *   Redistribution and use in source and binary forms, with or without
 *   modification, are permitted provided that the following conditions
 *   are met:
 *
 *   1. Redistributions of source code must retain the above copyright
 *      notice, this list of conditions and the following disclaimer.
 *   2. Redistributions in binary form must reproduce the above copyright
 *      notice, this list of conditions and the following disclaimer in
 *      the documentation and/or other materials provided with the
 *      distribution.
 *   3. Neither the name PX4 nor the names of its contributors may be
 *      used to endorse or promote products derived from this software
 *      without specific prior written permission.
 *
 *   THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS
 *   "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT
 *   LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS
 *   FOR A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE
 *   COPYRIGHT OWNER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT,
 *   INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING,
 *   BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS
 *   OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED
 *   AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT
 *   LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN
 *   ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE
 *   POSSIBILITY OF SUCH DAMAGE.
 *
 ****************************************************************************/

#include "conformance.h"
#include "known_limits.h"

#include <dirent.h>
#include <dlfcn.h>
#include <fcntl.h>
#include <poll.h>
#include <pthread.h>
#include <signal.h>
#include <string.h>
#include <sys/stat.h>

#include <atomic>
#include <cstdlib>
#include <filesystem>
#include <map>
#include <mutex>
#include <set>
#include <thread>

namespace conformance
{

namespace
{

std::map<std::string, ChildFunction> &children()
{
	static std::map<std::string, ChildFunction> functions;
	return functions;
}

std::string program_path;

// A test that takes longer is stuck: none needs more than a few seconds
constexpr int kStuckAfterSeconds = 60;

std::atomic<const testing::TestInfo *> running_test{nullptr};
std::atomic<int> running_for{0};

/** Ends the program when a test is stuck, so that the output names the test. */
void *watch(void *)
{
	while (true) {
		std::this_thread::sleep_for(std::chrono::seconds(1));
		const testing::TestInfo *test = running_test;

		if (test && ++running_for > kStuckAfterSeconds) {
			fprintf(stderr, "[  STUCK   ] %s.%s after %d s\n", test->test_suite_name(), test->name(), kStuckAfterSeconds);
			fflush(stderr);
			std::_Exit(EXIT_FAILURE);
		}
	}
}

class Listener : public testing::EmptyTestEventListener
{
	void OnTestStart(const testing::TestInfo &test) override
	{
		running_for = 0;
		running_test = &test;
	}

	void OnTestEnd(const testing::TestInfo &) override { running_test = nullptr; }
};

} // namespace

testing::AssertionResult Outcome::failed_with(std::initializer_list<int> expected) const
{
	std::string names;

	for (int value : expected) {
		if (result == -1 && error == value) {
			return testing::AssertionSuccess();
		}

		names += (names.empty() ? "" : " or ") + std::to_string(value) + " (" + strerror(value) + ")";
	}

	return testing::AssertionFailure() << "returned " << result << " with errno " << error << " (" << strerror(error)
	       << ") instead of failing with " << names << ": ";
}

#ifdef _WIN32

namespace
{

bool is_here(Where where)
{
#ifdef _MSC_VER
	constexpr bool microsoft_runtime = true;
#else
	constexpr bool microsoft_runtime = false;
#endif
	static const int wine = wine_version();

	switch (where) {
	case Where::MicrosoftRuntime: return microsoft_runtime;

	case Where::Wine: return wine != 0;

	case Where::Wine9: return wine == 9;

	case Where::Windows: break;
	}

	return true;
}

} // namespace

int wine_version()
{
	// Wine tells its version with a function that Windows does not have
	void *const library = dlopen("ntdll.dll", RTLD_LAZY);
	void *const symbol = library ? dlsym(library, "wine_get_version") : nullptr;
	return symbol ? atoi(reinterpret_cast<const char *(*)()>(symbol)()) : 0;
}

bool applies(const Limit &limit)
{
	static std::mutex mutex;
	static std::set<const char *> told;
	const std::lock_guard<std::mutex> lock(mutex);

	if (!is_here(limit.where)) {
		return false;
	}

	if (told.insert(limit.interfaces).second) {
		printf("[  LIMIT   ] %s: %s. %s.\n", limit.interfaces, limit.behaviour, limit.reason);
	}

	return true;
}

#else

int wine_version()
{
	return 0;
}

bool applies(const Limit &)
{
	return false;
}

#endif

TempFolder::TempFolder()
{
	static int count;
	_folder = (std::filesystem::current_path() / ("conformance-" + std::to_string(getpid()) + "-"
			+ std::to_string(count++))).generic_u8string();
	std::filesystem::create_directory(std::filesystem::u8path(_folder));
}

/** std::filesystem::remove_all() of GCC 16 does not end on Windows if a link in the folder leads nowhere. */
static void remove_tree(const std::string &name)
{
	struct stat status {};

	if (lstat(name.c_str(), &status) == 0 && !S_ISDIR(status.st_mode)) {
		unlink(name.c_str());
		return;
	}

	if (DIR *const directory = opendir(name.c_str())) {
		while (const dirent *const entry = readdir(directory)) {
			if (strcmp(entry->d_name, ".") != 0 && strcmp(entry->d_name, "..") != 0) {
				remove_tree(name + "/" + entry->d_name);
			}
		}

		closedir(directory);
	}

	rmdir(name.c_str());
}

TempFolder::~TempFolder() { remove_tree(_folder); }

Child::Child(const char *name, ChildFunction function)
{
	children()[name] = function;
}

const std::string &program()
{
	return program_path;
}

size_t fill(int fd)
{
	EXPECT_EQ(fcntl(fd, F_SETFL, fcntl(fd, F_GETFL) | O_NONBLOCK), 0);
	size_t total = 0, before;
	pollfd entry{fd, POLLOUT, 0};

	do {
		before = total;

		for (size_t size : {size_t(4096), size_t(1)}) {
			const std::string block(size, 'x');
			ssize_t length;

			while ((length = write(fd, block.data(), block.size())) > 0) {
				total += length;
			}

			EXPECT_TRUE(errno == EAGAIN || errno == EWOULDBLOCK) << strerror(errno);
		}

		// A connection has room again after a moment, when the other side has taken data over
	} while (total > before && poll(&entry, 1, 10) == 1);

	return total;
}

} // namespace conformance

#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#include <dbghelp.h>

static LONG CALLBACK on_bad_handle(EXCEPTION_POINTERS *exception)
{
	if (exception->ExceptionRecord->ExceptionCode != 0xC0000008) { return EXCEPTION_CONTINUE_SEARCH; }

	void *frames[40];
	const USHORT count = CaptureStackBackTrace(0, 40, frames, nullptr);
	const HANDLE process = GetCurrentProcess();
	SymSetOptions(SYMOPT_LOAD_LINES | SYMOPT_UNDNAME);
	SymInitialize(process, nullptr, TRUE);

	for (USHORT i = 0; i < count; i++) {
		alignas(SYMBOL_INFO) static char room[sizeof(SYMBOL_INFO) + 512];
		memset(room, 0, sizeof(room));
		SYMBOL_INFO *const symbol = reinterpret_cast<SYMBOL_INFO *>(room);
		symbol->SizeOfStruct = sizeof(SYMBOL_INFO);
		symbol->MaxNameLen = 500;
		DWORD64 offset = 0;
		DWORD column = 0;
		IMAGEHLP_LINE64 line{};
		line.SizeOfStruct = sizeof(line);
		const DWORD64 address = reinterpret_cast<DWORD64>(frames[i]);
		const bool has_name = SymFromAddr(process, address, &offset, symbol);
		const bool has_line = SymGetLineFromAddr64(process, address, &column, &line);
		static char text[1500];
		wsprintfA(text, "BAD HANDLE frame %d: %.400s %.300s:%u%c", static_cast<int>(i), has_name ? symbol->Name : "?", has_line ? line.FileName : "", has_line ? line.LineNumber : 0, 10);
		DWORD written;
		WriteFile(GetStdHandle(STD_ERROR_HANDLE), text, static_cast<DWORD>(lstrlenA(text)), &written, nullptr);
	}

	TerminateProcess(process, 0xC0000008);
	return EXCEPTION_CONTINUE_SEARCH;
}

/** SetProcessMitigationPolicy(ProcessStrictHandleCheckPolicy) */
static void check_handles()
{
	using Set = BOOL(WINAPI *)(int, void *, size_t);
	const Set set = reinterpret_cast<Set>(reinterpret_cast<void *>(GetProcAddress(GetModuleHandleW(L"kernel32.dll"), "SetProcessMitigationPolicy")));
	DWORD flags = 3;
	AddVectoredExceptionHandler(1, on_bad_handle);

	if (!set || !set(3, &flags, sizeof(flags))) { printf("STRICT HANDLES NOT AVAILABLE %lu%c", GetLastError(), 10); }
}
#else
static void check_handles() {}
#endif

int main(int argc, char **argv)
{
	check_handles();
	conformance::program_path = std::filesystem::absolute(std::filesystem::u8path(argv[0])).generic_u8string();

	if (argc > 2 && strcmp(argv[1], "--child") == 0) {
		return conformance::children().at(argv[2])(std::vector<std::string>(argv + 3, argv + argc));
	}

	testing::InitGoogleTest(&argc, argv);
	testing::UnitTest::GetInstance()->listeners().Append(new conformance::Listener);

	// Signals for the process belong to the tests. A new thread starts with the mask of its creator, but a std::thread
	// is not one of pthread_create() with every compiler
	sigset_t all, saved;
	sigfillset(&all);
	pthread_sigmask(SIG_SETMASK, &all, &saved);
	pthread_t watcher;
	pthread_create(&watcher, nullptr, conformance::watch, nullptr);
	pthread_detach(watcher);
	pthread_sigmask(SIG_SETMASK, &saved, nullptr);

	return RUN_ALL_TESTS();
}
