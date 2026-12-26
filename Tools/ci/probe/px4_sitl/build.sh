#!/bin/sh
# build.sh PX4_SOURCE OUTPUT [extra compiler flags]: the library and the examples, against the messages of that px4 build
set -e
here=$(cd "$(dirname "$0")" && pwd); px4=$1; build=$px4/build/px4_sitl_default; out=$2; shift 2
mkdir -p "$out/gen"
"$here/gen_topics.sh" "$build" > "$out/gen/topic_ids.hpp"
flags="-std=c++17 -O2 -g1 -Wall -Wextra -fno-exceptions -fno-rtti -I$here/include -isystem $build/mavlink -isystem $out/gen -isystem $build -isystem $px4/platforms/common -isystem $px4/platforms/common/include -isystem $px4/src/include $*"
for f in autopilot connection launcher process_posix sensor_messages topic_messages; do ${CXX:-g++} $flags -c "$here/src/$f.cpp" -o "$out/$f.o"; done
rm -f "$out/libpx4_sitl.a"; ar rcs "$out/libpx4_sitl.a" "$out"/*.o
for e in "$here"/examples/*.cpp "$here"/tests/*.cpp; do case "$(uname)$e" in Darwin*faults.cpp|Darwin*service.cpp) continue;; esac; ${CXX:-g++} $flags "$e" "$out/libpx4_sitl.a" -o "$out/$(basename "$e" .cpp)" -lpthread -ldl; done
ls "$out" | grep -v '\.o$'
