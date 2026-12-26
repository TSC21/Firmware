/**
 * @file turns.h
 *
 * One PX4 thread at a time, in an order that depends on nothing but PX4.
 * PROTOTYPE of the architecture study, not product code.
 *
 * In simulated time it does not matter when in wall time a thread runs, only
 * the order does. So one thread runs until it waits for something, and then
 * comes the one that has been ready for the longest time. What makes a thread
 * ready is decided by the thread that runs (px4_sem_post()) and by the
 * simulated clock, so the order is the same in every run.
 *
 * Threads that wait for the world outside (network, disk) do not take part
 * while they do so.
 */

#pragma once

#include <pthread.h>
#include <stdint.h>

#include <px4_platform_common/sem.h>

namespace turns
{

extern const bool enabled;

/** pthread_create() for a thread that takes turns */
int create_thread(pthread_t *thread, const pthread_attr_t *attr, void *(*function)(void *), void *argument);

void enter(); ///< this thread takes turns from now on. Returns with the first one
bool leave(); ///< this thread does not take turns from now on. @return true if it has done so

int wait(px4_sem_t *semaphore, uint64_t deadline); ///< deadline: [us] simulated time, 0: none. @return 0 or ETIMEDOUT
int try_wait(px4_sem_t *semaphore);
int post(px4_sem_t *semaphore);
int value(px4_sem_t *semaphore);
void sleep_until(uint64_t time);     ///< [us] simulated time
void sleep_in_boot(uint32_t duration); ///< [us] wall time, but not longer than until simulated time starts
void boot_is_over();                   ///< from now on sleep_in_boot() waits for the start of time, so that a waiting px4 uses no processor

void wall_sleep(uint32_t duration);   ///< [us] wall time, in which the others go on

void time_has_moved(uint64_t time);  ///< [us]
void wait_until_idle();              ///< until every other thread waits

} // namespace turns
