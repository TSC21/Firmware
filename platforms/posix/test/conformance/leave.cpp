// pthread_exit() and cancellation through frames with destructors, catch (...), std::function, C++ exceptions in between
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>
#include <atomic>
#include <cstdio>
#include <functional>
#include <mutex>
#include <stdexcept>
#include <string>
#include <thread>
#include <vector>

#ifdef _MSC_VER
static const int SEEN = 0;            // Microsoft's longjmp() passes a catch (...) and does not enter it
static const int LEFT_BY_STD_THREAD = 6; // documented in pthread.h: pthread_create() has not started it, so nothing is unwound
#else
static const int SEEN = 1;            // an exception of the layer enters it, and goes on at its end
static const int LEFT_BY_STD_THREAD = 0;
#endif

// With /EHsc cl.exe and clang-cl assume that functions of C do not throw. pthread.h documents it
#ifndef EXPECTED_SKIPS
#define EXPECTED_SKIPS 0
#endif

static std::atomic<int> alive{0};
static int caught = 0, bad = 0, skipped = 0;

#define CHECK(c) do { if (!(c)) { bad++; printf("FAILED line %d: %s\n", __LINE__, #c); } } while (0)

struct Object {
	std::string text;
	explicit Object(int i) : text(100, static_cast<char>('a' + i % 26)) { alive++; }
	~Object() { alive--; volatile char use[2000]; for (char &c : const_cast<char (&)[2000]>(use)) { c = 1; } }
	Object(const Object &) = delete;
};

// Every case starts at zero, so that one failure does not look like seven
static void expect(int line, int objects, int exceptions)
{
	if (alive != objects || caught != exceptions) {
		bad++;
		printf("FAILED line %d: %d objects left instead of %d, %d times caught instead of %d\n", line, alive.load(), objects, caught, exceptions);
	}

	alive = 0;
	caught = 0;
}

static void deep(int depth, const std::function<void()> &end)
{
	const Object here(depth);
	std::vector<std::string> more(3, here.text);

	if (depth) { deep(depth - 1, end); } else { end(); }

	if (more.size() != 3) { printf("?\n"); }
}

static void *run(std::function<void()> f)
{
	pthread_t t;
	CHECK(pthread_create(&t, nullptr, [](void *p) -> void * { (*static_cast<std::function<void()> *>(p))(); return nullptr; }, &f) == 0);
	void *r;
	CHECK(pthread_join(t, &r) == 0);
	return r;
}

int main()
{
	int value;
	void *const result = &value;

	for (int round = 0; round < 200; round++) {
		CHECK(run([&] { deep(30, [&] { pthread_exit(result); }); }) == result);
		expect(__LINE__, 0, 0);

		// a catch (...) that does not throw it again, also in a loop, and with objects outside of it
		CHECK(run([&] { const Object outer(1); for (int i = 0; i < 3; i++) { try { deep(3, [&] { pthread_exit(result); }); } catch (...) { caught++; const Object inside(2); } } CHECK(!"went on after the loop"); }) == result);
		expect(__LINE__, 0, SEEN);

		// a catch (...) that throws it again
		CHECK(run([&] { const Object outer(1); try { deep(3, [&] { pthread_exit(result); }); } catch (...) { caught++; throw; } }) == result);
		expect(__LINE__, 0, SEEN);

		// a handler for exceptions of C++ does not see it, and those still work in the same thread
		CHECK(run([&] { const Object outer(1); try { deep(2, [] { throw std::runtime_error("x"); }); } catch (const std::exception &e) { caught += e.what()[0] == 'x'; } try { deep(3, [&] { pthread_exit(result); }); } catch (const std::exception &) { CHECK(!"wrong handler"); } }) == result);
		expect(__LINE__, 0, 1);

		// inside of a handler for another exception
		CHECK(run([&] { try { throw 1; } catch (int) { deep(3, [&] { pthread_exit(result); }); } }) == result);
		expect(__LINE__, 0, 0);

		// a cancelled thread frees its locks
		static std::mutex m;
		static sem_t never, there;
		sem_init(&never, 0, 0);
		sem_init(&there, 0, 0);
		pthread_t t;
		void *r;
		pthread_create(&t, nullptr, [](void *) -> void * { const Object o(3); std::lock_guard<std::mutex> g(m); deep(4, [] { sem_post(&there); sem_wait(&never); }); return nullptr; }, nullptr);
		sem_wait(&there);
		CHECK(pthread_cancel(t) == 0);
		CHECK(pthread_join(t, &r) == 0 && r == PTHREAD_CANCELED);
		expect(__LINE__, 0, 0);
		CHECK(m.try_lock());
		m.unlock();

		// a function that calls C functions only. With /EHsc the compiler assumes that they do not throw
		pthread_create(&t, nullptr, [](void *) -> void * { const Object o(3); sem_post(&there); sem_wait(&never); return nullptr; }, nullptr);
		sem_wait(&there);
		CHECK(pthread_cancel(t) == 0);
		CHECK(pthread_join(t, &r) == 0 && r == PTHREAD_CANCELED);
		skipped += alive;
		alive = 0;

		std::thread([&] { deep(5, [&] { pthread_exit(nullptr); }); }).join();
		expect(__LINE__, LEFT_BY_STD_THREAD, 0);
	}

	printf("%d of 200 destructors skipped in a function that calls C functions only\n", skipped);
	CHECK(skipped == EXPECTED_SKIPS);
	printf("%d failed\n", bad);
	return bad != 0;
}
