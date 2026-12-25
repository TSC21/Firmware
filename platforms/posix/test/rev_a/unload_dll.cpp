// The library: threads of the host use it
#include <pthread.h>
#include <px4_posix/threads.h>
#include <string>
#include <windows.h>
static pthread_key_t key; static pthread_mutex_t m = PTHREAD_MUTEX_INITIALIZER; static volatile long destroyed = 0;
struct Local { std::string text; ~Local() { InterlockedIncrement(&destroyed); } }; static thread_local Local local;
static const int has_key = pthread_key_create(&key, [](void *) { for (int i = 0; i < 200; i++) { InterlockedIncrement(&destroyed); } });
extern "C" __declspec(dllexport) void use() { local.text = "a text that is long enough to need the heap"; pthread_setspecific(key, &key); pthread_mutex_lock(&m); pthread_mutex_unlock(&m); (void)has_key; }
extern "C" __declspec(dllexport) void release() { px4_posix_release_threads(); }
