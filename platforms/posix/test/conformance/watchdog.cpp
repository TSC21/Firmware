// Only for the lanes: when a program runs for too long, this prints the stack of each thread and ends the process with
// code 98. It uses Windows alone, so that it works while the layer hangs. PXW_LIMIT is the time in seconds
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#include <tlhelp32.h>
#include <stdio.h>
#include <stdlib.h>
extern "C" { volatile long pxw_progress = 0; }
static void say(const char *text) { DWORD n; WriteFile(GetStdHandle(STD_ERROR_HANDLE), text, (DWORD)lstrlenA(text), &n, nullptr); }
static void print_address(DWORD64 address)
{
	char line[400], name[MAX_PATH] = "?"; HMODULE module = nullptr;
	if (GetModuleHandleExA(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT, (LPCSTR)address, &module)) { GetModuleFileNameA(module, name, MAX_PATH); }
	const char *base = name; for (const char *c = name; *c; c++) { if (*c == '\\' || *c == '/') { base = c + 1; } }
	// the nearest exported name helps for the DLLs of Windows
	const char *symbol = ""; DWORD64 distance = 0; const char *image = (const char *)module;
	if (image) { const IMAGE_NT_HEADERS64 *nt = (const IMAGE_NT_HEADERS64 *)(image + ((const IMAGE_DOS_HEADER *)image)->e_lfanew); const IMAGE_DATA_DIRECTORY &d = nt->OptionalHeader.DataDirectory[0];
		if (d.Size) { const IMAGE_EXPORT_DIRECTORY *e = (const IMAGE_EXPORT_DIRECTORY *)(image + d.VirtualAddress); const DWORD *names = (const DWORD *)(image + e->AddressOfNames), *functions = (const DWORD *)(image + e->AddressOfFunctions); const WORD *ordinals = (const WORD *)(image + e->AddressOfNameOrdinals); DWORD best = 0; const DWORD rva = (DWORD)(address - (DWORD64)image);
			for (DWORD i = 0; i < e->NumberOfNames; i++) { const DWORD f = functions[ordinals[i]]; if (f <= rva && f > best) { best = f; symbol = image + names[i]; distance = rva - f; } } } }
	snprintf(line, sizeof(line), "    %s+0x%llx %s+0x%llx\n", base, address - (DWORD64)module, symbol, distance); say(line);
}
static void print_stack(DWORD id)
{
	HANDLE thread = OpenThread(THREAD_SUSPEND_RESUME | THREAD_GET_CONTEXT | THREAD_QUERY_INFORMATION, FALSE, id); if (!thread) { return; }
	static DWORD64 found[64]; int count = 0; SuspendThread(thread);
	alignas(16) static CONTEXT c; c.ContextFlags = CONTEXT_FULL;
	if (GetThreadContext(thread, &c)) { while (count < 40 && c.Rip) { found[count++] = c.Rip; DWORD64 base; PRUNTIME_FUNCTION f = RtlLookupFunctionEntry(c.Rip, &base, nullptr); if (f) { void *data; DWORD64 frame; RtlVirtualUnwind(0, base, c.Rip, f, &c, &data, &frame, nullptr); } else { MEMORY_BASIC_INFORMATION m; if (!VirtualQuery((void *)c.Rsp, &m, sizeof(m)) || m.State != MEM_COMMIT) { break; } c.Rip = *(DWORD64 *)c.Rsp; c.Rsp += 8; } } }
	ResumeThread(thread); CloseHandle(thread);
	char line[80]; snprintf(line, sizeof(line), "  thread %lu\n", id); say(line);
	for (int i = 0; i < count; i++) { print_address(found[i]); }
}
static DWORD WINAPI watch(void *)
{
	const char *text = getenv("PXW_LIMIT"); const int limit = text ? atoi(text) : 100; long seen = -1; int idle = 0;
	for (;;) { Sleep(1000); if (pxw_progress != seen) { seen = pxw_progress; idle = 0; } else if (++idle >= limit) { break; } }
	char line[100]; snprintf(line, sizeof(line), "WATCHDOG: no progress for %d s, progress %ld\n", limit, seen); say(line);
	for (int round = 0; round < 2; round++) { HANDLE all = CreateToolhelp32Snapshot(TH32CS_SNAPTHREAD, 0); THREADENTRY32 e; e.dwSize = sizeof(e); int shown = 0; for (BOOL ok = Thread32First(all, &e); ok && shown < 40; ok = Thread32Next(all, &e)) { if (e.th32OwnerProcessID == GetCurrentProcessId() && e.th32ThreadID != GetCurrentThreadId()) { print_stack(e.th32ThreadID); shown++; } } CloseHandle(all); say("  ----\n"); Sleep(500); }
	TerminateProcess(GetCurrentProcess(), 98); return 0;
}
static const HANDLE watcher = CreateThread(nullptr, 0, watch, nullptr, 0, nullptr);
