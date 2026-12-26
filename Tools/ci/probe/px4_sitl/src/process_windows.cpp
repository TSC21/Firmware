#include "process.hpp"

#include <cwctype>
#include <map>

#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>

namespace px4::sitl
{

namespace
{

std::wstring wide(const std::string &text)
{
	return std::filesystem::u8path(text).wstring();
}

/** One argument in the form that the C runtime of the program takes apart again. No path or number ends with a backslash here */
std::wstring quoted(const std::wstring &argument)
{
	return L'"' + argument + L'"';
}

struct Less { // Windows does not distinguish capital letters in the names of variables
	bool operator()(const std::wstring &a, const std::wstring &b) const { return ::_wcsicmp(a.c_str(), b.c_str()) < 0; }
};

} // namespace

bool Process::start(const ProcessConfig &config, std::string &error)
{
	std::map<std::wstring, std::wstring, Less> variables;
	wchar_t *all = ::GetEnvironmentStringsW();

	for (const wchar_t *entry = all; *entry != L'\0'; entry += std::char_traits<wchar_t>::length(entry) + 1) {
		const std::wstring text{entry};
		const std::size_t separator = text.find(L'=', 1); // the first letter of "=C:=C:\folder" belongs to the name
		variables[text.substr(0, separator)] = separator == std::wstring::npos ? L"" : text.substr(separator + 1);
	}

	::FreeEnvironmentStringsW(all);

	for (const auto &[name, value] : config.environment) {
		variables[wide(name)] = wide(value);
	}

	std::wstring environment;

	for (const auto &[name, value] : variables) {
		environment += name + L'=' + value + L'\0';
	}

	environment += L'\0';
	std::wstring command = quoted(config.program.wstring());

	for (const std::string &argument : config.arguments) {
		command += L' ' + quoted(wide(argument));
	}

	SECURITY_ATTRIBUTES inherit{sizeof(inherit), nullptr, TRUE};
	const HANDLE output = ::CreateFileW(config.output.c_str(), FILE_APPEND_DATA, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, &inherit,
					    CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
	const HANDLE input = ::CreateFileW(L"NUL", GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE, &inherit, OPEN_EXISTING, 0, nullptr);

	// px4 gets these two handles and nothing else of this program
	HANDLE handles[] {input, output};
	SIZE_T size = 0;
	::InitializeProcThreadAttributeList(nullptr, 1, 0, &size);
	std::vector<char> memory(size);
	STARTUPINFOEXW startup{};
	startup.StartupInfo.cb = sizeof(startup);
	startup.StartupInfo.dwFlags = STARTF_USESTDHANDLES;
	startup.StartupInfo.hStdInput = input;
	startup.StartupInfo.hStdOutput = startup.StartupInfo.hStdError = output;
	startup.lpAttributeList = reinterpret_cast<LPPROC_THREAD_ATTRIBUTE_LIST>(memory.data());
	PROCESS_INFORMATION process{};
	const bool started = ::InitializeProcThreadAttributeList(startup.lpAttributeList, 1, 0, &size)
			     && ::UpdateProcThreadAttribute(startup.lpAttributeList, 0, PROC_THREAD_ATTRIBUTE_HANDLE_LIST, handles, sizeof(handles), nullptr, nullptr)
			     && ::CreateProcessW(config.program.c_str(), command.data(), nullptr, nullptr, TRUE,
					     CREATE_UNICODE_ENVIRONMENT | CREATE_NO_WINDOW | EXTENDED_STARTUPINFO_PRESENT, environment.data(), nullptr,
					     &startup.StartupInfo, &process);

	if (!started) {
		error = config.program.string() + ": Windows error " + std::to_string(::GetLastError());
	}

	::CloseHandle(input);
	::CloseHandle(output);

	if (started) {
		::CloseHandle(process.hThread);
		_id = reinterpret_cast<std::intptr_t>(process.hProcess);
	}

	return started;
}

std::optional<std::string> Process::wait(std::chrono::milliseconds timeout)
{
	if (_id == 0) {
		return "it is gone";
	}

	const HANDLE process = reinterpret_cast<HANDLE>(_id);

	if (::WaitForSingleObject(process, static_cast<DWORD>(timeout.count())) != WAIT_OBJECT_0) {
		return std::nullopt;
	}

	DWORD code = 0;
	::GetExitCodeProcess(process, &code);
	::CloseHandle(process);
	_id = 0;
	return "exit code " + std::to_string(code) + (code == EXCEPTION_ACCESS_VIOLATION ? " (access violation)" : "");
}

void Process::kill()
{
	if (_id != 0) {
		::TerminateProcess(reinterpret_cast<HANDLE>(_id), 1);
		(void)wait(std::chrono::milliseconds(5000));
	}
}

} // namespace px4::sitl
