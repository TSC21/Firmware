/**
 * @file turns.cpp
 * PROTOTYPE of the architecture study, not product code.
 */

#include "turns.h"

#include <algorithm>
#include <deque>
#include <vector>

#include <errno.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

namespace turns
{

const bool enabled = getenv("PX4_SIM_TURNS") != nullptr;

/** 0: the thread that has been ready for the longest time is next. Any other number: another order for each number, which is just as repeatable */
static const uint32_t first_seed = enabled ? static_cast<uint32_t>(atoi(getenv("PX4_SIM_TURNS")) - 1) : 0;
static uint32_t seed = first_seed;

namespace
{

struct Thread {
	explicit Thread(unsigned number_) : number(number_) {}
	~Thread() { pthread_cond_destroy(&condition); }

	const unsigned number; ///< in the order of creation
	uint32_t name{0};      ///< a hash of its name, the same in every run. 0: has not waited yet
	pthread_cond_t condition = PTHREAD_COND_INITIALIZER;
	bool member{false};
	bool woken{false};
	bool timed_out{false};
	bool in_boot_sleep{false};
	px4_sem_t *semaphore{nullptr};
	uint64_t deadline{0};
};

struct Lock {
	Lock() { pthread_mutex_lock(&mutex); }
	~Lock() { pthread_mutex_unlock(&mutex); }
	static pthread_mutex_t mutex; ///< protects everything here and the values of all semaphores
};

pthread_mutex_t Lock::mutex = PTHREAD_MUTEX_INITIALIZER;

unsigned thread_count{0};
// Never destroyed, threads run while the process ends
std::deque<Thread *> &ready = *new std::deque<Thread *>;     ///< members that can go on, in this order
std::vector<Thread *> &waiting = *new std::vector<Thread *>; ///< members and others, in the order in which they began to wait
Thread *running{nullptr};                                    ///< the member that has the turn
Thread *idle{nullptr};                                       ///< gets the turn when nobody is ready
bool boot_over{false};

void next_turn()
{
	if (running == nullptr) {
		if (!ready.empty()) {
			size_t next = 0;

			if (seed != 0) {
				seed = static_cast<uint32_t>(seed * 48271ull % 2147483647ull); // std::minstd_rand

				// Which one it is must not depend on places in the queue or on the order of creation: some of that is from the boot
				const auto rank = [](const Thread * thread) { return (seed ^ thread->name) * 2654435761u; };
				next = static_cast<size_t>(std::min_element(ready.begin(), ready.end(), [&rank](const Thread * a, const Thread * b) {
					return rank(a) < rank(b);
				}) - ready.begin());
			}

			running = ready[next];
			ready.erase(ready.begin() + static_cast<std::ptrdiff_t>(next));

		} else if (idle != nullptr) {
			running = idle;
			idle = nullptr;
		}

		if (running != nullptr) {
			pthread_cond_signal(&running->condition);
		}
	}
}

void wait_for_turn(Thread &me)
{
	while (running != &me) {
		pthread_cond_wait(&me.condition, &Lock::mutex);
	}
}

/** The thread behind the thread_local, which also cleans up when the thread ends in whatever way */
struct Self {
	~Self()
	{
		if (thread != nullptr) {
			leave();
			const Lock lock;
			waiting.erase(std::remove(waiting.begin(), waiting.end(), thread), waiting.end());
			delete thread;
		}
	}

