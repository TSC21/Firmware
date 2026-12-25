/* Bytes from one side to the other through memory that both sides see (Linux). One reader, one writer at a time. */
#pragma once
#include <atomic>
#include <cstdint>
#include <cstring>
#include <ctime>
#include <linux/futex.h>
#include <sys/syscall.h>
#include <unistd.h>

inline double now_us() { timespec t; clock_gettime(CLOCK_MONOTONIC, &t); return t.tv_sec * 1e6 + t.tv_nsec * 1e-3; }

struct Ring {
	static constexpr uint32_t SIZE = 1 << 16;
	alignas(64) std::atomic<uint32_t> head{0};    // written so far
	alignas(64) std::atomic<uint32_t> tail{0};    // read so far
	alignas(64) std::atomic<uint32_t> sleeps{0};  // the reader sleeps on head
	alignas(64) char data[SIZE];

	void write(const void *p, uint32_t n, bool shared)
	{
		uint32_t h = head.load(std::memory_order_relaxed);
		for (uint32_t i = 0; i < n; i++) { data[(h + i) % SIZE] = static_cast<const char *>(p)[i]; }
		head.store(h + n, std::memory_order_seq_cst);
		if (sleeps.load(std::memory_order_seq_cst)) { syscall(SYS_futex, &head, shared ? FUTEX_WAKE : FUTEX_WAKE_PRIVATE, 1, nullptr, nullptr, 0); }
	}

	/* true if there is something to read */
	bool wait(double spin_us, int timeout_ms, bool shared)
	{
		const uint32_t t = tail.load(std::memory_order_relaxed);
		if (head.load(std::memory_order_acquire) != t) { return true; }
		if (spin_us > 0.) {
			const double end = now_us() + spin_us;
			do { for (int i = 0; i < 40; i++) { if (head.load(std::memory_order_acquire) != t) { return true; } __builtin_ia32_pause(); } } while (now_us() < end);
		}
		timespec limit{timeout_ms / 1000, (timeout_ms % 1000) * 1000000L};
		sleeps.store(1, std::memory_order_seq_cst);
		if (head.load(std::memory_order_seq_cst) == t) { syscall(SYS_futex, &head, shared ? FUTEX_WAIT : FUTEX_WAIT_PRIVATE, t, timeout_ms < 0 ? nullptr : &limit, nullptr, 0); }
		sleeps.store(0, std::memory_order_relaxed);
		return head.load(std::memory_order_acquire) != t;
	}

	uint32_t read(void *p, uint32_t most)
	{
		const uint32_t t = tail.load(std::memory_order_relaxed);
		uint32_t n = head.load(std::memory_order_acquire) - t;
		if (n > most) { n = most; }
		for (uint32_t i = 0; i < n; i++) { static_cast<char *>(p)[i] = data[(t + i) % SIZE]; }
		tail.store(t + n, std::memory_order_release);
		return n;
	}
};

/* What the two sides share: the messages, and when px4 got the last ones and sent its answer */
struct Shared {
	Ring to_px4, to_program;
	alignas(64) std::atomic<double> received{0.}, idle{0.}, sending{0.}, sent{0.};
};
