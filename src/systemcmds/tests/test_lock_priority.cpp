/****************************************************************************
 *
 *  Copyright (C) 2026 PX4 Development Team. All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 *
 * 1. Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 * 2. Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in
 *    the documentation and/or other materials provided with the
 *    distribution.
 * 3. Neither the name PX4 nor the names of its contributors may be
 *    used to endorse or promote products derived from this software
 *    without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS
 * "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT
 * LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS
 * FOR A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE
 * COPYRIGHT OWNER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT,
 * INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING,
 * BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS
 * OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED
 * AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT
 * LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN
 * ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE
 * POSSIBILITY OF SUCH DAMAGE.
 *
 ****************************************************************************/

/**
 * @file test_lock_priority.cpp
 * Check the NuttX lock protocol without blocking the test task.
 */

#include <unit_test.h>

#include <lib/cdev/CDev.hpp>
#include <px4_platform_common/sem.h>

#include <errno.h>

class LockPriorityTest : public UnitTest
{
public:
	bool run_tests() override
	{
		ut_run_test(deviceLock);
		ut_run_test(timedWait);
		ut_run_test(signal);
		return _tests_failed == 0;
	}

private:
	bool deviceLock();
	bool timedWait();
	bool signal();
};

ut_declare_test_c(test_lock_priority, LockPriorityTest)

bool LockPriorityTest::deviceLock()
{
	// GIVEN: the lock of a device, as uORB topics and drivers have it
	class Device : public cdev::CDev
	{
	public:
		Device() : CDev(nullptr) {}
		px4_sem_t &get_lock() { return _lock; }
	} device;

	// WHEN: we read its protocol
	int protocol = 0;
	ut_compare("get protocol", sem_getprotocol(&device.get_lock(), &protocol), 0);

	// THEN: it is a mutex with the protocol configured for this board
	ut_assert_true((protocol & SEM_TYPE_MUTEX) != 0);
#ifdef CONFIG_PRIORITY_INHERITANCE
	ut_compare("inheritance", protocol & SEM_PRIO_MASK, SEM_PRIO_INHERIT);
#else
	ut_compare("inheritance disabled", protocol & SEM_PRIO_MASK, SEM_PRIO_NONE);
#endif
	ut_compare("take device lock", px4_sem_trywait(&device.get_lock()), 0);
	ut_compare("release device lock", px4_sem_post(&device.get_lock()), 0);
	return true;
}

bool LockPriorityTest::timedWait()
{
	// GIVEN: a free lock
	px4_sem_t lock;
	ut_compare("lock", px4_mutex_init(&lock, 0), 0);

	// WHEN: callers pass a null argument or request a timed lock
	const timespec deadline{};
	ut_compare("null semaphore", px4_sem_timedwait(nullptr, &deadline), -1);
	ut_compare("null semaphore error", errno, EINVAL);
	ut_compare("null deadline", px4_sem_timedwait(&lock, nullptr), -1);
	ut_compare("null deadline error", errno, EINVAL);
	ut_compare("timed lock", px4_sem_timedwait(&lock, &deadline), -1);
	ut_compare("timed lock error", errno, ENOTSUP);

	// THEN: the lock is still available
	ut_compare("take", px4_sem_trywait(&lock), 0);
	ut_compare("release", px4_sem_post(&lock), 0);
	ut_compare("destroy", px4_sem_destroy(&lock), 0);
	return true;
}

bool LockPriorityTest::signal()
{
	// GIVEN: a semaphore with one signal
	px4_sem_t sem;
	ut_compare("signal", px4_sem_init(&sem, 0, 1), 0);
	int protocol = 0;
	ut_compare("get protocol", sem_getprotocol(&sem, &protocol), 0);
	ut_compare("no inheritance", protocol, SEM_PRIO_NONE);

	// WHEN: we wait for two signals with a deadline in the past
	const timespec deadline{};
	ut_compare("timed signal", px4_sem_timedwait(&sem, &deadline), 0);
	ut_compare("no signal", px4_sem_timedwait(&sem, &deadline), -1);

	// THEN: the second wait times out and the semaphore is still usable
	ut_compare("signal timeout", errno, ETIMEDOUT);
	ut_compare("post", px4_sem_post(&sem), 0);
	ut_compare("take", px4_sem_trywait(&sem), 0);
	ut_compare("destroy", px4_sem_destroy(&sem), 0);
	return true;
}
