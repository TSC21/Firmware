#!/bin/bash
# Windows, and Wine: the programs are built. usage: windows.sh BUILD_FOLDER [ROUNDS] [CYCLES]     WINE=wine
B=$1; R=${2:-5}; N=${3:-1000}; W=${WORK:-$PWD/arch-work}; mkdir -p "$W/work"; bad=0; D=$B/arch-os
run() { local t=$1; shift; echo "=== $*" | sed "s|$B|BUILD|g; s|$W|WORK|g"; local s=$(date +%s) c=0; timeout -k 5 "$t" $WINE "$@" || c=$?; echo "--- exit $c, $(($(date +%s) - s)) s"; [ $c = 0 ] || bad=1; }
X="$B/bin/px4.exe $B/etc"
run 300 $D/pingpong.exe ${PINGS:-100000}
run 60 $D/one_vehicle.exe $X "$W/work/one"
run 900 $D/compare.exe $X "$W/work/compare" "$R" 10000 $B/bin/px4_embed.dll
for t in failures same crash "pause 5" "orphan 20" "cycles $N"; do run 900 $D/life.exe $X "$W/work/life" $t; done
run 120 $D/repeat.exe $X "$W/work/repeat" 5
run 120 $D/typed.exe $X "$W/work/typed" 3; run 120 $D/typed.exe $X "$W/work/typed" 3 fixed
for n in 1 4 8; do run 120 $D/game_loop.exe $X "$W/work/game" $n 12; done
for n in 1 2 4 8; do run 300 $D/batch.exe $X "$W/work/batch" 40 $n; done
[ $bad = 0 ] && echo "RESULT good" || { echo "RESULT bad"; for f in $(find "$W" -name px4.log | head -5); do echo "--- $f"; tail -n 15 "$f"; done; }
exit $bad
