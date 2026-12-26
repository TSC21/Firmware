/* All that PX4 SITL needs from the C library and bionic does not have (-include for the whole build, only for this test) */
#pragma once
#include <errno.h>
#include <pthread.h>
static inline int px4_pthread_cancel(pthread_t thread) { (void)thread; return ENOTSUP; }
#define pthread_cancel px4_pthread_cancel
