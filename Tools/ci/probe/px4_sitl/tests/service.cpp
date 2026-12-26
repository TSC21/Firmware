/**
 * @file service.cpp
 *
 * PX4 as an Android service would run it: in a process that the system has
 * started, as a library, connected by a descriptor that came from the app. The
 * process may not start any program, and it can only touch PX4's two folders.
 * Linux has the means to enforce that: seccomp and Landlock.
 *
 *     service LIBRARY ETC_FOLDER
 */

#include <cmath>
#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <string>

#include <dlfcn.h>
#include <fcntl.h>
#include <linux/filter.h>
#include <linux/seccomp.h>
#include <sys/prctl.h>
#include <sys/socket.h>
#include <sys/syscall.h>
#include <sys/wait.h>
#include <unistd.h>

#include "../examples/quadrotor.hpp"

using namespace px4::sitl;
using namespace std::chrono_literals;

/** The interface of the kernel (linux/landlock.h), which older header files do not have */
namespace landlock
{
struct Ruleset { std::uint64_t file_access; };
#pragma pack(push, 1)
struct Rule { std::uint64_t access; std::int32_t folder; };
#pragma pack(pop)
constexpr std::uint64_t EXECUTE = 1, READ = (1 << 2) | (1 << 3), ALL = (1 << 13) - 1;

bool allow(int ruleset, const std::string &path, std::uint64_t access)
{
	const Rule rule{access, open(path.c_str(), O_PATH | O_CLOEXEC)};
	const bool done = syscall(445, ruleset, 1, &rule, 0) == 0;
	close(rule.folder);
	return done;
}
}

/** What is not allowed ends the process on the spot */
static bool forbid_programs()
{
	sock_filter filter[] {
		BPF_STMT(BPF_LD | BPF_W | BPF_ABS, offsetof(seccomp_data, nr)),
		BPF_JUMP(BPF_JMP | BPF_JEQ | BPF_K, SYS_execve, 2, 0),
		BPF_JUMP(BPF_JMP | BPF_JEQ | BPF_K, SYS_execveat, 1, 0),
		BPF_STMT(BPF_RET | BPF_K, SECCOMP_RET_ALLOW),
		BPF_STMT(BPF_RET | BPF_K, SECCOMP_RET_KILL_PROCESS)
	};
	const sock_fprog program{sizeof(filter) / sizeof(filter[0]), filter};
	return prctl(PR_SET_NO_NEW_PRIVS, 1, 0, 0, 0) == 0 && prctl(PR_SET_SECCOMP, SECCOMP_MODE_FILTER, &program) == 0;
}

static int service(const char *library, const std::string &etc, const std::string &work, int descriptor)
{
	using Main = int (*)(int, char **);
	void *handle = dlopen(library, RTLD_NOW);
	const auto px4_main = handle ? reinterpret_cast<Main>(dlsym(handle, "px4_sitl_main")) : nullptr;

	if (px4_main == nullptr) { std::printf("%s\n", dlerror()); return 1; }

	const landlock::Ruleset rules{landlock::ALL};
	const int ruleset = static_cast<int>(syscall(444, &rules, sizeof(rules), 0));

	// etc is next to bin, where px4-alias.sh is
	if (ruleset < 0 || !landlock::allow(ruleset, work, landlock::ALL & ~landlock::EXECUTE) || !landlock::allow(ruleset, etc + "/..", landlock::READ)
	    || !forbid_programs() || syscall(446, ruleset, 0) != 0) {
		perror("sandbox");
		return 1;
	}

	std::printf("service: /tmp %s, /bin/sh %s, /etc/passwd %s\n", open("/tmp/x", O_CREAT | O_RDWR, 0600) < 0 ? "closed" : "OPEN",
		    open("/bin/sh", O_RDONLY) < 0 ? "closed" : "OPEN", open("/etc/passwd", O_RDONLY) < 0 ? "closed" : "OPEN");
	std::fflush(stdout);

	for (const auto &[name, value] : std::initializer_list<std::pair<const char *, std::string>> {
	{"PX4_SIM_STEP_FD", std::to_string(descriptor)}, {"PX4_SIM_MODEL", "none_iris"}, {"PX4_SIM_NETWORK", "0"}, {"PX4_ROS2_MIDDLEWARE", "none"}, {"PX4_SIM_SHELL", "1"}, {"PX4_SIM_TURNS", "1"},
		{"PX4_PARAM_MIS_TAKEOFF_ALT", "5"}, {"PX4_PARAM_SENS_IMU_MODE", "1"}, {"PX4_PARAM_EKF2_MULTI_IMU", "1"}
	}) {
		setenv(name, value.c_str(), 1);
	}

	std::string arguments[] {etc + "/../bin/px4", "-d", "-i", "0", "-w", work, etc};
	char *argv[] {arguments[0].data(), arguments[1].data(), arguments[2].data(), arguments[3].data(), arguments[4].data(), arguments[5].data(), arguments[6].data(), nullptr};
	return px4_main(7, argv);
}

int main(int argc, char **argv)
{
	if (argc < 3) { return 1; }

	char work[] {"/tmp/service_XXXXXX"};
	int ends[2];

	if (mkdtemp(work) == nullptr || socketpair(AF_UNIX, SOCK_STREAM, 0, ends) != 0) { return 1; }

	std::fflush(stdout);
	const pid_t child = fork(); // on Android: bindService(), and the descriptor goes over in a Parcel

	if (child == 0) { close(ends[0]); _exit(service(argv[1], argv[2], work, ends[1])); }

	close(ends[1]);
	Config config;
	config.run = Run::attach;
	config.descriptor = ends[0];
	config.work_folder = work;
	Autopilot autopilot;
	Quadrotor vehicle;
	Status status = autopilot.start(config);
	bool ordered = false;
	Time time{0};

	while (status && time < 25s) {
		time += 4ms;
		status = autopilot.step(time, vehicle.sensors());
		vehicle.advance(4ms, autopilot.actuators());

		if (!ordered && autopilot.state().ready_to_arm) { autopilot.send(takeoff()); autopilot.send(arm()); ordered = true; }
	}

	std::printf("%s, height %.2f m after %.0f s\n", status ? "flies" : status.text().c_str(), static_cast<double>(vehicle.height()), static_cast<double>(time.count()) * 1e-6);
	(void)autopilot.stop();
	int result = 0;
	waitpid(child, &result, 0);
	std::printf("the service has ended with %d, signal %d\n", WEXITSTATUS(result), WTERMSIG(result));
	return !(status && std::abs(vehicle.height() - 5.f) < 0.5f && result == 0);
}
