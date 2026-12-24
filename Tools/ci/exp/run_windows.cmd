@echo off
rem run_windows.cmd cl^|clang-cl PR27297_CHECKOUT : all experiments with one compiler, from an x64 developer prompt.
rem Every step prints its own verdict; a failed step does not stop the next one.
setlocal
set CC=%1
set T=%2
set H=%~dp0
set O=%RUNNER_TEMP%\revshim-%1
if "%RUNNER_TEMP%"=="" set O=%TEMP%\revshim-%1
mkdir %O% 2>nul & cd /d %O%
echo ===== facts (%CC%)
%CC% /nologo /std:c++17 /EHsc /MD /w "%H%4-windows-facts\facts.cpp" /Fe:facts.exe ws2_32.lib iphlpapi.lib && facts.exe
echo ===== architecture proof of concept (%CC%)
set B=/nologo /std:c++20 /EHsc /MD /permissive- /Zc:preprocessor /utf-8 /W3 /D_WIN32_WINNT=0x0A00 /DWIN32_LEAN_AND_MEAN /DNOMINMAX /D_CRT_SECURE_NO_WARNINGS /c
set P=%H%2-architecture-poc
%CC% %B% /I"%P%\abi" "%P%\src\descriptors.cpp"
%CC% %B% /D_CRT_DECLARE_NONSTDC_NAMES=0 /I"%P%\abi" /I"%P%\include" "%P%\src\threads.cpp"
%CC% %B% /D_CRT_DECLARE_NONSTDC_NAMES=0 /I"%P%\abi" /I"%P%\include" "%P%\test\conformance.cpp"
%CC% %B% "%P%\test\third_party_winsock.cpp"
%CC% /nologo /MD conformance.obj third_party_winsock.obj descriptors.obj threads.obj /Fe:poc.exe ws2_32.lib synchronization.lib && poc.exe
if "%T%"=="" goto :eof
echo ===== probe of #27297 (%CC%)
set W=%T%\platforms\posix\src\px4\windows
%CC% /nologo /std:c++20 /EHsc /MD /w /permissive- /Zc:preprocessor /utf-8 /I%T%\platforms\posix\include\windows_shim /I%T%\platforms\posix\include /I%W%\include /I%T%\src\include /D__PX4_POSIX /D__PX4_WINDOWS /D_WIN32_WINNT=0x0A00 /DWINVER=0x0A00 /DNOMINMAX /DWIN32_LEAN_AND_MEAN /D_USE_MATH_DEFINES /D_CRT_SECURE_NO_WARNINGS /D_CRT_NONSTDC_NO_DEPRECATE /D_WINSOCK_DEPRECATED_NO_WARNINGS /Dnoreturn_function= "%H%1-pr27297-probe\probe.cpp" %W%\runtime\init.cpp %W%\posix\sys\errno_map.cpp %W%\posix\sys\ioctl.cpp %W%\posix\sys\sysconf.cpp %W%\posix\sys\termios.cpp %W%\posix\sys\time.cpp %W%\posix\proc\env.cpp %W%\posix\proc\ids.cpp %W%\posix\proc\sched.cpp %W%\posix\proc\user.cpp %W%\posix\fs\flock.cpp %W%\posix\fs\mman.cpp %W%\posix\net\if_query.cpp %W%\posix\net\resolver.cpp %W%\posix\net\socket.cpp %W%\posix\net\socket_msvc.cpp %W%\posix\lib\dlfcn.cpp /Fe:probe.exe ws2_32.lib iphlpapi.lib winmm.lib dbghelp.lib psapi.lib && probe.exe
