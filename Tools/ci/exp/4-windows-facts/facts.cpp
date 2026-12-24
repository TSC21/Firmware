// Facts about Windows that Wine cannot settle. Win32 and C runtime only, one file, every compiler:
//   cl /std:c++17 /EHsc /MD facts.cpp ws2_32.lib iphlpapi.lib      (or clang-cl)
//   x86_64-w64-mingw32-g++-posix -std=c++17 -static facts.cpp -o facts.exe -lws2_32 -liphlpapi
#include <winsock2.h>
#include <ws2tcpip.h>
#include <mswsock.h>
#include <iphlpapi.h>
#include <netioapi.h>
#include <windows.h>
#include <crtdbg.h>
#include <errno.h>
#include <fcntl.h>
#include <io.h>
#include <process.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string>
#include <time.h>
#ifndef SIO_UDP_CONNRESET
#define SIO_UDP_CONNRESET _WSAIOW(IOC_VENDOR, 12)
#endif

static DWORD child(const char *mode)
{
	char exe[MAX_PATH]; GetModuleFileNameA(nullptr, exe, sizeof(exe));
	std::string cmd = std::string("\"") + exe + "\" " + mode;
	STARTUPINFOA si{}; si.cb = sizeof(si); PROCESS_INFORMATION pi{};
	if (!CreateProcessA(nullptr, &cmd[0], nullptr, nullptr, FALSE, 0, nullptr, nullptr, &si, &pi)) { return 0xdead; }
	WaitForSingleObject(pi.hProcess, 30000); DWORD c = 0; GetExitCodeProcess(pi.hProcess, &c); CloseHandle(pi.hThread); CloseHandle(pi.hProcess); return c;
}
static double ms() { LARGE_INTEGER c, f; QueryPerformanceCounter(&c); QueryPerformanceFrequency(&f); return c.QuadPart * 1e3 / f.QuadPart; }
enum B { U, I, S, C, SIM, SER, MAV };
struct DeviceStructure { B bus_type : 3; uint8_t bus : 5; uint8_t address; uint8_t devtype; };
union DeviceId { DeviceStructure s; uint32_t devid; };
struct Fixed { uint8_t bus_type : 3; uint8_t bus : 5; uint8_t address; uint8_t devtype; };
union FixedId { Fixed s; uint32_t devid; };

int main(int argc, char **argv)
{
	if (argc > 1) {
		SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX);
#ifdef _MSC_VER
		_set_abort_behavior(0, _WRITE_ABORT_MSG | _CALL_REPORTFAULT);
#endif
		int r = 0;
		if (!strcmp(argv[1], "close")) { r = _close(-1); }
		if (!strcmp(argv[1], "access")) { r = _access(".", 1); }
		if (!strcmp(argv[1], "strftime")) { char b[32]; time_t t = 0; tm x; gmtime_s(&x, &t); r = (int)strftime(b, 32, "%Q", &x); }
		return r == 0 ? 10 : 11;
	}
	WSADATA d; WSAStartup(MAKEWORD(2, 2), &d);
	const bool wine = GetProcAddress(GetModuleHandleA("ntdll.dll"), "wine_get_version") != nullptr;
#ifdef _UCRT
	const char *crt = "ucrt";
#else
	const char *crt = "msvcrt or unknown";
