// Behaviour of the Win32 calls the px4 daemon could build on: named pipes,
// AF_UNIX, the console, Ctrl+C, locks, the C runtime's isatty()/dup2().
//
//   winprobe <test> [args]          each test prints one or more "key: value" lines
//   winprobe all                    every test that needs no console
//   winprobe console <file>         needs a console on stdin and stdout; reports to <file>
//   winprobe close_test             closes the window of a child in a new console
//   winprobe as_standard_user <test>
//
// Builds with cl /EHsc /std:c++17 winprobe.cpp ws2_32.lib advapi32.lib user32.lib,
// clang-cl (same arguments) and x86_64-w64-mingw32-g++ -std=c++17 -static winprobe.cpp -lws2_32 -ladvapi32 -luser32.
#define _WIN32_WINNT 0x0A00
#define _CRT_NONSTDC_NO_DEPRECATE
#define _CRT_SECURE_NO_WARNINGS
#include <winsock2.h>
#include <windows.h>
#include <aclapi.h>
#include <errno.h>
#include <winsafer.h>
#include <fcntl.h>
#include <io.h>
#include <sddl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string>
#include <string.h>
#include <thread>
#include <vector>

#ifndef ENABLE_VIRTUAL_TERMINAL_PROCESSING
#define ENABLE_VIRTUAL_TERMINAL_PROCESSING 0x0004
#endif

static FILE *g_report = stdout; // console tests report to a file, their stdout is the console

#define SAY(...) do { fprintf(g_report, __VA_ARGS__); fflush(g_report); } while (0)

static std::string self() { char p[MAX_PATH]; GetModuleFileNameA(nullptr, p, sizeof p); return p; }

static PROCESS_INFORMATION spawn(const std::string &args, DWORD flags = 0)
{
	std::string cmd = "\"" + self() + "\" " + args;
	STARTUPINFOA si{}; si.cb = sizeof si;
	PROCESS_INFORMATION pi{};

	if (!CreateProcessA(nullptr, &cmd[0], nullptr, nullptr, TRUE, flags, nullptr, nullptr, &si, &pi)) { SAY("CreateProcess failed: %lu\n", GetLastError()); }

	return pi;
}

// SDDL of the owner-only descriptor proposed for the pipe: SYSTEM and the user that runs px4, nobody else.
static std::string user_sid()
{
	HANDLE t; DWORD n = 0; std::string out;
	OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &t);
	GetTokenInformation(t, TokenUser, nullptr, 0, &n);
	std::vector<char> b(n);
	GetTokenInformation(t, TokenUser, b.data(), n, &n);
	char *s = nullptr;

	if (ConvertSidToStringSidA(reinterpret_cast<TOKEN_USER *>(b.data())->User.Sid, &s)) { out = s; LocalFree(s); }

	CloseHandle(t);
	return out;
}

struct Descriptor {
	SECURITY_ATTRIBUTES sa{sizeof(SECURITY_ATTRIBUTES), nullptr, FALSE};
	explicit Descriptor(const std::string &sddl) { ConvertStringSecurityDescriptorToSecurityDescriptorA(sddl.c_str(), SDDL_REVISION_1, &sa.lpSecurityDescriptor, nullptr); }
	~Descriptor() { LocalFree(sa.lpSecurityDescriptor); }
};

static HANDLE make_pipe(const char *name, SECURITY_ATTRIBUTES *sa, bool first, DWORD extra = 0, DWORD max = PIPE_UNLIMITED_INSTANCES)
{
	SetLastError(ERROR_SUCCESS);
	return CreateNamedPipeA(name, PIPE_ACCESS_DUPLEX | (first ? FILE_FLAG_FIRST_PIPE_INSTANCE : 0) | extra,
				PIPE_TYPE_BYTE | PIPE_READMODE_BYTE | PIPE_WAIT | PIPE_REJECT_REMOTE_CLIENTS, max, 4096, 4096, 0, sa);
}

