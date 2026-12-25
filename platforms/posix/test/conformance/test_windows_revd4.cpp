// Probes of the review rev-d: reading from the serial port of a runner, whose UART can send to itself
#include "files.h"
#include "processes.h"

#include <fcntl.h>
#include <poll.h>
#include <signal.h>
#include <string.h>
#include <sys/ioctl.h>
#include <termios.h>

#include <algorithm>
#include <atomic>
#include <thread>

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#include <winioctl.h>

using namespace conformance;

namespace
{

const int unbuffered = setvbuf(stdout, nullptr, _IONBF, 0);
constexpr DWORD kSetModemControl = CTL_CODE(FILE_DEVICE_SERIAL_PORT, 38, METHOD_BUFFERED, FILE_ANY_ACCESS); // <ntddser.h>
constexpr DWORD kGetModemControl = CTL_CODE(FILE_DEVICE_SERIAL_PORT, 37, METHOD_BUFFERED, FILE_ANY_ACCESS);

std::string first_port()
{
	for (int number = 1; number < 10; number++) {
		const std::string name = "COM" + std::to_string(number);

		if (access(name.c_str(), F_OK) == 0) { return name; }
	}

	return "";
}

} // namespace

TEST(RevDLoop, DISABLED_TheUartCanSendToItself) // the request to set the loop bit never ends on the runners
{
	const std::string name = first_port();

	if (name.empty()) { GTEST_SKIP(); }

	const HANDLE port = CreateFileA(("\\\\.\\" + name).c_str(), GENERIC_READ | GENERIC_WRITE, 0, nullptr, OPEN_EXISTING, FILE_FLAG_OVERLAPPED, nullptr);
	ASSERT_NE(port, INVALID_HANDLE_VALUE) << GetLastError();
	DCB settings{};
	settings.DCBlength = sizeof(settings);
	GetCommState(port, &settings);
	settings.BaudRate = 115200;
	settings.ByteSize = 8;
	settings.Parity = NOPARITY;
	settings.fOutxCtsFlow = settings.fOutxDsrFlow = FALSE;
	settings.fDtrControl = DTR_CONTROL_ENABLE;
	settings.fRtsControl = RTS_CONTROL_ENABLE;
	SetCommState(port, &settings);
	COMMTIMEOUTS timeouts{MAXDWORD, 0, 0, 0, 0};
	SetCommTimeouts(port, &timeouts);
	SetCommMask(port, EV_RXCHAR);
	ULONG control = 0;
	DWORD size = 0;
	const HANDLE event = CreateEventW(nullptr, TRUE, FALSE, nullptr);
	const auto control_port = [&](DWORD code, ULONG *in, ULONG *out) {
		OVERLAPPED operation{};
		operation.hEvent = event;
		const BOOL done = DeviceIoControl(port, code, in, in ? sizeof(*in) : 0, out, out ? sizeof(*out) : 0, nullptr, &operation);
		return done || (GetLastError() == ERROR_IO_PENDING && GetOverlappedResult(port, &operation, &size, TRUE));
	};
	const BOOL read_before = control_port(kGetModemControl, nullptr, &control);
	printf("PROBE %s: modem control register %#lx (%d)\n", name.c_str(), control, read_before);
	ULONG loop = 0x1b; // DTR, RTS, OUT2 and LOOP
	const BOOL set = control_port(kSetModemControl, &loop, nullptr);
	const DWORD error = set ? 0 : GetLastError();
	control_port(kGetModemControl, nullptr, &control);
	OVERLAPPED waiting{};
	waiting.hEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
	DWORD mask = 0;
	const BOOL at_once = WaitCommEvent(port, &mask, &waiting);
	const DWORD wait_error = at_once ? 0 : GetLastError();
	OVERLAPPED writing{};
	writing.hEvent = event;
	WriteFile(port, "hello loop", 10, nullptr, &writing);
	const BOOL written = GetOverlappedResult(port, &writing, &size, TRUE);
	const DWORD waited = WaitForSingleObject(waiting.hEvent, 1000);
	Sleep(50);
	DWORD errors = 0;
	COMSTAT status{};
	ClearCommError(port, &errors, &status);
	printf("PROBE loop set %d (error %lu), register %#lx; written %d %lu; WaitCommEvent %d (%lu), then %s with mask %#lx; %lu bytes wait, errors %#lx\n",
	       set, error, control, written, size, at_once, wait_error, waited == WAIT_OBJECT_0 ? "signalled" : "silent", mask, status.cbInQue, errors);
	CancelIoEx(port, &waiting);
	GetOverlappedResult(port, &waiting, &size, TRUE);
	CloseHandle(waiting.hEvent);
	CloseHandle(event);
	CloseHandle(port);
}

