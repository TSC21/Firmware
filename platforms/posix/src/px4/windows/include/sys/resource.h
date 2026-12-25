/*
 * Copyright (c) 2026 PX4 Development Team. All rights reserved.
 * SPDX-License-Identifier: BSD-3-Clause
 */

/**
 * @file resource.h
 *
 * <sys/resource.h>.
 *
 * The limits can be read. Windows has no limits that a process sets for itself: setrlimit() accepts the
 * values that are in effect and refuses others. A priority belongs to a process: Windows has six
 * classes, and setpriority() picks the nearest one, so getpriority() may return another number.
 */

#pragma once

#include <px4_posix/linkage.h>
#include <sys/types.h> // id_t

#include <stdint.h>
#include <time.h> // struct timeval

#define PRIO_PROCESS 0
#define PRIO_PGRP    1
#define PRIO_USER    2

typedef uint64_t rlim_t;

#define RLIM_INFINITY  (~(rlim_t)0)
#define RLIM_SAVED_MAX RLIM_INFINITY
#define RLIM_SAVED_CUR RLIM_INFINITY

#define RLIMIT_CPU    0
#define RLIMIT_FSIZE  1
#define RLIMIT_DATA   2
#define RLIMIT_STACK  3
#define RLIMIT_CORE   4
#define RLIMIT_NOFILE 7
#define RLIMIT_AS     9

struct rlimit {
	rlim_t rlim_cur;
	rlim_t rlim_max;
};

#define RUSAGE_SELF     0
#define RUSAGE_CHILDREN (-1)
#define RUSAGE_THREAD   1 // not in POSIX, but in Linux

struct rusage {
	struct timeval ru_utime;
	struct timeval ru_stime;
	long ru_maxrss; ///< KiB, of the process
	long ru_minflt; ///< page faults of the process, with and without reading a file
};

PX4_POSIX_C_BEGIN

int getpriority(int which, id_t who);
int getrlimit(int resource, struct rlimit *limit);
int getrusage(int who, struct rusage *usage);
int setpriority(int which, id_t who, int value);
int setrlimit(int resource, const struct rlimit *limit);

PX4_POSIX_C_END
