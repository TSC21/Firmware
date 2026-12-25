// The threads and the interruptions of stress.cpp (models/tsan) on Windows: std::thread and pthread_kill()
#include <pthread.h>
#include <signal.h>
#include <functional>
#include <thread>
extern "C" volatile long pxw_progress; // watchdog.cpp
struct Real { std::thread t; };
Real *start(std::function<void()> f) { return new Real{std::thread(f)}; }
void join(Real *r) { r->t.join(); delete r; }
void *thread_record() { static const bool once = [] { struct sigaction a {}; a.sa_handler = [](int) {}; sigaction(SIGUSR1, &a, nullptr); return true; }(); (void)once; return new pthread_t(pthread_self()); }
void interrupt(void *record) { pxw_progress = pxw_progress + 1; pthread_kill(*static_cast<pthread_t *>(record), SIGUSR1); }
void still_alive() { pxw_progress = pxw_progress + 1; }
