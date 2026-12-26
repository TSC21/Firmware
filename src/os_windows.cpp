#include "failure.hpp"
#include "os.hpp"

#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>

#include <algorithm>
#include <cstdlib>
#include <filesystem>

static std::wstring wide(const std::string &text)
{
	std::wstring result(static_cast<size_t>(MultiByteToWideChar(CP_UTF8, 0, text.data(), static_cast<int>(text.size()), nullptr, 0)), L'\0');
	MultiByteToWideChar(CP_UTF8, 0, text.data(), static_cast<int>(text.size()), &result[0], static_cast<int>(result.size()));
	return result;
}

static std::string system_text(DWORD error)
{
	char text[300] {};
	FormatMessageA(FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS, nullptr, error, 0, text, sizeof(text), nullptr);
	return text;
}

struct ChildProcess::Handle {
	HANDLE process{nullptr};
	DWORD exit_code{0};
};

ChildProcess::~ChildProcess()
{
	if (is_running() && WaitForSingleObject(_handle->process, 3000) != WAIT_OBJECT_0) {
		TerminateProcess(_handle->process, 1);
		WaitForSingleObject(_handle->process, 3000);
	}

	if (_handle->process != nullptr) {
		CloseHandle(_handle->process);
	}
}

ChildProcess::ChildProcess(const std::string &program, const std::vector<std::string> &arguments, const std::vector<std::string> &variables,
			   const std::string &output_file) :
	_handle(new Handle)
{
	// The rule of CommandLineToArgvW() for the end of a folder name: no backslash before a quote
	std::wstring command_line = L"\"" + wide(program + ".exe") + L"\"";

	for (std::string argument : arguments) {
		std::replace(argument.begin(), argument.end(), '\\', '/');
		command_line += L" \"" + wide(argument) + L"\"";
	}

	std::wstring environment;

	for (const std::string &variable : variables) {
		environment += wide(variable) + L'\0';
	}

	wchar_t *const inherited = GetEnvironmentStringsW();

	for (const wchar_t *variable = inherited; *variable != L'\0'; variable += wcslen(variable) + 1) {
		const wchar_t *const equals = wcschr(variable + 1, L'=');
		const size_t length = static_cast<size_t>(equals - variable) + 1;
		bool is_replaced = false;

		for (const std::string &own : variables) {
			is_replaced = is_replaced || _wcsnicmp(wide(own).c_str(), variable, length) == 0;
		}

		if (!is_replaced) {
			environment += std::wstring{variable} + L'\0';
		}
	}

	FreeEnvironmentStringsW(inherited);
	environment += L'\0';

	SECURITY_ATTRIBUTES inherit{sizeof(inherit), nullptr, TRUE};
	HANDLE files[2] {
		CreateFileW(L"NUL", GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE, &inherit, OPEN_EXISTING, 0, nullptr),
		CreateFileW(wide(output_file).c_str(), FILE_APPEND_DATA, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, &inherit, CREATE_ALWAYS, 0, nullptr)
	};

	// Only these two handles go to px4, whatever else the program has open
	SIZE_T size = 0;
	InitializeProcThreadAttributeList(nullptr, 1, 0, &size);
	std::vector<char> attributes(size);
	STARTUPINFOEXW info{};
	info.StartupInfo.cb = sizeof(info);
	info.StartupInfo.dwFlags = STARTF_USESTDHANDLES;
	info.StartupInfo.hStdInput = files[0];
	info.StartupInfo.hStdOutput = files[1];
	info.StartupInfo.hStdError = files[1];
	info.lpAttributeList = reinterpret_cast<LPPROC_THREAD_ATTRIBUTE_LIST>(attributes.data());
	InitializeProcThreadAttributeList(info.lpAttributeList, 1, 0, &size);
	UpdateProcThreadAttribute(info.lpAttributeList, 0, PROC_THREAD_ATTRIBUTE_HANDLE_LIST, files, sizeof(files), nullptr, nullptr);

	PROCESS_INFORMATION started{};
	const BOOL is_good = CreateProcessW(nullptr, &command_line[0], nullptr, nullptr, TRUE,
					    CREATE_UNICODE_ENVIRONMENT | EXTENDED_STARTUPINFO_PRESENT | CREATE_NO_WINDOW, &environment[0], nullptr, &info.StartupInfo, &started);
	const DWORD error = GetLastError();
	DeleteProcThreadAttributeList(info.lpAttributeList);
	CloseHandle(files[0]);
	CloseHandle(files[1]);

	if (!is_good) {
		throw Failure{PX4_SITL_ERROR_SYSTEM, "cannot start " + program + ".exe: " + system_text(error)};
	}

	CloseHandle(started.hThread);
	_handle->process = started.hProcess;
}

bool ChildProcess::is_running()
{
	return _handle->process != nullptr && GetExitCodeProcess(_handle->process, &_handle->exit_code)
	       && WaitForSingleObject(_handle->process, 0) == WAIT_TIMEOUT;
}

std::string ChildProcess::how_it_ended() const
{
	if (_handle->exit_code >= 0xC0000000) {
		char text[60];
		snprintf(text, sizeof(text), "PX4 has crashed with exception 0x%08lX", static_cast<unsigned long>(_handle->exit_code));
		return text;
	}

	return "PX4 has ended with exit code " + std::to_string(static_cast<long>(_handle->exit_code));
}