/** A thread that reads or polls while another one closes the port. */
CHILD(closes_a_port_in_use)
{
	for (int way = 0; way < 2; way++) {
		errno = 0;
		const Stopwatch opening;
		int fd = open(args.at(0).c_str(), O_RDWR | O_NOCTTY);
		const int first_error = fd < 0 ? errno : 0;
		int attempts = 1;

		while (fd < 0 && opening.seconds() < 3) {
			usleep(1000);
			attempts++;
			fd = open(args.at(0).c_str(), O_RDWR | O_NOCTTY);
		}

		printf("open() gives %d after %d attempts and %.1f ms, the first error is %s\n", fd, attempts, opening.ms(), strerror(first_error));
		std::atomic<bool> ended{false};
		ssize_t result = -2;
		int error = 0;
		std::thread reader([&] {
			char data[8];
			pollfd entry{fd, POLLIN, 0};
			result = way ? poll(&entry, 1, -1) : read(fd, data, sizeof(data));
			error = way ? entry.revents : errno;
			ended = true;
		});
		usleep(200000);
		const Stopwatch time;
		close(fd);
		const double closed = time.ms();

		while (!ended && time.seconds() < 3) { usleep(1000); }

		printf("%s: close() took %.0f ms, the other thread %s after %.0f ms with %zd and %d\n", way ? "poll()" : "read()", closed, ended ? "is back" : "HANGS", time.ms(), result, error);

		if (!ended) { _exit(1); }

		reader.join();
	}

	int fd = -1;

	for (int i = 0; i < 5; i++) { // without another thread
		errno = 0;
		fd = open(args.at(0).c_str(), O_RDWR | O_NOCTTY);
		printf("open() after a close() in the same thread: %d (%s)\n", fd, strerror(errno));

		if (i < 4) { close(fd); }
	}

	pollfd entry{fd, POLLIN, 0};
	Stopwatch time;
	const int ready = poll(&entry, 1, 100);
	printf("poll() with 100 ms: %d after %.1f ms\n", ready, time.ms());
	time = Stopwatch();

	for (int i = 0; i < 1000; i++) { poll(&entry, 1, 0); }

	printf("poll() without a time %.1f us\n", time.ms());
	char data[64];
	memset(data, '.', sizeof(data));
	time = Stopwatch();

	for (int i = 0; i < 100; i++) { (void)!write(fd, data, 50); }

	printf("100 writes of 50 bytes %.1f us each\n", time.ms() * 10);
	close(fd);
	return 0;
}

TEST(RevDLoop, ClosingAPortInUse)
{
	const std::string name = first_port();

	if (name.empty()) { GTEST_SKIP(); }

	PipedChild child("closes_a_port_in_use", {name});
	std::string text;
	pollfd entry{child.from_child, POLLIN, 0};
	const Stopwatch time;
	bool ended = false;

	while (!ended && time.seconds() < 15) {
		if (poll(&entry, 1, 100) == 1) {
			char data[512];
			const ssize_t length = read(child.from_child, data, sizeof(data));
			ended = length <= 0;
			text.append(data, length > 0 ? length : 0);
		}
	}

	if (!ended) { kill(child.pid, SIGKILL); }

	child.finish();
	size_t start = 0;

	for (size_t end; (end = text.find('\n', start)) != std::string::npos; start = end + 1) { printf("PROBE   %s\n", text.substr(start, end - start).c_str()); }

	printf("PROBE   %s\n", ended ? "the child has ended" : "THE CHILD HANGS");
}

/** Opens a port as often as it takes. Returns the descriptor and says how long that is. */
static int open_at_last(const std::string &name, int &attempts, double &ms, int &first_error)
{
	const Stopwatch time;
	attempts = 0;
	first_error = 0;
	int fd = -1;

	do {
		errno = 0;
		fd = open(name.c_str(), O_RDWR | O_NOCTTY);
		attempts++;

		if (attempts == 1 && fd < 0) { first_error = errno; }
	} while (fd < 0 && time.seconds() < 3);

	ms = time.ms();
	return fd;
}

