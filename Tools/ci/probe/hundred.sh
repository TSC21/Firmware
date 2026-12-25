#!/bin/bash
# hundred.sh BUILD_FOLDER N: N flights in one process with the example of the branch, counted and timed
B=$1; N=${2:-100}; P=$(dirname "$0"); O=${RUNNER_TEMP:-/tmp}/hundred; mkdir -p $O; CC=cc; command -v cc > /dev/null || CC=gcc
F="-std=gnu11 -O2 -w -Iplatforms/posix/embed -I$B/mavlink/common"; set -e
$CC $F -DPX4_EMBED_BUILD -Dpx4_embed_step=timed_step -Dpx4_embed_start=timed_start -Dpx4_embed_stop=timed_stop -c platforms/posix/embed/example/host.c -o $O/host.o
$CC $F -c $P/count.c -o $O/count.o
if [ "$OS" = Windows_NT ]; then $CC $O/host.o $O/count.o $B/bin/px4_embed.dll -o $B/bin/hundred.exe; X=$B/bin/hundred.exe
else $CC $O/host.o $O/count.o -o $O/hundred -L$B/bin -lpx4_embed -Wl,-rpath,$PWD/$B/bin -lm; X=$O/hundred; fi
c=0; $X $B/etc $O/work $N > $O/out.txt || c=$?
echo "HUNDRED exit $c, good $(grep -c ' good: ' $O/out.txt), bad $(grep -c 'BAD' $O/out.txt)"; grep -E "BAD|COUNT" $O/out.txt; exit $c