#endif
	printf("1. wine %d, C runtime %s\n", wine, crt);
	printf("2. _close(-1) without a handler: child exit 0x%lx (11 means it returned, 0xc0000409 that it died)\n", child("close"));
	printf("3. _access(path, 1) without a handler: child exit 0x%lx\n", child("access"));
	printf("4. strftime(\"%%Q\") without a handler: child exit 0x%lx\n", child("strftime"));

	for (int off = 0; off < 2; off++) {
		SOCKET s = socket(AF_INET, SOCK_DGRAM, 0); sockaddr_in a{}, gone{}; int n = sizeof(a);
		a.sin_family = gone.sin_family = AF_INET; a.sin_addr.s_addr = gone.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
		bind(s, (sockaddr *)&a, sizeof(a)); getsockname(s, (sockaddr *)&a, &n);
		SOCKET g = socket(AF_INET, SOCK_DGRAM, 0); bind(g, (sockaddr *)&gone, sizeof(gone)); n = sizeof(gone); getsockname(g, (sockaddr *)&gone, &n); closesocket(g);
		if (off) { BOOL f = FALSE; DWORD got; WSAIoctl(s, SIO_UDP_CONNRESET, &f, sizeof(f), nullptr, 0, &got, nullptr, nullptr); }
		sendto(s, "heartbeat", 9, 0, (sockaddr *)&gone, sizeof(gone));
		WSAPOLLFD p{s, POLLIN, 0}; int r = WSAPoll(&p, 1, 300); char b[16]; sockaddr_in from{}; n = sizeof(from); int q = -2, e = 0;
		if (r > 0) { q = recvfrom(s, b, sizeof(b), 0, (sockaddr *)&from, &n); e = WSAGetLastError(); }
		printf("5%c. SIO_UDP_CONNRESET %s: after a send to a closed port WSAPoll returns %d, revents 0x%x, recvfrom %d error %d, sender port %d\n", off ? 'b' : 'a', off ? "off" : "default", r, (unsigned short)p.revents, q, e, ntohs(from.sin_port));
		closesocket(s);
	}
	{
		SOCKET s = socket(AF_INET, SOCK_DGRAM, 0); sockaddr_in a{}; a.sin_family = AF_INET; a.sin_addr.s_addr = htonl(INADDR_LOOPBACK); bind(s, (sockaddr *)&a, sizeof(a));
		struct { long sec, usec; } tv = {0, 50000}; DWORD v = 1234; int l = sizeof(v);
		setsockopt(s, SOL_SOCKET, SO_SNDTIMEO, (char *)&tv, sizeof(tv)); getsockopt(s, SOL_SOCKET, SO_SNDTIMEO, (char *)&v, &l);
		printf("6. SO_SNDTIMEO set with timeval {0, 50000} reads back as %lu ms (0 means no timeout)\n", v);
		DWORD t = 50; setsockopt(s, SOL_SOCKET, SO_RCVTIMEO, (char *)&t, sizeof(t)); char b; double t0 = ms(); int r = recv(s, &b, 1, 0); int e = WSAGetLastError();
		printf("7. SO_RCVTIMEO 50 ms: recv %d error %d after %.1f ms (10060 is WSAETIMEDOUT, POSIX wants EAGAIN)\n", r, e, ms() - t0);
		printf("8. first SOCKET value %llu: numbers a C runtime descriptor can also have\n", (unsigned long long)s);
		closesocket(s);
	}
	{
		ULONGLONG a = GetTickCount64(), b = a, c; int steps = 0; ULONGLONG biggest = 0; double t0 = ms();
		while (steps < 40) { c = GetTickCount64(); if (c != b) { if (steps && c - b > biggest) { biggest = c - b; } b = c; steps++; } }
		printf("9. GetTickCount64 moves in steps of %.2f ms (largest %llu): a poll() built on it can end that much early\n", (ms() - t0) / 40, biggest);
	}
	{
		int f = _open("facts.tmp", _O_CREAT | _O_RDWR | _O_BINARY, 0600), g = _open("facts2.tmp", _O_CREAT | _O_RDWR, 0600);
		printf("10. _dup2 returns %d for descriptor %d; EWOULDBLOCK %d, EAGAIN %d\n", _dup2(f, g), g, EWOULDBLOCK, EAGAIN);
		errno = 0; int r = _unlink("facts.tmp"); printf("11. _unlink of an open file: %d errno %d\n", r, errno); _close(g);
		HANDLE h = CreateFileA("facts3.tmp", GENERIC_WRITE, 7, nullptr, CREATE_ALWAYS, 0, nullptr); HANDLE k = CreateFileA("facts3.tmp", DELETE, 7, nullptr, OPEN_EXISTING, 0, nullptr);
		struct { DWORD Flags; } i = {0x13}; BOOL ok = SetFileInformationByHandle(k, (FILE_INFO_BY_HANDLE_CLASS)21, &i, sizeof(i)); DWORD e = GetLastError(); CloseHandle(k);
		printf("12. POSIX delete of an open file: %d error %lu, name still there %d\n", ok, ok ? 0 : e, GetFileAttributesA("facts3.tmp") != INVALID_FILE_ATTRIBUTES); CloseHandle(h);
		_close(f); _unlink("facts.tmp"); _unlink("facts2.tmp");
		FILE *x = fopen("facts4.tmp", "w"); fclose(x); x = fopen("facts5.tmp", "w"); fclose(x); errno = 0; r = rename("facts4.tmp", "facts5.tmp"); printf("13. rename onto a file: %d errno %d\n", r, errno); _unlink("facts4.tmp"); _unlink("facts5.tmp");
		int n = _open("NUL", _O_RDWR); printf("14. _isatty(NUL) %d (POSIX: 0)\n", _isatty(n)); _close(n);
		clock_t c0 = clock(); Sleep(200); printf("15. clock() advanced %ld ms during a 200 ms sleep (POSIX: 0); RAND_MAX %d; CLOCKS_PER_SEC %ld\n", (long)(clock() - c0), RAND_MAX, (long)CLOCKS_PER_SEC);
	}
	{
		CreateSymbolicLinkA("facts.lnk", "facts.target", 2); DWORD e = GetLastError(); HANDLE h = CreateFileA("facts.lnk", 0, 7, nullptr, OPEN_EXISTING, FILE_FLAG_OPEN_REPARSE_POINT | FILE_FLAG_BACKUP_SEMANTICS, nullptr);
		char b[600] = "(no link)"; if (h != INVALID_HANDLE_VALUE) { GetFinalPathNameByHandleA(h, b, sizeof(b), 0); CloseHandle(h); } const char *tail = strrchr(b, '\\');
		printf("16. #27297's readlink() of facts.lnk -> facts.target gives ...%s (error %lu)\n", tail ? tail : b, h == INVALID_HANDLE_VALUE ? e : 0); DeleteFileA("facts.lnk");
	}
	{
		DeviceId a{}; a.s.bus_type = SIM; a.s.bus = 1; a.s.address = 1; a.s.devtype = 0x14; FixedId b{}; b.s.bus_type = SIM; b.s.bus = 1; b.s.address = 1; b.s.devtype = 0x14;
		printf("17. device id of the simulated IMU: %u in main's layout (%d bytes), %u with uint8_t bus_type; PX4 expects 1310988\n", a.devid, (int)sizeof(a), b.devid);
	}
	{
		ULONG size = 0; GetAdaptersAddresses(AF_UNSPEC, 0xe, nullptr, nullptr, &size); IP_ADAPTER_ADDRESSES *l = (IP_ADAPTER_ADDRESSES *)calloc(1, size + 1); GetAdaptersAddresses(AF_UNSPEC, 0xe, nullptr, l, &size); int all = 0, bad = 0, zero = 0;
		for (IP_ADAPTER_ADDRESSES *i = l; i && size; i = i->Next) { char n[512] = {}; WideCharToMultiByte(CP_UTF8, 0, i->FriendlyName, -1, n, 511, nullptr, nullptr); all++; bad += if_nametoindex(n) != i->IfIndex; zero += i->IfIndex == 0; }
		printf("18. of %d adapters, %d friendly names are unknown to if_nametoindex(), %d have IPv4 index 0\n", all, bad, zero); free(l);
	}
	return 0;
}
