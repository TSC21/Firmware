#!/bin/bash
# windows.sh BUILD: the programs are built. The first two pull requests on top of #27297, driven by arch-os's object without any topic
B=$1; W=${WORK:-$PWD/judge-work}; mkdir -p "$W"; bad=0; X="$B/bin/px4.exe $B/etc"
run() { echo "=== $*" | sed "s|$B|BUILD|g; s|$W|WORK|g"; local s=$SECONDS c=0; timeout -k 5 600 "$@" || c=$?; echo "--- exit $c, $((SECONDS - s)) s"; [ $c = 0 ] || bad=1; }
left() { echo "left over: $(tasklist | grep -c -i px4.exe)"; }
nproc; run $B/judge/flight.exe $X "$W/f1" 1 5; run $B/judge/flight.exe $X "$W/f4" 4 3; [ -x $B/judge/flight_cl.exe ] && run $B/judge/flight_cl.exe $X "$W/fcl" 1 3; left
for t in failures same crash "pause 3" "orphan 20" "cycles 100"; do run $B/judge/life.exe $X "$W/of-life" $t; done; left
run $B/judge/flight.exe $X "$W/boot" boot 40; sleep 3; left
[ $bad = 0 ] && echo "RESULT good" || { echo "RESULT bad"; for f in $(find "$W" -name px4.log | head -4); do echo "--- $f"; tail -n 12 "$f"; done; }; exit $bad