static void test_pipe()
{
	const char *name = "\\\\.\\pipe\\px4-probe-pipe";
	Descriptor own("D:P(A;;GA;;;SY)(A;;GA;;;" + user_sid() + ")");
	SAY("pipe.user: %s\n", user_sid().c_str());
	HANDLE a = make_pipe(name, &own.sa, true); DWORD ea = GetLastError();
	SAY("pipe.create_first_with_descriptor: %s, GetLastError %lu\n", a != INVALID_HANDLE_VALUE ? "ok" : "FAILED", ea);
	HANDLE b = make_pipe(name, &own.sa, true); DWORD eb = GetLastError();
	SAY("pipe.second_server_with_FIRST_PIPE_INSTANCE: %s, GetLastError %lu\n", b != INVALID_HANDLE_VALUE ? "CREATED" : "refused", eb);

	if (b != INVALID_HANDLE_VALUE) { CloseHandle(b); }

	HANDLE c = make_pipe(name, &own.sa, false); DWORD ec = GetLastError();
	SAY("pipe.additional_instance: %s, GetLastError %lu\n", c != INVALID_HANDLE_VALUE ? "ok" : "FAILED", ec);
	PSECURITY_DESCRIPTOR sd = nullptr; PSID owner = nullptr; char *text = nullptr;

	if (GetSecurityInfo(a, SE_KERNEL_OBJECT, OWNER_SECURITY_INFORMATION | DACL_SECURITY_INFORMATION, &owner, nullptr, nullptr, nullptr, &sd) == ERROR_SUCCESS
	    && ConvertSecurityDescriptorToStringSecurityDescriptorA(sd, SDDL_REVISION_1, OWNER_SECURITY_INFORMATION | DACL_SECURITY_INFORMATION, &text, nullptr)) {
		SAY("pipe.descriptor: %s\n", text); LocalFree(text);
	}

	const char *dflt = "\\\\.\\pipe\\px4-probe-default";
	HANDLE d = make_pipe(dflt, nullptr, true);

	if (GetSecurityInfo(d, SE_KERNEL_OBJECT, OWNER_SECURITY_INFORMATION | DACL_SECURITY_INFORMATION, &owner, nullptr, nullptr, nullptr, &sd) == ERROR_SUCCESS
	    && ConvertSecurityDescriptorToStringSecurityDescriptorA(sd, SDDL_REVISION_1, OWNER_SECURITY_INFORMATION | DACL_SECURITY_INFORMATION, &text, nullptr)) {
		SAY("pipe.default_descriptor (nullptr attributes, as in #30204): %s\n", text); LocalFree(text);
	}

	const char *denied = "\\\\.\\pipe\\px4-probe-denied";
	Descriptor nobody("D:P(A;;GA;;;SY)");
	HANDLE e = make_pipe(denied, &nobody.sa, true);
	HANDLE f = CreateFileA(denied, GENERIC_READ | GENERIC_WRITE, 0, nullptr, OPEN_EXISTING, 0, nullptr);
	SAY("pipe.open_without_access: %s, GetLastError %lu\n", f != INVALID_HANDLE_VALUE ? "OPENED" : "refused", GetLastError());
	CloseHandle(a); CloseHandle(c); CloseHandle(d); CloseHandle(e);
}

// One request the way client and server would do it: words + '\0' one way, output + {0, status} back.
static void test_pipe_roundtrip()
{
	const char *name = "\\\\.\\pipe\\px4-probe-rt";
	Descriptor own("D:P(A;;GA;;;SY)(A;;GA;;;" + user_sid() + ")");
	HANDLE srv = make_pipe(name, &own.sa, true);
	std::string got; DWORD n = 0; char buf[4096]; unsigned long long bytes = 0;
	LARGE_INTEGER q0, q1, qf; QueryPerformanceFrequency(&qf); QueryPerformanceCounter(&q0);
	std::thread server([&] {
		const BOOL ok = ConnectNamedPipe(srv, nullptr) || GetLastError() == ERROR_PIPE_CONNECTED;
		SAY("roundtrip.connected: %d\n", ok);
		char c[256]; DWORD r = 0; ReadFile(srv, c, sizeof c, &r, nullptr);
		int fd = _open_osfhandle(reinterpret_cast<intptr_t>(srv), _O_BINARY);
		FILE *out = _fdopen(fd, "wb"); setvbuf(out, nullptr, _IONBF, 0);
		std::string line(100, 'x'); line += "\n";

		for (int i = 0; i < 100000; ++i) { fwrite(line.data(), 1, line.size(), out); }

		fwrite("\0\7", 1, 2, out); fflush(out);
		FlushFileBuffers(reinterpret_cast<HANDLE>(_get_osfhandle(fd)));
		fclose(out);
	});
	HANDLE cl = CreateFileA(name, GENERIC_READ | GENERIC_WRITE, 0, nullptr, OPEN_EXISTING, SECURITY_SQOS_PRESENT | SECURITY_IDENTIFICATION, nullptr);
	SAY("roundtrip.client_open: %s (%lu)\n", cl != INVALID_HANDLE_VALUE ? "ok" : "FAILED", GetLastError());
	WriteFile(cl, "uorb status", 12, &n, nullptr); char last[2] = {9, 9};

	while (ReadFile(cl, buf, sizeof buf, &n, nullptr) && n) { bytes += n; if (n >= 2) { memcpy(last, buf + n - 2, 2); } else { last[0] = last[1]; last[1] = buf[0]; } }

	const DWORD end = GetLastError(); server.join(); QueryPerformanceCounter(&q1);
	SAY("roundtrip.bytes: %llu of 10100002, last two bytes %d %d, end of stream error %lu, %.0f ms\n", bytes, last[0], last[1], end, 1000.0 * double(q1.QuadPart - q0.QuadPart) / double(qf.QuadPart));
	CloseHandle(cl);
}

