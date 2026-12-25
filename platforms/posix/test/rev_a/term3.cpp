#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <exception>
#include <cxxabi.h>
static void leaves() noexcept { pthread_exit(nullptr); }
int main(int, char **argv)
{
	const char *c = argv[1];
	if (strstr(c, "wrap")) { std::set_terminate([] { fprintf(stderr, "in: type %p\n", static_cast<void *>(abi::__cxa_current_exception_type())); fflush(stderr); __gnu_cxx::__verbose_terminate_handler(); }); }
	if (strstr(c, "direct")) { std::terminate(); }
	if (strstr(c, "thread")) { pthread_t t; pthread_create(&t, nullptr, [](void *) -> void * { std::terminate(); return nullptr; }, nullptr); pthread_join(t, nullptr); }
	if (strstr(c, "leaves")) { pthread_t t; pthread_create(&t, nullptr, [](void *) -> void * { leaves(); return nullptr; }, nullptr); pthread_join(t, nullptr); }
	return 0;
}
