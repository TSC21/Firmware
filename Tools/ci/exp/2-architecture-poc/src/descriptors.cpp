// One descriptor space: the C runtime's. A socket or pipe occupies a C runtime slot through a placeholder
// handle on NUL without access rights, and a side table says what the number really is. So a number is
// always the lowest free one, two objects can never share it, and code that bypasses the layer fails
// with EBADF instead of touching another object. No undocumented C runtime internals are used.
#include <winsock2.h>
#include <ws2tcpip.h>
#include <mswsock.h>
#include <windows.h>
#include <errno.h>
#include <fcntl.h>
#include <io.h>
#include <stdlib.h>
#include <atomic>
#include <string>
#include <vector>
#include <px4_posix_abi.h>

namespace
{
enum { P_NONBLOCK = 0x100000, P_CLOEXEC = 0x200000, P_DIRECTORY = 0x400000, P_ACCMODE = 3, P_APPEND = 8 };
enum class Kind { file, socket, pipe };

struct Object {
	std::atomic<int> refs{1};
	Kind kind{Kind::file};
	SOCKET sock{INVALID_SOCKET};
	HANDLE handle{INVALID_HANDLE_VALUE};
	std::atomic<int> flags{0};
	std::atomic<long> rcv_ms{-1}, snd_ms{-1};
	void release()
	{
		if (refs.fetch_sub(1) == 1) {
			if (kind == Kind::socket) { closesocket(sock); }

			if (kind == Kind::pipe) { CloseHandle(handle); }

			delete this;
		}
	}
};
constexpr int kMax = 8192;
Object *table[kMax];
SRWLOCK lock = SRWLOCK_INIT;

struct Ref {
	Object *o{nullptr};
	explicit Ref(int fd)
	{
		AcquireSRWLockShared(&lock);

		if (fd >= 0 && fd < kMax && table[fd]) { o = table[fd]; o->refs.fetch_add(1); }

		ReleaseSRWLockShared(&lock);

		if (!o) { errno = EBADF; }
	}
	~Ref() { if (o) { int e = errno; o->release(); errno = e; } }
	explicit operator bool() const { return o != nullptr; }
	Object *operator->() const { return o; }
};

int win_errno(DWORD e)
{
	switch (e) {
	case ERROR_FILE_NOT_FOUND: case ERROR_PATH_NOT_FOUND: case ERROR_INVALID_NAME: return ENOENT;

	case ERROR_ACCESS_DENIED: case ERROR_SHARING_VIOLATION: return EACCES;

	case ERROR_FILE_EXISTS: case ERROR_ALREADY_EXISTS: return EEXIST;

	case ERROR_NO_DATA: case ERROR_BROKEN_PIPE: return EPIPE;

	case ERROR_INVALID_HANDLE: return EBADF;

	default: return EIO;
	}
}
int wsa_errno(int e)
{
	switch (e) {
	case WSAEWOULDBLOCK: return EAGAIN;

	case WSAESHUTDOWN: case WSAECONNABORTED: return EPIPE;

	case WSAEBADF: case WSAENOTSOCK: return EBADF;

	case WSAEACCES: return EACCES;

	case WSAEFAULT: return EFAULT;

	case WSAEINVAL: return EINVAL;

	case WSAEADDRINUSE: return EADDRINUSE;

	case WSAECONNREFUSED: return ECONNREFUSED;

	case WSAEMSGSIZE: return EMSGSIZE;

	case WSAENOPROTOOPT: return ENOPROTOOPT;

	case WSAENOTCONN: return ENOTCONN;

	default: return EIO;
	}
}
int fail(int e) { errno = e; return -1; }
int wsa_fail() { return fail(wsa_errno(WSAGetLastError())); }

struct Winsock { Winsock() { WSADATA d; WSAStartup(MAKEWORD(2, 2), &d); } };
void winsock() { static Winsock w; }

int install(Object *o, HANDLE own = INVALID_HANDLE_VALUE)
{
	// files keep their real handle in the slot, so fdopen() and the C runtime work on them
	HANDLE h = own != INVALID_HANDLE_VALUE ? own : CreateFileW(L"NUL", 0, 7, nullptr, OPEN_EXISTING, 0, nullptr);
	const int fd = _open_osfhandle(reinterpret_cast<intptr_t>(h), _O_BINARY | _O_NOINHERIT | (o->flags & P_APPEND ? _O_APPEND : 0));

	if (fd < 0) { CloseHandle(h); o->release(); return fail(EMFILE); }

	AcquireSRWLockExclusive(&lock);
	table[fd] = o;
	ReleaseSRWLockExclusive(&lock);
	return fd;
}
long long now_us()
{
	static LARGE_INTEGER f = [] { LARGE_INTEGER x; QueryPerformanceFrequency(&x); return x; }();
	LARGE_INTEGER c;
	QueryPerformanceCounter(&c);
	return c.QuadPart / f.QuadPart * 1000000 + c.QuadPart % f.QuadPart * 1000000 / f.QuadPart;
}
// sockets are non-blocking inside the layer; blocking, O_NONBLOCK, MSG_DONTWAIT and timeouts live here
bool wait_socket(Object *o, short events, bool once, long limit_ms)
{
	if (once) { return false; }

	WSAPOLLFD p{o->sock, events, 0};
	return WSAPoll(&p, 1, limit_ms < 0 ? -1 : static_cast<int>(limit_ms)) > 0;
}
std::wstring widen(const char *s)
{
	std::wstring w(MultiByteToWideChar(CP_UTF8, 0, s, -1, nullptr, 0), L'\0');
	MultiByteToWideChar(CP_UTF8, 0, s, -1, &w[0], static_cast<int>(w.size()));
	w.pop_back();
	return w;
}
} // namespace