// A client that goes away while the command runs: when does the server notice?
static void test_pipe_client_gone()
{
	const char *name = "\\\\.\\pipe\\px4-probe-gone";
	HANDLE srv = make_pipe(name, nullptr, true);
	PROCESS_INFORMATION pi = spawn("pipe_client_wait px4-probe-gone");
	ConnectNamedPipe(srv, nullptr); char b[64]; DWORD r = 0; ReadFile(srv, b, sizeof b, &r, nullptr);
	DWORD avail = 0; const BOOL alive = PeekNamedPipe(srv, nullptr, 0, nullptr, &avail, nullptr);
	SAY("client_gone.peek_while_connected: %d (%lu)\n", alive, alive ? 0 : GetLastError());
	TerminateProcess(pi.hProcess, 1); WaitForSingleObject(pi.hProcess, 5000);
	const BOOL dead = PeekNamedPipe(srv, nullptr, 0, nullptr, &avail, nullptr); const DWORD ed = GetLastError();
	const BOOL w = WriteFile(srv, "x", 1, &r, nullptr); const DWORD ew = GetLastError();
	SAY("client_gone.peek_after_kill: %d (error %lu); write: %d (error %lu)\n", dead, dead ? 0 : ed, w, w ? 0 : ew);
	CloseHandle(srv);
}

static int pipe_client_wait(const char *n)
{
	const std::string name = std::string("\\\\.\\pipe\\") + n; HANDLE h = INVALID_HANDLE_VALUE;

	for (int i = 0; i < 100 && h == INVALID_HANDLE_VALUE; ++i) { h = CreateFileA(name.c_str(), GENERIC_READ | GENERIC_WRITE, 0, nullptr, OPEN_EXISTING, 0, nullptr); if (h == INVALID_HANDLE_VALUE) { Sleep(20); } }

	DWORD w; WriteFile(h, "top", 4, &w, nullptr); Sleep(20000);
	return 0;
}

