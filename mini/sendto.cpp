#include <arpa/inet.h>
#include <cerrno>
#include <cstdio>
#include <cstring>
#include <initializer_list>
#include <sys/socket.h>
int main()
{
	char on_stack = 0; static char in_data = 0;
	int fd = socket(AF_INET, SOCK_DGRAM, 0);
	sockaddr_in to{}; to.sin_family = AF_INET; to.sin_port = htons(9); to.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
	for (char *data : {&on_stack, &in_data}) {
		errno = 0; long n = sendto(fd, data, size_t{1} << 32, 0, reinterpret_cast<sockaddr *>(&to), sizeof(to));
		printf("%s:%ld:%s ", data == &on_stack ? "stack" : "static", n, strerror(errno));
	}
	puts("");
}