extern "C" int px4_posix_open(const char *path, int flags, int mode)
{
	if (!path) { return fail(EFAULT); }

	const int acc = flags & P_ACCMODE;
	const DWORD access = (acc == 0 ? GENERIC_READ : acc == 1 ? GENERIC_WRITE : GENERIC_READ | GENERIC_WRITE);
	const DWORD how = (flags & _O_CREAT) ? ((flags & _O_EXCL) ? CREATE_NEW : (flags & _O_TRUNC) ? CREATE_ALWAYS : OPEN_ALWAYS)
			  : (flags & _O_TRUNC) ? TRUNCATE_EXISTING : OPEN_EXISTING;
	const std::wstring w = strcmp(path, "/dev/null") == 0 ? L"NUL" : widen(path);
	HANDLE h = CreateFileW(w.c_str(), access, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr, how,
			       (mode & 0200) || !(flags & _O_CREAT) ? FILE_ATTRIBUTE_NORMAL : FILE_ATTRIBUTE_READONLY, nullptr);

	if (h == INVALID_HANDLE_VALUE) { return fail(win_errno(GetLastError())); }

	Object *o = new Object;
	o->flags = flags & (P_ACCMODE | P_APPEND | P_NONBLOCK | P_CLOEXEC);
	return install(o, h);
}
extern "C" int px4_posix_close(int fd)
{
	AcquireSRWLockExclusive(&lock);
	Object *o = (fd >= 0 && fd < kMax) ? table[fd] : nullptr;

	if (o) { table[fd] = nullptr; }

	ReleaseSRWLockExclusive(&lock);

	if (!o) { return fail(EBADF); } // the real layer asks the C runtime for descriptors that fopen() made

	_close(fd); // frees the slot; for a socket or pipe this closes only the placeholder
	o->release();
	return 0;
}
extern "C" int px4_posix_dup(int fd, int wanted)
{
	Ref r(fd);

	if (!r) { return -1; }

	if (fd == wanted) { return fd; }

	if (wanted >= 0) { px4_posix_close(wanted); }

	const int n = wanted < 0 ? _dup(fd) : (_dup2(fd, wanted) == 0 ? wanted : -1);

	if (n < 0) { return -1; }

	r->refs.fetch_add(1);
	AcquireSRWLockExclusive(&lock);
	table[n] = r.o;
	ReleaseSRWLockExclusive(&lock);
	return n;
}
extern "C" int px4_posix_pipe(int fds[2], int flags)
{
	if (flags & ~(P_NONBLOCK | P_CLOEXEC)) { return fail(EINVAL); }

	HANDLE h[2];

	if (!CreatePipe(&h[0], &h[1], nullptr, 65536)) { return fail(win_errno(GetLastError())); }

	for (int i = 0; i < 2; i++) {
		Object *o = new Object;
		o->kind = Kind::pipe; o->handle = h[i]; o->flags = i | (flags & (P_NONBLOCK | P_CLOEXEC));

		if ((fds[i] = install(o)) < 0) { if (i) { px4_posix_close(fds[0]); } else { CloseHandle(h[1]); } return -1; }
	}

	return 0;
}
extern "C" int px4_posix_fcntl(int fd, int cmd, long long arg)
{
	Ref r(fd);

	if (!r) { return -1; }

	switch (cmd) {
	case 1: return (r->flags & P_CLOEXEC) ? 1 : 0;

	case 2: r->flags = (r->flags & ~P_CLOEXEC) | ((arg & 1) ? P_CLOEXEC : 0); return 0;

	case 3: return r->flags & ~P_CLOEXEC;

	case 4: r->flags = (r->flags & ~(P_NONBLOCK | P_APPEND)) | (static_cast<int>(arg) & (P_NONBLOCK | P_APPEND)); return 0;

	default: return fail(EINVAL);
	}
}
extern "C" int px4_posix_unlink(const char *path)
{
	HANDLE h = CreateFileW(widen(path).c_str(), DELETE, 7, nullptr, OPEN_EXISTING, FILE_FLAG_OPEN_REPARSE_POINT | FILE_FLAG_BACKUP_SEMANTICS, nullptr);

	if (h == INVALID_HANDLE_VALUE) { return fail(win_errno(GetLastError())); }

	struct { DWORD Flags; } info = {0x1 | 0x2 | 0x10}; // DELETE, POSIX_SEMANTICS, IGNORE_READONLY_ATTRIBUTE
	const BOOL ok = SetFileInformationByHandle(h, static_cast<FILE_INFO_BY_HANDLE_CLASS>(21), &info, sizeof(info));
	const DWORD e = GetLastError();
	CloseHandle(h);
	return ok ? 0 : fail(win_errno(e));
}
static long long pipe_ready(Object *o)
{
	DWORD n = 0;
	return PeekNamedPipe(o->handle, nullptr, 0, nullptr, &n, nullptr) ? n : -1;
}
extern "C" long long px4_posix_recvfrom(int fd, void *buf, size_t len, int flags, void *from, unsigned *fromlen)
{
	Ref r(fd);

	if (!r) { return -1; }

	if (r->kind != Kind::socket) { return fail(ENOTSOCK); }

	const bool once = (flags & P_NONBLOCK) || (r->flags & P_NONBLOCK);

	for (;;) {
		int l = fromlen ? static_cast<int>(*fromlen) : 0;
		const int n = ::recvfrom(r->sock, static_cast<char *>(buf), len > INT_MAX ? INT_MAX : static_cast<int>(len),
					 flags & ~P_NONBLOCK, static_cast<sockaddr *>(from), from ? &l : nullptr);

		if (n >= 0) { if (fromlen) { *fromlen = l; } return n; }

		const int e = WSAGetLastError();

		if (e == WSAEMSGSIZE) { if (fromlen) { *fromlen = l; } return static_cast<long long>(len); } // POSIX: the excess is dropped

		if (e != WSAEWOULDBLOCK) { return fail(wsa_errno(e)); }

		if (!wait_socket(r.o, POLLIN, once, r->rcv_ms)) { return fail(EAGAIN); }
	}
}
extern "C" long long px4_posix_sendto(int fd, const void *buf, size_t len, int flags, const void *to, unsigned tolen)
{
	Ref r(fd);

	if (!r) { return -1; }

	if (r->kind != Kind::socket) { return fail(ENOTSOCK); }

	const bool once = (flags & P_NONBLOCK) || (r->flags & P_NONBLOCK);

	for (;;) {
		const int n = ::sendto(r->sock, static_cast<const char *>(buf), static_cast<int>(len), flags & ~P_NONBLOCK,
				       static_cast<const sockaddr *>(to), static_cast<int>(tolen));

		if (n >= 0) { return n; }

		if (WSAGetLastError() != WSAEWOULDBLOCK) { return wsa_fail(); }

		if (!wait_socket(r.o, POLLOUT, once, r->snd_ms)) { return fail(EAGAIN); }
	}
}
extern "C" long long px4_posix_read(int fd, void *buf, size_t count)
{
	Ref r(fd);

	if (!r) { return -1; }

	if ((r->flags & P_ACCMODE) == 1) { return fail(EBADF); }

	if (r->kind == Kind::socket) { return px4_posix_recvfrom(fd, buf, count, 0, nullptr, nullptr); }

	if (count > INT_MAX) { count = INT_MAX; }

	if (r->kind == Kind::file) { return _read(fd, buf, static_cast<unsigned>(count)); }

	if ((r->flags & P_NONBLOCK) && pipe_ready(r.o) == 0) { return fail(EAGAIN); }

	DWORD n = 0;

	if (!ReadFile(r->handle, buf, static_cast<DWORD>(count), &n, nullptr)) { return GetLastError() == ERROR_BROKEN_PIPE ? 0 : fail(win_errno(GetLastError())); }

	return n;
}
extern "C" long long px4_posix_write(int fd, const void *buf, size_t count)
{
	Ref r(fd);

	if (!r) { return -1; }

	if ((r->flags & P_ACCMODE) == 0) { return fail(EBADF); }

	if (r->kind == Kind::socket) { return px4_posix_sendto(fd, buf, count, 0, nullptr, 0); }

	if (count > INT_MAX) { count = INT_MAX; }

	if (r->kind == Kind::file) { return _write(fd, buf, static_cast<unsigned>(count)); }

	DWORD n = 0;
	return WriteFile(r->handle, buf, static_cast<DWORD>(count), &n, nullptr) ? static_cast<long long>(n) : fail(win_errno(GetLastError()));
}
extern "C" int px4_posix_socket(int domain, int type, int protocol)
{
	winsock();
	const SOCKET s = WSASocketW(domain, type & 0xff, protocol, nullptr, 0, WSA_FLAG_OVERLAPPED | WSA_FLAG_NO_HANDLE_INHERIT);

	if (s == INVALID_SOCKET) { return wsa_fail(); }

	u_long on = 1;
	ioctlsocket(s, FIONBIO, &on);

	if ((type & 0xff) == SOCK_DGRAM) {
		// Linux reports no ICMP error on an unconnected UDP socket; Windows does unless told not to
		BOOL off = FALSE; DWORD got = 0;
		WSAIoctl(s, SIO_UDP_CONNRESET, &off, sizeof(off), nullptr, 0, &got, nullptr, nullptr);
	}

	Object *o = new Object;
	o->kind = Kind::socket; o->sock = s; o->flags = 2 | (type & (P_NONBLOCK | P_CLOEXEC));
	return install(o);
}
extern "C" int px4_posix_bind(int fd, const void *a, unsigned l)
{
	Ref r(fd);
	return !r ? -1 : r->kind != Kind::socket ? fail(ENOTSOCK) : ::bind(r->sock, static_cast<const sockaddr *>(a), static_cast<int>(l)) ? wsa_fail() : 0;
}
extern "C" int px4_posix_connect(int fd, const void *a, unsigned l)
{
	Ref r(fd);

	if (!r) { return -1; }

	if (::connect(r->sock, static_cast<const sockaddr *>(a), static_cast<int>(l)) == 0) { return 0; }

	if (WSAGetLastError() != WSAEWOULDBLOCK) { return wsa_fail(); }

	if (r->flags & P_NONBLOCK) { return fail(EINPROGRESS); }

	wait_socket(r.o, POLLOUT, false, -1);
	int e = 0, n = sizeof(e);
	getsockopt(r->sock, SOL_SOCKET, SO_ERROR, reinterpret_cast<char *>(&e), &n);
	return e ? fail(wsa_errno(e)) : 0;
}
extern "C" int px4_posix_getsockname(int fd, void *a, unsigned *l)
{
	Ref r(fd);

	if (!r) { return -1; }

	int n = static_cast<int>(*l);

	if (::getsockname(r->sock, static_cast<sockaddr *>(a), &n)) { return wsa_fail(); }

	*l = static_cast<unsigned>(n);
	return 0;
}
extern "C" int px4_posix_setsockopt(int fd, int level, int name, const void *v, unsigned l)
{
	Ref r(fd);

	if (!r) { return -1; }

	if (level == SOL_SOCKET && (name == SO_RCVTIMEO || name == SO_SNDTIMEO)) {
		struct { long long sec; long usec; } const *t = static_cast<decltype(t)>(v);

		if (l != sizeof(*t)) { return fail(EINVAL); }

		const long ms = (t->sec == 0 && t->usec == 0) ? -1 : static_cast<long>(t->sec * 1000 + (t->usec + 999) / 1000);
		(name == SO_RCVTIMEO ? r->rcv_ms : r->snd_ms) = ms;
		return 0;
	}

	return ::setsockopt(r->sock, level, name, static_cast<const char *>(v), static_cast<int>(l)) ? wsa_fail() : 0;
}
extern "C" int px4_posix_poll(void *v, unsigned long count, int timeout)
{
	struct Entry { int fd; short events; short revents; } *fds = static_cast<Entry *>(v);
	const long long deadline = now_us() + timeout * 1000LL;

	for (;;) {
		int ready = 0; bool only_sockets = true; std::vector<WSAPOLLFD> socks; std::vector<unsigned long> at;

		for (unsigned long i = 0; i < count; i++) {
			fds[i].revents = 0;

			if (fds[i].fd < 0) { continue; }

			Ref r(fds[i].fd);

			if (!r) { fds[i].revents = 0x20; ready++; continue; }

			if (r->kind == Kind::socket) {
				socks.push_back({r->sock, static_cast<SHORT>(((fds[i].events & 1) ? POLLIN : 0) | ((fds[i].events & 4) ? POLLOUT : 0)), 0});
				at.push_back(i);
				continue;
			}

			only_sockets = false;
			short ev = fds[i].events & 5;

			if (r->kind == Kind::pipe && (r->flags & P_ACCMODE) == 0) {
				const long long n = pipe_ready(r.o);
				ev = n > 0 ? (fds[i].events & 1) : 0;

				if (n < 0) { ev |= 0x10; }
			}

			fds[i].revents = ev;
			ready += ev != 0;
		}

		int wait = 0;

		if (only_sockets && ready == 0) {
			const long long left = deadline - now_us();
			wait = timeout < 0 ? -1 : left <= 0 ? 0 : static_cast<int>((left + 999) / 1000);
		}

		if (!socks.empty()) {
			WSAPoll(socks.data(), static_cast<ULONG>(socks.size()), wait);

			for (size_t k = 0; k < socks.size(); k++) {
				const SHORT s = socks[k].revents;
				const short ev = static_cast<short>(((s & POLLIN) ? 1 : 0) | ((s & POLLOUT) ? 4 : 0) | ((s & POLLERR) ? 8 : 0) | ((s & POLLHUP) ? 0x10 : 0));
				fds[at[k]].revents = ev;
				ready += ev != 0;
			}
		}

		if (ready || timeout == 0 || (timeout > 0 && now_us() >= deadline)) { return ready; }

		if (!only_sockets || socks.empty()) { Sleep(1); } // the real layer waits on overlapped pipe events
	}
}

// errno instead of a dead process for bad arguments, set before any constructor runs in the real layer
static void quiet(const wchar_t *, const wchar_t *, const wchar_t *, unsigned, uintptr_t) {}
static const auto handler = _set_invalid_parameter_handler(quiet);