// What UNIX-domain sockets in the POSIX layer need from a pipe: data that was written before close() still arrives,
// a pending overlapped read reports the other side's end without polling, and a blocked writer does not block it.
static void test_pipe_semantics()
{
	const char *name = "\\\\.\\pipe\\px4-probe-sem"; char b[70000]; DWORD n = 0, total = 0; std::vector<char> data(60000, 'x');
	HANDLE srv = CreateNamedPipeA(name, PIPE_ACCESS_DUPLEX | FILE_FLAG_OVERLAPPED | FILE_FLAG_FIRST_PIPE_INSTANCE, PIPE_TYPE_BYTE | PIPE_WAIT | PIPE_REJECT_REMOTE_CLIENTS, PIPE_UNLIMITED_INSTANCES, 65536, 65536, 0, nullptr);
	OVERLAPPED c{}; c.hEvent = CreateEventA(nullptr, TRUE, FALSE, nullptr); ConnectNamedPipe(srv, &c); const DWORD ce = GetLastError();
	const DWORD before = WaitForSingleObject(c.hEvent, 100);
	HANDLE cl = CreateFileA(name, GENERIC_READ | GENERIC_WRITE, 0, nullptr, OPEN_EXISTING, SECURITY_SQOS_PRESENT | SECURITY_IDENTIFICATION, nullptr);
	const DWORD after = WaitForSingleObject(c.hEvent, 2000);
	SAY("semantics.accept_event: connect returns %lu (997 is pending), before a client %lu (258 is timeout), after %lu (0 is signalled)\n", ce, before, after);
	OVERLAPPED w{}; w.hEvent = CreateEventA(nullptr, TRUE, FALSE, nullptr); WriteFile(srv, data.data(), DWORD(data.size()), nullptr, &w); GetOverlappedResult(srv, &w, &n, TRUE);
	CloseHandle(srv); Sleep(300);                                            // the server has gone before the client reads its first byte
	while (ReadFile(cl, b, sizeof b, &n, nullptr) && n) { total += n; }
	SAY("semantics.read_after_server_close: %lu of 60000 bytes, then error %lu (109 is ERROR_BROKEN_PIPE)\n", total, GetLastError()); CloseHandle(cl);

	srv = CreateNamedPipeA(name, PIPE_ACCESS_DUPLEX | FILE_FLAG_OVERLAPPED | FILE_FLAG_FIRST_PIPE_INSTANCE, PIPE_TYPE_BYTE | PIPE_WAIT, PIPE_UNLIMITED_INSTANCES, 4096, 4096, 0, nullptr);
	ResetEvent(c.hEvent); ConnectNamedPipe(srv, &c); cl = CreateFileA(name, GENERIC_READ | GENERIC_WRITE, 0, nullptr, OPEN_EXISTING, 0, nullptr); WaitForSingleObject(c.hEvent, 2000);
	OVERLAPPED r{}; r.hEvent = CreateEventA(nullptr, TRUE, FALSE, nullptr); char one; ReadFile(srv, &one, 1, nullptr, &r);
	ResetEvent(w.hEvent); WriteFile(srv, data.data(), DWORD(data.size()), nullptr, &w);
	const DWORD wb = WaitForSingleObject(w.hEvent, 200), rb = WaitForSingleObject(r.hEvent, 0); CloseHandle(cl); const DWORD ra = WaitForSingleObject(r.hEvent, 2000); GetOverlappedResult(srv, &r, &n, FALSE); const DWORD re = GetLastError(); GetOverlappedResult(srv, &w, &n, FALSE); const DWORD we = GetLastError();
	SAY("semantics.peer_end: writer blocked %d, read pending %d; after the client closed: read signalled %d (error %lu), write error %lu\n", wb == WAIT_TIMEOUT, rb == WAIT_TIMEOUT, ra == WAIT_OBJECT_0, re, we); CloseHandle(srv);
}

static void test_afunix()
{
	WSADATA d; WSAStartup(MAKEWORD(2, 2), &d);
	SOCKET s = socket(AF_UNIX, SOCK_STREAM, 0);

	if (s == INVALID_SOCKET) { SAY("afunix.socket: refused, WSAGetLastError %d (10047 is WSAEAFNOSUPPORT)\n", WSAGetLastError()); return; }

	struct { unsigned short family; char path[108]; } a{}; a.family = AF_UNIX;
	char dir[MAX_PATH]; GetTempPathA(sizeof dir, dir); snprintf(a.path, sizeof a.path, "%spx4-probe.sock", dir); DeleteFileA(a.path);
	const int b = bind(s, reinterpret_cast<sockaddr *>(&a), sizeof a); const int e = b ? WSAGetLastError() : 0; const int l = listen(s, 5);
	SAY("afunix.socket: ok; bind %d (%d); listen %d; attributes 0x%lx\n", b, e, l, GetFileAttributesA(a.path));
	closesocket(s); SAY("afunix.file_left_after_close: %s\n", GetFileAttributesA(a.path) != INVALID_FILE_ATTRIBUTES ? "yes" : "no"); DeleteFileA(a.path);
}