	Thread *thread{nullptr};
};

thread_local Self self;

Thread &this_thread()
{
	if (self.thread == nullptr) {
		self.thread = new Thread(thread_count++);
	}

	return *self.thread;
}

void wake(Thread &thread, bool timed_out)
{
	if (timed_out && thread.semaphore != nullptr) {
		thread.semaphore->value++; // it does not wait any more
	}

	thread.woken = true;
	thread.timed_out = timed_out;
	thread.semaphore = nullptr;

	if (thread.member) {
		ready.push_back(&thread);

	} else {
		pthread_cond_signal(&thread.condition);
	}
}

/** @return true if the deadline has passed first */
bool wait(Thread &me)
{
	if (me.name == 0) {
		char name[32] {};
		pthread_getname_np(pthread_self(), name, sizeof(name));
		me.name = 2166136261u;

		for (const char *letter = name; *letter != '\0'; letter++) {
			me.name = (me.name ^ static_cast<uint8_t>(*letter)) * 16777619u;
		}
	}

	me.woken = me.timed_out = false;
	waiting.push_back(&me);

	if (me.member) {
		running = nullptr;
		next_turn();
		wait_for_turn(me);

	} else {
		while (!me.woken) {
			pthread_cond_wait(&me.condition, &Lock::mutex);
		}
	}

	return me.timed_out;
}

struct Start {
	void *(*function)(void *);
	void *argument;
	Thread *thread;
};

void *run(void *argument)
{
	const Start start = *static_cast<Start *>(argument);
	delete static_cast<Start *>(argument);
	{
		const Lock lock;
		self.thread = start.thread;
		wait_for_turn(*start.thread);
	}
	return start.function(start.argument);
}

} // namespace

int create_thread(pthread_t *thread, const pthread_attr_t *attr, void *(*function)(void *), void *argument)
{
	if (!enabled) {
		return pthread_create(thread, attr, function, argument);
	}

	const Lock lock;
	auto *start = new Start{function, argument, new Thread(thread_count++)};
	Thread *child = start->thread;
	const int ret = pthread_create(thread, attr, run, start);

	if (ret != 0) {
		delete child;
		delete start;
		return ret;
	}

	child->member = true;
	ready.push_back(child); // the place in the queue does not depend on when the thread really starts
	next_turn();
	return 0;
}

void enter()
{
	if (enabled) {
		const Lock lock;
		Thread &me = this_thread();

		if (!me.member) {
			me.member = true;
			ready.push_back(&me);
			next_turn();
			wait_for_turn(me);
		}
	}
}

bool leave()
{
	if (enabled) {
		const Lock lock;
		Thread &me = this_thread();

		if (me.member) {
			me.member = false;

			if (running == &me) {
				running = nullptr;
			}

			ready.erase(std::remove(ready.begin(), ready.end(), &me), ready.end());
			next_turn();
			return true;
		}
	}

	return false;
}

int wait(px4_sem_t *semaphore, uint64_t deadline)
{
	const Lock lock;

	if (--semaphore->value >= 0) {
		return 0;
	}

	Thread &me = this_thread();
	me.semaphore = semaphore;
	me.deadline = deadline;
	return wait(me) ? ETIMEDOUT : 0;
}

int try_wait(px4_sem_t *semaphore)
{
	const Lock lock;

	if (semaphore->value <= 0) {
		return EAGAIN;
	}

	semaphore->value--;
	return 0;
}

int post(px4_sem_t *semaphore)
{
	const Lock lock;

	if (++semaphore->value <= 0) {
		const auto first = std::find_if(waiting.begin(), waiting.end(), [semaphore](const Thread * thread) { return thread->semaphore == semaphore; });

		if (first != waiting.end()) {
			Thread &thread = **first;
			waiting.erase(first);
			wake(thread, false);
			next_turn();
		}
	}

	return 0;
}

int value(px4_sem_t *semaphore)
{
	const Lock lock;
	return semaphore->value;
}

void sleep_until(uint64_t time)
{
	const Lock lock;
	Thread &me = this_thread();
	me.semaphore = nullptr;
	me.deadline = time;
	wait(me);
}

void sleep_in_boot(uint32_t duration)
{
	static const bool jitter = getenv("PX4_SIM_BOOT_JITTER") != nullptr; // TEST: a computer on which every boot takes another time

	if (jitter) {
		static uint32_t state = static_cast<uint32_t>(getpid()) * 7919u + 1u;
		state = static_cast<uint32_t>(state * 48271ull % 2147483647ull);
		duration = duration / 4 + state % (duration + 1);
	}

	timespec end;
	clock_gettime(CLOCK_REALTIME, &end);
	const uint64_t nanoseconds = static_cast<uint64_t>(end.tv_nsec) + duration * 1000ull;
	end.tv_sec += static_cast<time_t>(nanoseconds / 1000000000ull);
	end.tv_nsec = static_cast<long>(nanoseconds % 1000000000ull);

	const Lock lock;
	Thread &me = this_thread();
	me.semaphore = nullptr;
	me.deadline = 1; // the first microsecond of simulated time
	me.woken = false;
	me.in_boot_sleep = true;
	waiting.push_back(&me);

	if (me.member) {
		running = nullptr;
		next_turn();
	}

	while (!me.woken) {
		if (boot_over) {
			pthread_cond_wait(&me.condition, &Lock::mutex);

		} else if (pthread_cond_timedwait(&me.condition, &Lock::mutex, &end) == ETIMEDOUT && !me.woken) {
			waiting.erase(std::remove(waiting.begin(), waiting.end(), &me), waiting.end());
			wake(me, false);
			next_turn();
		}
	}

	me.in_boot_sleep = false;

	if (me.member) {
		wait_for_turn(me);
	}
}

void wall_sleep(uint32_t duration)
{
	const bool was_member = leave();
	usleep(duration);

	if (was_member) {
		enter();
	}
}

void boot_is_over()
{
	const Lock lock;
	boot_over = true;
}

void time_has_moved(uint64_t time)
{
	const Lock lock;
	static bool time_runs = false;

	if (!time_runs) {
		time_runs = true;
		seed = first_seed; // how often the turn has changed in the boot depends on wall time
	}

	std::vector<Thread *> due;

	for (Thread *thread : waiting) {
		if (thread->deadline != 0 && thread->deadline <= time) {
			due.push_back(thread);
		}
	}

	// Threads that slept in the boot began at some moment of wall time. Their number is always the same
	std::stable_sort(due.begin(), due.end(), [](const Thread * a, const Thread * b) {
		return a->deadline != b->deadline ? a->deadline < b->deadline
		       : (a->in_boot_sleep && b->in_boot_sleep && a->number < b->number);
	});

	for (Thread *thread : due) {
		waiting.erase(std::remove(waiting.begin(), waiting.end(), thread), waiting.end());
		wake(*thread, true);
	}

	next_turn();
}

void wait_until_idle()
{
	const Lock lock;
	Thread &me = this_thread();

	if (me.member) {
		idle = &me;
		running = nullptr;
		next_turn();
		wait_for_turn(me);
	}
}

} // namespace turns