struct Stream::Handle {
	explicit Handle(SOCKET descriptor) : socket(descriptor) { SetHandleInformation(reinterpret_cast<HANDLE>(socket), HANDLE_FLAG_INHERIT, 0); }
	~Handle() { closesocket(socket); }
	SOCKET socket;
};

Stream::Stream() = default;
Stream::Stream(int, std::chrono::milliseconds) { throw Failure{PX4_SITL_ERROR_ARGUMENT, "fd: is not an address on Windows"}; }
Stream::Stream(Stream &&) noexcept = default;
Stream &Stream::operator=(Stream &&) noexcept = default;
Stream::~Stream() = default;

bool Stream::send(const uint8_t *data, size_t size)
{
	while (size > 0) {
		const int sent = ::send(_handle->socket, reinterpret_cast<const char *>(data), static_cast<int>(size), 0);

		if (sent <= 0) {
			return false;
		}

		data += sent;
		size -= static_cast<size_t>(sent);
	}

	return true;
}

Stream::Received Stream::receive(uint8_t *data, size_t size, size_t &received)
{
	const int count = ::recv(_handle->socket, reinterpret_cast<char *>(data), static_cast<int>(size), 0);

	if (count > 0) {
		received = static_cast<size_t>(count);
		return Received::Data;
	}

	return count < 0 && WSAGetLastError() == WSAETIMEDOUT ? Received::NothingInTime : Received::End;
}

Listener::Listener(std::string &address)
{
	static const int started = [] { WSADATA data; return WSAStartup(MAKEWORD(2, 2), &data); }();
	sockaddr_in local{};
	local.sin_family = AF_INET;
	local.sin_addr.s_addr = htonl(INADDR_LOOPBACK);

	if (!address.empty()) {
		const size_t colon = address.rfind(':');
		inet_pton(AF_INET, address.substr(4, colon - 4).c_str(), &local.sin_addr);
		local.sin_port = htons(static_cast<uint16_t>(std::stoi(address.substr(colon + 1))));
	}

	_stream._handle = std::make_unique<Stream::Handle>(::socket(AF_INET, SOCK_STREAM, 0));
	int size = sizeof(local);

	if (started != 0 || address.rfind("unix:", 0) == 0 || ::bind(_stream._handle->socket, reinterpret_cast<const sockaddr *>(&local), size) != 0
	    || ::listen(_stream._handle->socket, 1) != 0 || ::getsockname(_stream._handle->socket, reinterpret_cast<sockaddr *>(&local), &size) != 0) {
		throw Failure{PX4_SITL_ERROR_SYSTEM, "cannot listen at " + address + ": " + system_text(static_cast<DWORD>(WSAGetLastError()))};
	}

	address = "tcp:127.0.0.1:" + std::to_string(ntohs(local.sin_port));
}

Listener::~Listener() = default;

bool Listener::wait(std::chrono::milliseconds duration)
{
	WSAPOLLFD item{_stream._handle->socket, POLLIN, 0};
	return WSAPoll(&item, 1, static_cast<int>(duration.count())) > 0;
}

Stream Listener::accept(std::chrono::milliseconds timeout)
{
	Stream stream;
	stream._handle = std::make_unique<Stream::Handle>(::accept(_stream._handle->socket, nullptr, nullptr));
	const BOOL yes = TRUE;
	const DWORD limit = static_cast<DWORD>(timeout.count());
	::setsockopt(stream._handle->socket, IPPROTO_TCP, TCP_NODELAY, reinterpret_cast<const char *>(&yes), sizeof(yes));
	::setsockopt(stream._handle->socket, SOL_SOCKET, SO_RCVTIMEO, reinterpret_cast<const char *>(&limit), sizeof(limit));
	return stream;
}

std::string find_own_folder()
{
	HMODULE self = nullptr;
	wchar_t file[MAX_PATH * 4] {};
	GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
			   reinterpret_cast<LPCWSTR>(&find_own_folder), &self);
	GetModuleFileNameW(self, file, MAX_PATH * 4);
	return std::filesystem::path{file}.parent_path().generic_u8string();
}

void *load_function(const std::string &library, const char *name)
{
	const HMODULE handle = LoadLibraryExW(wide(library + ".dll").c_str(), nullptr,
					      LOAD_LIBRARY_SEARCH_DLL_LOAD_DIR | LOAD_LIBRARY_SEARCH_SYSTEM32);
	void *const function = handle ? reinterpret_cast<void *>(GetProcAddress(handle, name)) : nullptr;

	if (function == nullptr) {
		throw Failure{PX4_SITL_ERROR_SYSTEM, "cannot load " + library + ".dll: " + system_text(GetLastError())};
	}

	return function;
}

void set_variable(const std::string &variable) { _putenv(variable.c_str()); }

std::string prepend_to_path(const std::string &folder)
{
	const char *path = std::getenv("PATH");
	return "PATH=" + folder + ';' + (path ? path : "");
}

void write_empty_file(const std::string &folder, const std::string &name)
{
	CreateDirectoryW(wide(folder).c_str(), nullptr);
	CloseHandle(CreateFileW(wide(folder + '/' + name).c_str(), GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr));
}