// Two servers on one TCP port, as SO_REUSEADDR allows and SO_EXCLUSIVEADDRUSE does not.
static void test_tcp()
{
	WSADATA d; WSAStartup(MAKEWORD(2, 2), &d);

	for (int opt : {SO_REUSEADDR, SO_EXCLUSIVEADDRUSE}) {
		SOCKET s[2]; int r[2], e[2]; int one = 1; sockaddr_in a{}; a.sin_family = AF_INET; a.sin_addr.s_addr = htonl(INADDR_LOOPBACK); a.sin_port = htons(14699);

		for (int i = 0; i < 2; ++i) { s[i] = socket(AF_INET, SOCK_STREAM, 0); setsockopt(s[i], SOL_SOCKET, opt, reinterpret_cast<char *>(&one), sizeof one); r[i] = bind(s[i], reinterpret_cast<sockaddr *>(&a), sizeof a); e[i] = r[i] ? WSAGetLastError() : 0; if (!r[i]) { listen(s[i], 5); } }

		SAY("tcp.%s: first bind %s, second bind on the same port %s (%d)\n", opt == SO_REUSEADDR ? "SO_REUSEADDR" : "SO_EXCLUSIVEADDRUSE", r[0] ? "failed" : "ok", r[1] ? "refused" : "ALSO SUCCEEDS", e[1]);
		closesocket(s[0]); closesocket(s[1]);
	}
}

// Who holds "instance 0"? Mutex and byte-range lock, with a holder that is killed.
static void test_lock()
{
	PROCESS_INFORMATION pi = spawn("hold_lock"); Sleep(1500);
	HANDLE m = OpenMutexA(SYNCHRONIZE, FALSE, "Local\\px4-probe-lock"); SAY("lock.mutex_seen_while_held: %d\n", m != nullptr); if (m) { CloseHandle(m); }
	SetLastError(0); m = CreateMutexA(nullptr, FALSE, "Local\\px4-probe-lock"); SAY("lock.create_existing_mutex: handle %d, GetLastError %lu (183 is ERROR_ALREADY_EXISTS)\n", m != nullptr, GetLastError()); if (m) { CloseHandle(m); }
	char path[MAX_PATH]; GetTempPathA(sizeof path, path); strcat(path, "px4-probe-lockfile");
	auto try_file = [&](const char *when) {
		HANDLE f = CreateFileA(path, GENERIC_READ | GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr, OPEN_ALWAYS, 0, nullptr); OVERLAPPED o{};
		const BOOL got = LockFileEx(f, LOCKFILE_EXCLUSIVE_LOCK | LOCKFILE_FAIL_IMMEDIATELY, 0, 1, 0, &o);
		SAY("lock.file_lock_%s: %s (%lu)\n", when, got ? "acquired" : "refused", got ? 0 : GetLastError()); CloseHandle(f);
	};
	try_file("while_held"); SAY("lock.delete_held_file: %d (%lu)\n", DeleteFileA(path), GetLastError());
	TerminateProcess(pi.hProcess, 9); WaitForSingleObject(pi.hProcess, 5000);
	m = OpenMutexA(SYNCHRONIZE, FALSE, "Local\\px4-probe-lock"); SAY("lock.mutex_seen_after_kill: %d\n", m != nullptr); if (m) { CloseHandle(m); }
	try_file("after_kill"); DeleteFileA(path);
}

static int hold_lock()
{
	CreateMutexA(nullptr, FALSE, "Local\\px4-probe-lock"); char path[MAX_PATH]; GetTempPathA(sizeof path, path); strcat(path, "px4-probe-lockfile");
	HANDLE f = CreateFileA(path, GENERIC_READ | GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr, OPEN_ALWAYS, 0, nullptr); OVERLAPPED o{};
	LockFileEx(f, LOCKFILE_EXCLUSIVE_LOCK, 0, 1, 0, &o); Sleep(20000); return 0;
}

static void test_crt()
{
	int nul = _open("NUL", _O_RDWR); SAY("crt.isatty_of_NUL: %d\n", _isatty(nul));
	int p[2]; _pipe(p, 4096, _O_BINARY); SAY("crt.isatty_of_pipe: %d\n", _isatty(p[0]));
	HANDLE before = GetStdHandle(STD_INPUT_HANDLE); int saved = _dup(0); int r = _dup2(p[0], 0); HANDLE after = GetStdHandle(STD_INPUT_HANDLE);
	SAY("crt.dup2_onto_0: returns %d; GetStdHandle(STD_INPUT_HANDLE) %s\n", r, before == after ? "unchanged" : "now names the new handle"); if (saved >= 0) { _dup2(saved, 0); }
	FILE *f = _fdopen(p[1], "wb"); setvbuf(f, nullptr, _IOLBF, 512); fputs("line\n", f); DWORD n = 0; PeekNamedPipe(reinterpret_cast<HANDLE>(_get_osfhandle(p[0])), nullptr, 0, nullptr, &n, nullptr);
	SAY("crt.IOLBF_line_visible_without_fflush: %s\n", n ? "yes" : "no");
}

