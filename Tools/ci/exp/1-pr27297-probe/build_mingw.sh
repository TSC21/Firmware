#!/bin/bash
# build_mingw.sh PR_TREE OUT: links #27297's layer unmodified, with the flags its CMake uses for MinGW
set -e
T=$1; O=$2; W=$T/platforms/posix/src/px4/windows; H=$(cd "$(dirname "$0")" && pwd)
CXX=${CXX:-x86_64-w64-mingw32-g++-posix}
F="-std=c++17 -O1 -w -fpermissive -I$T/platforms/posix/include/windows_shim -I$T/platforms/posix/include -I$W/include -I$T/src/include
 -D__PX4_POSIX -D__PX4_WINDOWS -D_GNU_SOURCE -D_WIN32_WINNT=0x0A00 -DWINVER=0x0A00 -DNOMINMAX -DWIN32_LEAN_AND_MEAN -D_USE_MATH_DEFINES -DWINSOCK_API_LINKAGE= -Dnoreturn_function=__attribute__((noreturn))"
$CXX $F "$H/probe.cpp" $W/runtime/init.cpp $W/posix/sys/{errno_map,ioctl,sysconf,termios}.cpp $W/posix/proc/{env,ids,sched,user}.cpp \
 $W/posix/fs/{flock,mman}.cpp $W/posix/net/{if_query,resolver,socket,socket_wrap}.cpp $W/posix/lib/dlfcn.cpp -o "$O" -static \
 -Wl,--wrap=socket,--wrap=bind,--wrap=listen,--wrap=accept,--wrap=connect,--wrap=setsockopt,--wrap=shutdown,--wrap=recv,--wrap=send,--wrap=recvfrom,--wrap=sendto,--wrap=strerror \
 -lws2_32 -liphlpapi -lwinmm -ldbghelp -lpsapi
