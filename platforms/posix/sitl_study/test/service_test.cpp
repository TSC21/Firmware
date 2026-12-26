/**
 * PX4 the way an Android app can have it: a service process of the app that loads PX4 as a library, and a connection
 * that the system has handed over as an open descriptor. That process may not start any program, which the kernel
 * enforces here.
 *
 *     service_test PX4_DIR WORK_DIR
 */

#include "../programs/quadrotor.hpp"

#include <px4/topics/vehicle_local_position.h>

#include <cerrno>
#include <cstddef>
#include <cstring>

#include <dlfcn.h>
#include <linux/audit.h>
#include <linux/filter.h>
#include <linux/seccomp.h>
#include <sched.h>
#include <sys/prctl.h>
#include <sys/socket.h>
#include <sys/syscall.h>
#include <sys/wait.h>
#include <unistd.h>

using namespace std::chrono_literals;

/** From here on this process can create threads, but no process, and it can start no program */
static bool forbid_processes()
{
#define NUMBER(field) BPF_STMT(BPF_LD | BPF_W | BPF_ABS, offsetof(seccomp_data, field))
#define REFUSE(call, error) BPF_JUMP(BPF_JMP | BPF_JEQ | BPF_K, call, 0, 1), BPF_STMT(BPF_RET | BPF_K, SECCOMP_RET_ERRNO | error)
	sock_filter filter[] {
		NUMBER(nr),
		REFUSE(__NR_execve, EPERM), REFUSE(__NR_execveat, EPERM), REFUSE(__NR_clone3, ENOSYS), // glibc takes clone() then
#if defined(__NR_fork)
		REFUSE(__NR_fork, EPERM), REFUSE(__NR_vfork, EPERM),
#endif
		BPF_JUMP(BPF_JMP | BPF_JEQ | BPF_K, __NR_clone, 0, 3),
		NUMBER(args[0]),
		BPF_JUMP(BPF_JMP | BPF_JSET | BPF_K, CLONE_THREAD, 1, 0),
		BPF_STMT(BPF_RET | BPF_K, SECCOMP_RET_ERRNO | EPERM),
		BPF_STMT(BPF_RET | BPF_K, SECCOMP_RET_ALLOW),
	};
	const sock_fprog program{sizeof(filter) / sizeof(filter[0]), filter};
	return prctl(PR_SET_NO_NEW_PRIVS, 1, 0, 0, 0) == 0 && prctl(PR_SET_SECCOMP, SECCOMP_MODE_FILTER, &program) == 0;
}

static int run_service(const std::string &px4_dir, const std::string &work_dir, int descriptor)
{
	setenv("PX4_SIM_MODEL", "none_iris", 1);
	setenv("PX4_ROS2_MIDDLEWARE", "none", 1);

	if (!forbid_processes() || std::system("true") == 0) {
		std::printf("the service can still start programs\n");
		return 2;
	}

	using Run = int (*)(int, const char *, const char *, const char *);
	void *const library = dlopen((px4_dir + "/bin/libpx4_main.so").c_str(), RTLD_NOW);
	const Run run = library ? reinterpret_cast<Run>(dlsym(library, "px4_sitl_run")) : nullptr;
	return run ? run(0, (px4_dir + "/etc").c_str(), work_dir.c_str(), ("fd:" + std::to_string(descriptor)).c_str()) : 3;
}

int main(int argc, char **argv)
{
	if (argc < 3) { return 1; }

	int connection[2];

	if (socketpair(AF_UNIX, SOCK_STREAM, 0, connection) != 0) { return 1; }

	const pid_t service = fork(); // Android does this when the app binds to the service

	if (service == 0) {
		close(connection[0]);
		_exit(run_service(argv[1], argv[2], connection[1]));
	}

	close(connection[1]);
	float highest = 0.f;
	{
		px4::Sitl::Options options;
		options.model = "none_iris";
		options.work_dir = argv[2];
		options.where = px4::Sitl::Where::Attach;
		options.address = "fd:" + std::to_string(connection[0]);
		px4::Sitl sitl = px4::Sitl::start(options).value();
		auto position = sitl.subscribe(px4::topic::vehicle_local_position).value();
		Quadrotor quadrotor;
		px4::Outputs outputs;
		px4::Request takeoff;

		while (sitl.time() < px4::Time{20s}) {
			quadrotor.move(outputs.actuator, 0.004f);
			outputs = sitl.step(quadrotor.measure(sitl.time() + 4ms)).value();
			position.update();
			highest = std::max(highest, quadrotor.height());

			if (sitl.time() > px4::Time{4s} && !takeoff.is_accepted() && !takeoff.is_pending()) { takeoff = sitl.takeoff().value(); }
		}
	}
	int status = 0;
	waitpid(service, &status, 0);
	std::printf("PX4 in a service that may not start programs: climbed to %.2f m, the service ended with %d\n", double(highest),
		    WEXITSTATUS(status));
	return highest > 2.f && WIFEXITED(status) && WEXITSTATUS(status) == 0 ? 0 : 1;
}