// #27297's interpreter captures "$(param show -q X)" through tmpfile(). msvcrt.dll creates that file in the root folder.
static void test_tmpfile()
{
	errno = 0; FILE *f = tmpfile(); BOOL admin = FALSE; SID_IDENTIFIER_AUTHORITY nt = SECURITY_NT_AUTHORITY; PSID g = nullptr;
	AllocateAndInitializeSid(&nt, 2, SECURITY_BUILTIN_DOMAIN_RID, DOMAIN_ALIAS_RID_ADMINS, 0, 0, 0, 0, 0, 0, &g); CheckTokenMembership(nullptr, g, &admin);
	SAY("tmpfile.%s: %s (errno %d)\n", admin ? "administrator" : "standard_user", f ? "ok" : "NULL", errno); if (f) { fclose(f); }
}

// Runs "winprobe <test>" with the rights of a standard user, also when this process is elevated (as on a CI runner).
static int as_standard_user(const std::string &test)
{
	SAFER_LEVEL_HANDLE level = nullptr; HANDLE token = nullptr;

	if (!SaferCreateLevel(SAFER_SCOPEID_USER, SAFER_LEVELID_NORMALUSER, SAFER_LEVEL_OPEN, &level, nullptr) || !SaferComputeTokenFromLevel(level, nullptr, &token, 0, nullptr)) { SAY("standard_user: no token, error %lu\n", GetLastError()); return 1; }

	std::string cmd = "\"" + self() + "\" " + test; STARTUPINFOA si{}; si.cb = sizeof si; PROCESS_INFORMATION pi{};

	if (!CreateProcessAsUserA(token, nullptr, &cmd[0], nullptr, nullptr, TRUE, 0, nullptr, nullptr, &si, &pi)) { SAY("standard_user: CreateProcessAsUser error %lu\n", GetLastError()); return 1; }

	WaitForSingleObject(pi.hProcess, 30000); return 0;
}

static volatile LONG g_ctrl = -1;
static BOOL WINAPI on_ctrl(DWORD t) { g_ctrl = LONG(t); return TRUE; }

// Needs a console on stdout. Reports to the file named in argv.
static int test_console(int argc, char **argv)
{
	if (argc > 2) { g_report = fopen(argv[2], "w"); }

	HANDLE o = GetStdHandle(STD_OUTPUT_HANDLE), i = GetStdHandle(STD_INPUT_HANDLE); DWORD m = 0, mi = 0;
	SAY("console.isatty: stdin %d, stdout %d\n", _isatty(0), _isatty(1));
	SAY("console.mode: stdout %d 0x%lx", GetConsoleMode(o, &m), m); SAY(", stdin %d 0x%lx\n", GetConsoleMode(i, &mi), mi);
	const BOOL set = SetConsoleMode(o, m | ENABLE_PROCESSED_OUTPUT | ENABLE_VIRTUAL_TERMINAL_PROCESSING); const DWORD e = GetLastError(); DWORD m2 = 0; GetConsoleMode(o, &m2);
	SAY("console.enable_vt: %d (error %lu), mode is now 0x%lx\n", set, set ? 0 : e, m2);
	CONSOLE_SCREEN_BUFFER_INFO a{}, b{}; DWORD w; GetConsoleScreenBufferInfo(o, &a); WriteFile(o, "\x1b[0m", 4, &w, nullptr); GetConsoleScreenBufferInfo(o, &b);
	SAY("console.vt_probe: writing ESC[0m moves the cursor by %d columns (0: the sequence is processed)\n", b.dwCursorPosition.X - a.dwCursorPosition.X);
	WriteFile(o, "\r\nA\x1b[31mred\x1b[0mB\r\n", 18, &w, nullptr);
	CONSOLE_SCREEN_BUFFER_INFO c{}; GetConsoleScreenBufferInfo(o, &c); SetConsoleTextAttribute(o, FOREGROUND_RED); WriteFile(o, "attr", 4, &w, nullptr); SetConsoleTextAttribute(o, c.wAttributes); WriteFile(o, "\r\n", 2, &w, nullptr);
	SetConsoleCtrlHandler(on_ctrl, TRUE); SAY("console.waiting_for_ctrl_c\n");

	for (int k = 0; k < 100 && g_ctrl < 0; ++k) { Sleep(50); }

	SAY("console.ctrl_event: %ld (0 is CTRL_C_EVENT, -1 none within 5 s)\n", g_ctrl);
	SetConsoleMode(o, m); return 0;
}

