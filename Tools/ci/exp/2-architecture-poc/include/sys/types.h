#pragma once
#include <stddef.h>
#include <stdint.h>
#ifdef _MSC_VER
#include <../ucrt/sys/types.h> /* _dev_t, _ino_t and _off_t for <sys/stat.h>; the POSIX names stay ours */
#endif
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
