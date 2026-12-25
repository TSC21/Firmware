// An exception that nobody catches: std::terminate() and abort() as on Linux? Usage: terminate CASE
#include <pthread.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <exception>
#include <stdexcept>
#include <thread>
static void on_term(int) {}
static void on_abort_signal(int) { const char t[] = "SIGABRT handler ran\n"; (void)!write(2, t, sizeof(t) - 1); }
static void my_terminate() { const char t[] = "terminate handler ran\n"; (void)!write(2, t, sizeof(t) - 1); abort(); }
int main(int argc, char **argv)
{
	const char *c = argc > 1 ? argv[1] : "";
	if (strstr(c, "sig")) { struct sigaction a {}; a.sa_handler = on_term; sigaction(SIGTERM, &a, nullptr); }
	if (strstr(c, "abrt")) { struct sigaction a {}; a.sa_handler = on_abort_signal; sigaction(SIGABRT, &a, nullptr); }
	if (strstr(c, "handler")) { std::set_terminate(my_terminate); }
	if (strstr(c, "main")) { throw std::runtime_error("not caught"); }
	if (strstr(c, "pthread")) { pthread_t t; pthread_create(&t, nullptr, [](void *) -> void * { throw std::runtime_error("not caught"); }, nullptr); pthread_join(t, nullptr); }
	if (strstr(c, "stdthread")) { std::thread([] { throw std::runtime_error("not caught"); }).join(); }
	if (strstr(c, "noexcept")) { [&]() noexcept { throw std::runtime_error("not caught"); }(); }
	printf("still alive\n");
	return 0;
}