// A shell loop that reads the console and is ended by "exit" or by Ctrl+C while a read is pending.
static BOOL WINAPI exit_on_ctrl(DWORD) { ExitProcess(3); }

static int console_read()
{
	SetConsoleCtrlHandler(exit_on_ctrl, TRUE); HANDLE i = GetStdHandle(STD_INPUT_HANDLE); char b[128]; DWORD n = 0;

	for (;;) { SAY("probe> "); if (!ReadFile(i, b, sizeof b, &n, nullptr) || !n) { return 4; } if (!strncmp(b, "exit", 4)) { return 0; } SAY("got %lu bytes\n", n); }
}

// Closing the console window. The child needs 1 s to finish after the event. It returns TRUE from the handler at once
// ("return"), or keeps the handler waiting until it is done ("wait").
static HANDLE g_done, g_event; static bool g_wait;
static BOOL WINAPI on_close(DWORD) { SetEvent(g_event); if (g_wait) { WaitForSingleObject(g_done, INFINITE); } return TRUE; }

static int close_child(const char *how, const char *file)
{
	g_wait = !strcmp(how, "wait"); g_done = CreateEventA(nullptr, TRUE, FALSE, nullptr); g_event = CreateEventA(nullptr, TRUE, FALSE, nullptr);
	SetConsoleCtrlHandler(on_close, TRUE); FILE *f = fopen(file, "w"); fputs("started\n", f); fflush(f);
	WaitForSingleObject(g_event, 20000); fputs("event\n", f); fflush(f); Sleep(1000); fputs("clean end\n", f); fflush(f); SetEvent(g_done); return 0;
}

static int close_test()
{
	for (const char *how : {"return", "wait"}) {
		char dir[MAX_PATH]; GetTempPathA(sizeof dir, dir); const std::string file = std::string(dir) + "px4-probe-close-" + how + ".txt"; DeleteFileA(file.c_str());
		PROCESS_INFORMATION pi = spawn(std::string("close_child ") + how + " \"" + file + "\"", CREATE_NEW_CONSOLE); Sleep(2000);
		FreeConsole(); AttachConsole(pi.dwProcessId); HWND w = GetConsoleWindow(); FreeConsole(); AttachConsole(ATTACH_PARENT_PROCESS);
		const BOOL sent = PostMessageA(w, WM_CLOSE, 0, 0); WaitForSingleObject(pi.hProcess, 8000); DWORD code = 0; GetExitCodeProcess(pi.hProcess, &code);
		char b[256] = {}; if (FILE *f = fopen(file.c_str(), "r")) { size_t n = fread(b, 1, sizeof b - 1, f); b[n] = 0; fclose(f); }
		for (char *c = b; *c; ++c) { if (*c == '\n' || *c == '\r') { *c = ' '; } }
		SAY("close.handler_%s: window %d, message sent %d, exit 0x%lx, child wrote: %s\n", how, w != nullptr, sent, code, b);
	}

	return 0;
}

int main(int argc, char **argv)
{
	const std::string t = argc > 1 ? argv[1] : "all";

	if (t == "hold_lock") { return hold_lock(); }
	if (t == "pipe_client_wait") { return pipe_client_wait(argv[2]); }
	if (t == "console") { return test_console(argc, argv); }
	if (t == "console_read") { return console_read(); }
	if (t == "close_child") { return close_child(argv[2], argv[3]); }
	if (t == "close_test") { return close_test(); }
	if (t == "as_standard_user") { return as_standard_user(argc > 2 ? argv[2] : "tmpfile"); }

	struct { const char *n; void (*f)(); } tests[] = {{"pipe", test_pipe}, {"roundtrip", test_pipe_roundtrip}, {"client_gone", test_pipe_client_gone}, {"semantics", test_pipe_semantics}, {"afunix", test_afunix}, {"tcp", test_tcp}, {"lock", test_lock}, {"crt", test_crt}, {"tmpfile", test_tmpfile}};

	for (auto &x : tests) { if (t == "all" || t == x.n) { x.f(); } }

	return 0;
}
