#pragma once
#include <stddef.h>
#include <stdint.h>
typedef long long off_t;
#ifndef _SSIZE_T_DEFINED
#define _SSIZE_T_DEFINED
typedef long long ssize_t;
#endif
typedef int pid_t;
typedef unsigned short mode_t;
typedef unsigned int uid_t;
typedef unsigned int gid_t;
typedef unsigned int useconds_t;
#ifndef _CLOCKID_T
#define _CLOCKID_T
typedef int clockid_t;
#endif
