#!/bin/bash
# commits.sh FIRST LAST: every commit from FIRST to LAST builds and works by itself. Then the tests of LAST, as PX4's CI and the guide run them
cp -r lane /tmp/lane; bad=0; O=Tools/simulation/px4_sitl
for c in $(git rev-list --reverse $1~1..$2); do git checkout -q -f $c || exit 1; echo "== $(git log -1 --format='%h %s')"
	make px4_sitl_default > build.log 2>&1; r=$?; [ $r = 0 ] || { echo "BAD build"; grep -E "error|FAILED" build.log | head; bad=1; continue; }; w="px4"
	[ -d src/modules/simulation/simulator_link ] || { echo "RESULT it builds, and has no link yet"; continue; }
	python3 /tmp/lane/first.py beside $PWD/build/px4_sitl_default /tmp/beside 2000 2>&1 | grep -aE "^RESULT|Error" || bad=1
	if grep -q "add_library(px4_library" platforms/posix/CMakeLists.txt; then cmake --build build/px4_sitl_default --target px4_library > build.log 2>&1 || { echo "BAD library"; grep -E "error|FAILED" build.log | head; bad=1; continue; }; w="$w, the library"; python3 /tmp/lane/first.py inside $PWD/build/px4_sitl_default /tmp/inside 2000 2>&1 | grep -aE "^RESULT|Error" || bad=1; fi
	if [ -f $O/CMakeLists.txt ]; then rm -rf build/object; cmake -S $O -B build/object -G Ninja -DBUILD_TESTING=ON -DPX4=$PWD/build/px4_sitl_default/bin/px4 -DPX4_LIBRARY=$PWD/build/px4_sitl_default/bin/libpx4.so > cmake.log 2>&1 && cmake --build build/object > object.log 2>&1 || { echo "BAD object"; grep -E "error|FAILED" object.log cmake.log | head; bad=1; continue; }; w="$w, the object with its tests ($(grep -c warning object.log) warnings)"; fi; echo "builds: $w"; done
echo "=== the end of the group: the object's tests"; ctest --test-dir build/object -j 4 --output-on-failure 2>&1 | grep -vE "Start |Passed" | tail -50 | cut -c1-220; [ ${PIPESTATUS[0]} = 0 ] || bad=1
echo "=== the tests that need lockstep, as PX4's CI runs them"; make tests_vtest_moving 2>&1 | grep -E "tests passed|tests failed|\*\*\*|Failed|error:" | head -30; [ ${PIPESTATUS[0]} = 0 ] || bad=1; echo "RESULT group: $([ $bad = 0 ] && echo good || echo BAD)"; exit $bad
