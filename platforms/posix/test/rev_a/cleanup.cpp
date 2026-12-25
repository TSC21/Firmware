// Cleanup handlers and destructors: order, and a scope that a C++ exception leaves
#include <pthread.h>
#include <stdio.h>
#include <string.h>
#include <stdexcept>
static char order[64];
static void note(const char *s) { strcat(order, s); }
struct Object { const char *name; explicit Object(const char *n) : name(n) {} ~Object() { note(name); } };
static void handler(void *p) { note(static_cast<const char *>(p)); }
static void *nested(void *)
{
	Object outer("1");
	pthread_cleanup_push(handler, const_cast<char *>("2"));
	Object inner("3");
	pthread_cleanup_push(handler, const_cast<char *>("4"));
	Object innermost("5");
	pthread_exit(nullptr);
	pthread_cleanup_pop(0);
	pthread_cleanup_pop(0);
	return nullptr;
}
static void left_by_exception()
{
	pthread_cleanup_push(handler, const_cast<char *>("x"));
	throw std::runtime_error("leaves the scope");
	pthread_cleanup_pop(0);
}
static void overwrite() { volatile char a[4096]; for (unsigned i = 0; i < sizeof(a); i++) { a[i] = 0x41; } }
static void *leaves(void *)
{
	try { left_by_exception(); } catch (const std::exception &) { note("c"); }
	overwrite();
	pthread_exit(nullptr);
}
int main()
{
	pthread_t t;
	pthread_create(&t, nullptr, nested, nullptr); pthread_join(t, nullptr);
	printf("nested: %s (glibc 54321)\n", order); fflush(stdout);
	order[0] = 0;
	pthread_create(&t, nullptr, leaves, nullptr); pthread_join(t, nullptr);
	printf("scope left by an exception: %s (glibc xc)\n", order);
	return 0;
}
