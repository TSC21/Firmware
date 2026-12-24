// Third-party code that speaks Winsock and knows nothing about the layer, linked into the same program.
#ifdef _WIN32
#include <winsock2.h>
#include <ws2tcpip.h>
int third_party_uses_winsock()
{
	SOCKET s = socket(AF_INET, SOCK_DGRAM, 0);
	sockaddr_in a{};
	a.sin_family = AF_INET;
	a.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
	int n = sizeof(a);
	const bool ok = s != INVALID_SOCKET && bind(s, reinterpret_cast<sockaddr *>(&a), n) == 0
			&& getsockname(s, reinterpret_cast<sockaddr *>(&a), &n) == 0
			&& sendto(s, "x", 1, 0, reinterpret_cast<sockaddr *>(&a), n) == 1;
	char c = 0;
	const bool got = ok && recv(s, &c, 1, 0) == 1 && c == 'x';
	closesocket(s);
	return got ? 0 : 1;
}
#else
int third_party_uses_winsock() { return 0; }
#endif
