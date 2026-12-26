/**
 * @file process_windows.cpp
 *
 * Windows 7 and later. Strings are UTF-8 outside and UTF-16 inside.
 */
#include "process.hpp"

#include <algorithm>
#include <atomic>
#include <map>

#include <windows.h>

namespace px4_sitl
{

namespace
{

HANDLE to_handle(intptr_t value) { return reinterpret_cast<HANDLE>(value); }
intptr_t from_handle(HANDLE handle) { return reinterpret_cast<intptr_t>(handle); }

std::wstring wide(const std::string &text)
{
	std::wstring result(static_cast<size_t>(MultiByteToWideChar(CP_UTF8, 0, text.data(), static_cast<int>(text.size()), nullptr, 0)), L'\0');
	MultiByteToWideChar(CP_UTF8, 0, text.data(), static_cast<int>(text.size()), &result[0], static_cast<int>(result.size()));
	return result;
}

std::string narrow(const std::wstring &text)
{
	std::string result(static_cast<size_t>(WideCharToMultiByte(CP_UTF8, 0, text.data(), static_cast<int>(text.size()), nullptr, 0, nullptr, nullptr)), '\0');
	WideCharToMultiByte(CP_UTF8, 0, text.data(), static_cast<int>(text.size()), &result[0], static_cast<int>(result.size()), nullptr, nullptr);
	return result;
}

std::string last_error(const std::string &what)
{
	return what + ": error " + std::to_string(GetLastError()) + " of Windows";
}

/** One read and one write can be under way on a stream, each with the event of its thread */
HANDLE event_of_this_thread()
{
	struct Event {
		HANDLE handle{CreateEventW(nullptr, TRUE, FALSE, nullptr)};
		~Event() { CloseHandle(handle); }
	};
	static thread_local const Event event;
	return event.handle;
}

/** An argument as the C runtime of the other program takes it apart again */
std::wstring quote(const std::string &argument)
{
	std::wstring result = L"\"";
	size_t backslashes = 0;

	for (const wchar_t character : wide(argument)) {
		if (character == L'"') { result.append(backslashes + 1, L'\\'); }

		backslashes = character == L'\\' ? backslashes + 1 : 0;
		result += character;
	}

	return result.append(backslashes, L'\\') + L'"';
}

/** The variables of this program with others added or in their place: sorted, each once, as Windows wants them */
std::wstring environment_block(const std::vector<std::string> &variables)
{
	struct IgnoreCase {
		bool operator()(const std::wstring &a, const std::wstring &b) const { return CompareStringOrdinal(a.c_str(), -1, b.c_str(), -1, TRUE) == CSTR_LESS_THAN; }
	};
	std::map<std::wstring, std::wstring, IgnoreCase> all;
	const auto add = [&all](const std::wstring &variable) {
		const size_t end = variable.find(L'=', 1); // "=C:=C:\folder" is one too
		if (end != std::wstring::npos) { all[variable.substr(0, end)] = variable; }
	};
	wchar_t *const own = GetEnvironmentStringsW();

	for (const wchar_t *variable = own; *variable != L'\0'; variable += wcslen(variable) + 1) { add(variable); }

	FreeEnvironmentStringsW(own);

	for (const std::string &variable : variables) { add(wide(variable)); }

	std::wstring block;

	for (const auto &variable : all) { block += variable.second + L'\0'; }

	return block + L'\0';
}

} // namespace

bool Stream::create_pair(Stream &ours, Stream &for_child)
{
	// CreatePipe() makes pipes for one direction. If somebody else is faster with the name, one of the two calls fails
	static std::atomic<unsigned> number{0};
	const std::wstring name = L"\\\\.\\pipe\\px4-sitl-" + std::to_wstring(GetCurrentProcessId()) + L"-" + std::to_wstring(number++);
	const HANDLE server = CreateNamedPipeW(name.c_str(), PIPE_ACCESS_DUPLEX | FILE_FLAG_OVERLAPPED | FILE_FLAG_FIRST_PIPE_INSTANCE,
					       PIPE_TYPE_BYTE | PIPE_REJECT_REMOTE_CLIENTS, 1, 65536, 65536, 0, nullptr);

	if (server == INVALID_HANDLE_VALUE) {
		return false;
	}

	ours = Stream(from_handle(server));
	SECURITY_ATTRIBUTES inheritable{sizeof(inheritable), nullptr, TRUE};
	const HANDLE client = CreateFileW(name.c_str(), GENERIC_READ | GENERIC_WRITE, 0, &inheritable, OPEN_EXISTING, FILE_FLAG_OVERLAPPED, nullptr);
	for_child = Stream(from_handle(client)); // INVALID_HANDLE_VALUE is -1 and so NONE
	return client != INVALID_HANDLE_VALUE;
}

Stream Stream::connect_to_commands(const std::string &folder, int instance)
{
	// The POSIX layer of px4.exe writes the name of its pipes into the socket's file (posix/unix_socket.cpp)
	const std::wstring path = wide(folder + "/px4-sock-" + std::to_string(instance));
	const HANDLE file = CreateFileW(path.c_str(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr, OPEN_EXISTING, 0, nullptr);
	char content[256];
	DWORD size = 0;

	if (file != INVALID_HANDLE_VALUE) {
		ReadFile(file, content, sizeof(content), &size, nullptr);
		CloseHandle(file);
	}

	const std::string text(content, size);
	const std::wstring name = wide(text.substr(std::min(text.size(), text.find('\n') + 1)));
	HANDLE output = INVALID_HANDLE_VALUE;

	// Busy while the server prepares the pipes for the next client
	for (int i = 0; !name.empty() && output == INVALID_HANDLE_VALUE && i < 1000; i++) {
		output = CreateFileW((name + L"-to-server").c_str(), GENERIC_WRITE | FILE_READ_ATTRIBUTES, 0, nullptr, OPEN_EXISTING, FILE_FLAG_OVERLAPPED, nullptr);

		if (output == INVALID_HANDLE_VALUE && GetLastError() != ERROR_PIPE_BUSY) {
			break;
		}

		if (output == INVALID_HANDLE_VALUE) { Sleep(1); }
	}

	if (output == INVALID_HANDLE_VALUE) {
		return Stream();
	}

	Stream stream(from_handle(CreateFileW((name + L"-to-client").c_str(), GENERIC_READ | FILE_WRITE_ATTRIBUTES, 0, nullptr, OPEN_EXISTING,
					      FILE_FLAG_OVERLAPPED, nullptr)), from_handle(output));
	return stream;
}

bool Stream::send(const void *data, size_t size)
{
	const char *next = static_cast<const char *>(data);
	const HANDLE handle = to_handle(_output != NONE ? _output : _handle);

	while (size > 0) {
		OVERLAPPED operation{};
		operation.hEvent = event_of_this_thread();
		DWORD sent = 0;

		if ((!WriteFile(handle, next, static_cast<DWORD>(size), nullptr, &operation) && GetLastError() != ERROR_IO_PENDING)
		    || !GetOverlappedResult(handle, &operation, &sent, TRUE)) {
			return false;
		}

		next += sent;
		size -= sent;
	}

	return true;
}

int Stream::receive(void *data, size_t size, int timeout_ms)
{
	const HANDLE handle = to_handle(_handle);
	OVERLAPPED operation{};
	operation.hEvent = event_of_this_thread();
	DWORD received = 0;

	if (!ReadFile(handle, data, static_cast<DWORD>(size), nullptr, &operation) && GetLastError() != ERROR_IO_PENDING) {
		return -1;
	}

	if (WaitForSingleObject(operation.hEvent, timeout_ms < 0 ? INFINITE : static_cast<DWORD>(timeout_ms)) == WAIT_TIMEOUT) {
		CancelIoEx(handle, &operation); // and yet something can have come in the last moment
	}

	if (GetOverlappedResult(handle, &operation, &received, TRUE)) {
		return static_cast<int>(received);
	}

	return GetLastError() == ERROR_OPERATION_ABORTED ? 0 : -1;
}

void Stream::end() { close(); }

void Stream::close()
{
	for (intptr_t *const handle : {&_handle, &_output}) {
		if (*handle != NONE) {
			CloseHandle(to_handle(*handle));
			*handle = NONE;
		}
	}
}

Result Process::start(const std::string &program, const std::vector<std::string> &arguments, const std::vector<std::string> &environment,
		      const Stream &input, const std::string &output_file)
{
	SECURITY_ATTRIBUTES inheritable{sizeof(inheritable), nullptr, TRUE};
	const HANDLE output = CreateFileW(wide(output_file).c_str(), GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_DELETE, &inheritable, CREATE_ALWAYS,
					  FILE_ATTRIBUTE_NORMAL, nullptr);

	if (output == INVALID_HANDLE_VALUE) {
		return {Error::System, last_error("cannot create " + output_file)};
	}

	std::wstring command_line = quote(program);

	for (const std::string &argument : arguments) { command_line += L' ' + quote(argument); }

	std::wstring variables = environment_block(environment);

	// px4 gets these two and nothing else that this program has open
	HANDLE handles[] {to_handle(input.handle()), output};
	std::vector<char> list(256);
	SIZE_T list_size = list.size();
	STARTUPINFOEXW startup{};
	startup.StartupInfo.cb = sizeof(startup);
	startup.StartupInfo.dwFlags = STARTF_USESTDHANDLES;
	startup.StartupInfo.hStdInput = handles[0];
	startup.StartupInfo.hStdOutput = output;
	startup.StartupInfo.hStdError = output;
	startup.lpAttributeList = reinterpret_cast<LPPROC_THREAD_ATTRIBUTE_LIST>(list.data());
	PROCESS_INFORMATION child{};

	// Without a window, and without the Ctrl-C of the console that this program may have
	const bool started = InitializeProcThreadAttributeList(startup.lpAttributeList, 1, 0, &list_size)
			     && UpdateProcThreadAttribute(startup.lpAttributeList, 0, PROC_THREAD_ATTRIBUTE_HANDLE_LIST, handles, sizeof(handles), nullptr, nullptr)
			     && CreateProcessW(wide(program).c_str(), &command_line[0], nullptr, nullptr, TRUE,
					       EXTENDED_STARTUPINFO_PRESENT | CREATE_UNICODE_ENVIRONMENT | CREATE_NO_WINDOW, &variables[0], nullptr,
					       &startup.StartupInfo, &child);
	const Result result = started ? Result{} : Result{Error::System, last_error("cannot start " + program)};
	CloseHandle(output);

	if (started) {
		CloseHandle(child.hThread);
		_process = from_handle(child.hProcess);
		_id = static_cast<int>(child.dwProcessId);
		_running = true;
	}

	return result;
}

Result Process::run_here(const std::string &, const std::vector<std::string> &, std::vector<std::string>, Stream)
{
	return {Error::Argument, "Windows has processes for everybody"};
}

bool Process::is_ours() const { return true; }

ExitStatus Process::status()
{
	DWORD code = 0;

	if (_running && WaitForSingleObject(to_handle(_process), 0) == WAIT_OBJECT_0 && GetExitCodeProcess(to_handle(_process), &code)) {
		_running = false;
		CloseHandle(to_handle(_process));
		(code >= 0xC0000000 ? _status.signal : _status.code) = static_cast<int>(code);
	}

	_status.running = _running;
	return _status;
}

void Process::end(int timeout_ms)
{
	if (_running && WaitForSingleObject(to_handle(_process), static_cast<DWORD>(timeout_ms)) == WAIT_TIMEOUT) {
		TerminateProcess(to_handle(_process), 0xC000013A); // as after Ctrl-C
		WaitForSingleObject(to_handle(_process), INFINITE);
	}

	status();
}

std::string make_folder(const std::string &path)
{
	std::wstring wanted = wide(path);
	std::replace(wanted.begin(), wanted.end(), L'/', L'\\');
	std::wstring absolute(32768, L'\0'); // no path of Windows is longer
	absolute.resize(GetFullPathNameW(wanted.c_str(), static_cast<DWORD>(absolute.size()), &absolute[0], nullptr));

	for (size_t i = 3; i <= absolute.size(); i++) {
		if (i == absolute.size() || absolute[i] == L'\\') { CreateDirectoryW(absolute.substr(0, i).c_str(), nullptr); }
	}

	const DWORD attributes = GetFileAttributesW(absolute.c_str());
	std::replace(absolute.begin(), absolute.end(), L'\\', L'/'); // as PX4 writes paths
	return attributes != INVALID_FILE_ATTRIBUTES && (attributes & FILE_ATTRIBUTE_DIRECTORY) != 0 ? narrow(absolute) : "";
}

} // namespace px4_sitl
