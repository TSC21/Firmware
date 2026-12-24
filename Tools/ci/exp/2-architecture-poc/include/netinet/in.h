#pragma once
#include <stdint.h>
#include <sys/socket.h>
typedef uint32_t in_addr_t;
typedef uint16_t in_port_t;
struct in_addr { in_addr_t s_addr; };
struct sockaddr_in { sa_family_t sin_family; in_port_t sin_port; struct in_addr sin_addr; char sin_zero[8]; };
#define INADDR_LOOPBACK 0x7f000001u
PX4_POSIX_API_BEGIN
PX4_POSIX_FN uint32_t htonl(uint32_t v) { return (v << 24) | ((v & 0xff00u) << 8) | ((v >> 8) & 0xff00u) | (v >> 24); }
PX4_POSIX_FN uint16_t htons(uint16_t v) { return (uint16_t)((v << 8) | (v >> 8)); }
PX4_POSIX_API_END
