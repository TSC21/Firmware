#!/bin/bash
# run_all.sh OUT [WINE]: native Linux first (proves the test), then MinGW, then Wine
set -e
H=$(cd "$(dirname "$0")" && pwd); O=$1; WINE=$2; mkdir -p "$O"; cd "$O"
g++ -std=c++17 -O1 -Wall -Wextra "$H"/test/*.cpp -o conf_linux -pthread
echo "== Linux, native libc"; ./conf_linux
X="${CXX:-x86_64-w64-mingw32-g++-posix} -std=c++17 -O1 -Wall -Wextra -D_WIN32_WINNT=0x0A00 -DWIN32_LEAN_AND_MEAN -DNOMINMAX"
$X -I"$H"/abi -c "$H"/src/descriptors.cpp -o descriptors.o
$X -I"$H"/abi -I"$H"/include -c "$H"/src/threads.cpp -o threads.o
$X -DNO_OLDNAMES -I"$H"/abi -isystem "$H"/include -c "$H"/test/conformance.cpp -o conformance.o
$X -c "$H"/test/third_party_winsock.cpp -o third.o
$X conformance.o third.o descriptors.o threads.o -o conf_mingw.exe -static -lws2_32 -lsynchronization -Wl,-Map,conf.map
echo "members of libwinpthread in the link: $(grep -c 'libwinpthread.a(' conf.map || true)"
if [ -n "$WINE" ]; then echo "== MinGW build under $("$WINE" --version 2>/dev/null | tail -1)"; "$WINE" ./conf_mingw.exe; fi
