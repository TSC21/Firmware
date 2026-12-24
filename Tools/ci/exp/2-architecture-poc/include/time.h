#pragma once
/* own timeval (64-bit seconds) before the C runtime's header can define its 32-bit one */
#ifndef _TIMEVAL_DEFINED
#define _TIMEVAL_DEFINED
struct timeval { long long tv_sec; long tv_usec; };
#endif
#if defined(_MSC_VER) && !defined(__clang__)
#include <../ucrt/time.h> /* cl.exe has no #include_next */
#else
#include_next <time.h>
#endif
#ifndef CLOCK_REALTIME
#define CLOCK_REALTIME 0
#endif
#ifndef CLOCK_MONOTONIC
#define CLOCK_MONOTONIC 1
#endif