/** One thread that opens and closes a port again and again, as the search for the speed of a GPS receiver does. */
CHILD(reopens_a_port)
{
	for (const char *use : {"nothing", "write", "poll", "write and tcdrain"}) {
		int refused = 0;
		double longest = 0, closing = 0;

		for (int i = 0; i < 10; i++) {
			int attempts, error;
			double ms;
			const int fd = open_at_last(args.at(0), attempts, ms, error);
			refused += attempts > 1;
			longest = (std::max)(longest, ms);

			if (strstr(use, "write")) { (void)!write(fd, "0123456789", 10); }

			if (strstr(use, "drain")) { tcdrain(fd); }

			if (strstr(use, "poll")) { pollfd entry{fd, POLLIN, 0}; poll(&entry, 1, 5); }

			const Stopwatch time;
			close(fd);
			closing = (std::max)(closing, time.ms());
		}

		printf("one thread, %s: open() is refused at first in %d of 10 rounds, the longest took %.1f ms, close() %.1f ms\n", use, refused, longest, closing);
	}

	return 0;
}

CHILD(uses_a_port_and_ends)
{
	const int fd = open(args.at(0).c_str(), O_RDWR | O_NOCTTY);

	if (args.at(1) != "nothing") { (void)!write(fd, "0123456789", 10); }

	if (args.at(1) == "close") { close(fd); }

	return fd >= 0 ? 0 : 1;
}

TEST(RevDLoop, OpeningAPortAgain)
{
	const std::string name = first_port();

	if (name.empty()) { GTEST_SKIP(); }

	usleep(100000);
	PipedChild child("reopens_a_port", {name});
	std::string text;
	char data[512];

	for (ssize_t length; (length = read(child.from_child, data, sizeof(data))) > 0;) { text.append(data, length); }

	child.finish();
	size_t start = 0;

	for (size_t end; (end = text.find('\n', start)) != std::string::npos; start = end + 1) { printf("PROBE   %s\n", text.substr(start, end - start).c_str()); }

	for (const char *use : {"nothing", "write", "close"}) {
		int refused = 0;
		double longest = 0;

		for (int i = 0; i < 10; i++) {
			usleep(100000);
			const int status = status_of_child(spawn("uses_a_port_and_ends", {name, use}));
			int attempts, error;
			double ms;
			const int fd = open_at_last(name, attempts, ms, error);
			refused += attempts > 1;
			longest = (std::max)(longest, ms);
			close(fd);
			EXPECT_EQ(status, 0);
		}

		printf("PROBE   another process has ended after \"%s\": open() is refused at first in %d of 10 rounds, the longest took %.1f ms\n", use, refused, longest);
	}
}

TEST(RevDLoop, ZFailsSoThatCtestShowsTheOutput) { FAIL(); }
extern "C" int revd_bad_handle(const char *file, int line);
#define REVD_CHECK(call) ((call) ? 1 : revd_bad_handle(__FILE__, __LINE__))

CHILD(uses_a_closed_handle)
{
	const HANDLE event = CreateEventW(nullptr, FALSE, FALSE, nullptr);
	REVD_CHECK(CloseHandle(event));
	REVD_CHECK(CloseHandle(event));
	return 0;
}

TEST(RevDStrict, AClosedHandleEndsTheProgram)
{
	const int status = conformance::status_of_child(conformance::spawn("uses_a_closed_handle"));
	printf("PROBE a program that closes a handle twice ends with status %#x%c", status, 10);
	EXPECT_NE(status, 0);
}

CHILD(asks_a_closed_handle)
{
	const HANDLE event = CreateEventW(nullptr, TRUE, FALSE, nullptr);
	CloseHandle(event);
	SetEvent(event);
	return 0;
}

TEST(RevDStrict, AUseOfAClosedHandleEndsTheProgram)
{
	const int status = conformance::status_of_child(conformance::spawn("asks_a_closed_handle"));
	printf("PROBE a program that uses a closed handle ends with status %#x%c", status, 10);
	EXPECT_NE(status, 0);
}
