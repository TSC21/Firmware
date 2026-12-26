#!/bin/bash
# Linux and macOS: build the prototype, measure, and test the life of a vehicle. usage: unix.sh BUILD_FOLDER [ROUNDS] [CYCLES]
B=$(cd "$1" && pwd); R=${2:-5}; N=${3:-1000}; H=$(cd "$(dirname "$0")" && pwd); W=${WORK:-$PWD/arch-work}; mkdir -p "$W/work"; cd "$W"; bad=0
[ "$(uname)" = Darwin ] && LIB=$B/bin/libpx4_embed.dylib || LIB=$B/bin/libpx4_embed.so
F="-O2 -std=c++17 -Wall -Wextra -Wno-missing-field-initializers -isystem $B/mavlink/common -I$H/prototype -I$H/../platforms/posix/embed -isystem $B -isystem $H/../platforms/common -pthread"
P=$H/prototype; [ "$(uname)" = Linux ] && DL=-ldl
for p in one_vehicle game_loop batch repeat life compare typed; do ${CXX:-c++} $F $P/$p.cpp $P/px4_sitl.cpp $P/process_posix.cpp -o $p $DL || bad=1; done
${CXX:-c++} -O2 -std=c++17 -Wall -pthread $H/pingpong.cpp -o pingpong || bad=1
run() { local t=$1; shift; echo "=== $*" | sed "s|$B|BUILD|g; s|$W|WORK|g"; local s=$(date +%s) c=0; if command -v timeout > /dev/null; then timeout -k 5 "$t" "$@" || c=$?; else "$@" || c=$?; fi; echo "--- exit $c, $(($(date +%s) - s)) s"; [ $c = 0 ] || bad=1; }
X="$B/bin/px4 $B/etc"
uname -a; (nproc || sysctl -n hw.ncpu; grep -m1 'model name' /proc/cpuinfo || sysctl -n machdep.cpu.brand_string) 2>/dev/null
run 300 ./pingpong 100000
run 60 ./one_vehicle $X "$W/work/one"
run 900 ./compare $X "$W/work/compare" "$R" 10000 "$LIB"
if [ "$(uname)" = Linux ]; then # the same px4, with something else in the place of its TCP connection
  G="-O2 -std=c++17 -w -I$B/mavlink/common -pthread"; g++ $G $H/bench_step.cpp -o bench_step && g++ $G -fPIC -shared $H/shim.cpp -o shim.so -ldl || bad=1; export SHIM_LIBRARY=$W/shim.so
  echo "=== the same px4 over other connections"; for ((r = 0; r < R; r++)); do for k in tcp unix pipe shm spin inproc; do THREADS=$([ $r = 0 ] && echo 1) timeout 120 ./bench_step $X "$W/work/bench" $k 10000 $((50 + r)) || bad=1; done; done
fi
for t in failures same crash hang fork "pause 5" "orphan 20" "cycles $N"; do run 900 ./life $X "$W/work/life" $t; done
run 120 ./repeat $X "$W/work/repeat" 5
run 120 ./typed $X "$W/work/typed" 3; run 120 ./typed $X "$W/work/typed" 3 fixed
for n in 1 4 8; do run 120 ./game_loop $X "$W/work/game" $n 12; done
for n in 1 2 4 8; do run 300 ./batch $X "$W/work/batch" 40 $n; done
[ $bad = 0 ] && echo "RESULT good" || { echo "RESULT bad"; for f in $(find "$W" -name px4.log | head -5); do echo "--- $f"; tail -n 15 "$f"; done; }
exit $bad
