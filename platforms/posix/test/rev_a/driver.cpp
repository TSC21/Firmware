// Runs the programs next to it one after the other and prints their output and exit codes. Its own exit code is 1, so that
// ctest shows the output
#include <stdio.h>
#include <string.h>
#include <string>
#ifdef _WIN32
#include <windows.h>
static void run(const std::string &folder, const char *program, const char *arguments, unsigned limit)
{
	std::string line = "\"" + folder + "conformance_module_" + program + ".exe\" " + arguments; printf("=== %s %s\n", program, arguments); fflush(stdout);
	STARTUPINFOA si {}; si.cb = sizeof(si); PROCESS_INFORMATION pi {}; const ULONGLONG t0 = GetTickCount64();
	if (!CreateProcessA(nullptr, &line[0], nullptr, nullptr, FALSE, 0, nullptr, nullptr, &si, &pi)) { printf("-> not there (%lu)\n", GetLastError()); return; }
	DWORD code = 0; if (WaitForSingleObject(pi.hProcess, limit * 1000) != WAIT_OBJECT_0) { TerminateProcess(pi.hProcess, 99); WaitForSingleObject(pi.hProcess, 5000); printf("-> HANGS after %u s\n", limit); } else { GetExitCodeProcess(pi.hProcess, &code); printf("-> exit code %#lx, %llu ms\n", code, static_cast<unsigned long long>(GetTickCount64() - t0)); }
	fflush(stdout); CloseHandle(pi.hThread); CloseHandle(pi.hProcess);
}
#else
#include <signal.h>
#include <sys/wait.h>
#include <unistd.h>
static void run(const std::string &folder, const char *program, const char *arguments, unsigned limit)
{
	const std::string path = folder + "conformance_module_" + program; printf("=== %s %s\n", program, arguments); fflush(stdout); if (access(path.c_str(), X_OK) != 0) { printf("-> not there\n"); return; }
	const pid_t pid = fork(); if (pid == 0) { std::string line = "exec '" + path + "' " + arguments; execl("/bin/sh", "sh", "-c", line.c_str(), nullptr); _exit(127); }
	int status = 0; unsigned waited = 0; while (waitpid(pid, &status, WNOHANG) == 0) { usleep(100000); if (++waited > limit * 10) { kill(pid, SIGKILL); waitpid(pid, &status, 0); printf("-> HANGS after %u s\n", limit); return; } }
	WIFSIGNALED(status) ? printf("-> signal %d\n", WTERMSIG(status)) : printf("-> exit code %d\n", WEXITSTATUS(status)); fflush(stdout);
}
#endif
int main(int, char **argv)
{
	std::string folder = argv[0]; const size_t slash = folder.find_last_of("/\\"); folder.resize(slash == std::string::npos ? 0 : slash + 1);
#ifdef _WIN32
	char path[MAX_PATH]; GetModuleFileNameA(nullptr, path, MAX_PATH); folder = path; folder.resize(folder.rfind('\\') + 1); SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX);
#endif
	const struct { const char *program, *arguments; unsigned limit; } all[] {
#ifndef SHORT_RUN
#include "cases.inc"
#endif
{"chaos", "60", 120},
#ifdef SHORT_RUN
{"wake_after", "", 170},
#else
{"pingpong", "20000", 120}, {"stress", "20", 300}, {"wake", "", 120}, {"measure", "", 200},
#endif
	};
	for (const auto &x : all) { run(folder, x.program, x.arguments, x.limit); }
	return 1;
}
