// C++: the destructors of thread_local objects of the thread that ends the program come before those of static objects
#include <stdio.h>
static bool alive = false;
struct Static { Static() { alive = true; } ~Static() { alive = false; printf("static destroyed\n"); } void use() { printf("thread_local destructor uses the static object: %s\n", alive ? "alive" : "ALREADY DESTROYED"); } };
static Static &object() { static Static s; return s; }
struct Local { int n{0}; ~Local() { object().use(); } };
static thread_local Local local;
int main() { local.n = 1; object(); return 0; }
