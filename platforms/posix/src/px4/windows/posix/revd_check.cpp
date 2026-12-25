#include <windows.h>
extern "C" int revd_bad_handle(const char *file, int line);
extern "C" int revd_bad_handle(const char *file, int line)
{
	char text[600];
	const DWORD error = GetLastError();
	wsprintfA(text, "BAD HANDLE %s:%d error %lu\n", file, line, error);
	DWORD written;
	WriteFile(GetStdHandle(STD_ERROR_HANDLE), text, static_cast<DWORD>(lstrlenA(text)), &written, nullptr);
	RaiseFailFastException(nullptr, nullptr, 0);
	return 0;
}
