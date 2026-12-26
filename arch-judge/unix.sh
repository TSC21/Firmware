#!/bin/bash
# unix.sh BUILD REPO: Linux and macOS: the first two pull requests, driven by arch-os's object without any topic
B=$(cd "$1" && pwd); R=$(cd "$2" && pwd); H=$(cd "$(dirname "$0")" && pwd); W=${WORK:-$PWD/judge-work}; mkdir -p "$W"; cd "$W"; bad=0
F="-O2 -std=c++17 -Wall -Wextra -Wno-missing-field-initializers -isystem $B/mavlink/common -I$H -pthread"; [ "$(uname)" = Linux ] && DL=-ldl
for p in flight life; do ${CXX:-c++} $F $H/$p.cpp $H/px4_sitl.cpp $H/process_posix.cpp -o $p $DL || exit 1; done
run() { echo "=== $*" | sed "s|$B|BUILD|g; s|$W|WORK|g"; local s=$SECONDS c=0; "$@" || c=$?; echo "--- exit $c, $((SECONDS - s)) s"; [ $c = 0 ] || bad=1; }
left() { echo "left over: $(ps -axo pid,command | grep -E 'bin/px4|init.d-posix/rcS' | grep -v grep | wc -l)"; ps -axo pid,command | grep -E 'bin/px4|init.d-posix/rcS' | grep -v grep | cut -c1-140 | head -5; }
uname -a; uptime; (nproc || sysctl -n hw.ncpu) 2>/dev/null; X="$B/bin/px4 $B/etc"
run python3 $R/test/test_simulator_owns_px4.py "$B"
run ./flight $X "$W/f1" 1 5; run ./flight $X "$W/f4" 4 3; left
for t in failures same crash "pause 3" hang fork "orphan 20" "cycles 100"; do run ./life $X "$W/of-life" $t; done; left
run ./flight $X "$W/boot" boot 40; sleep 3; left
[ $bad = 0 ] && echo "RESULT good" || { echo "RESULT bad"; for f in $(find "$W" -name px4.log | head -4); do echo "--- $f"; tail -n 12 "$f"; done; }; exit $bad
