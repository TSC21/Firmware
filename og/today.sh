#!/bin/bash
# The honest attempt: current Cygwin, current Python packages, CMake, Ninja, and the ARM GCC of the version that PX4 uses.
# $1: sitl or a firmware target
. "$(dirname "$0")/lib.sh"
target=$1; export PATH=/usr/local/bin:/usr/bin:$PATH
TAIL=30 run versions 'uname -a; id -un; cmake --version | head -1; ninja --version; make --version | head -1; gcc --version | head -1; python3 --version; python3 -m pip --version; git --version; arm-none-eabi-gcc --version | head -1; du -sh --exclude=/proc --exclude=/cygdrive --exclude=/dev /; du -sh /cygdrive/c/gcc-arm 2>/dev/null'
run genromfs 'cd /tmp && git clone -q https://github.com/chexum/genromfs.git && cd genromfs && make && cp genromfs.exe /usr/local/bin/'
mkdir -p /cygdrive/c/px4 && cd /cygdrive/c/px4 || exit 1
run clone 'git clone --recursive -j8 --shallow-submodules https://github.com/PX4/PX4-Autopilot.git'
cd PX4-Autopilot || exit 1
git log -1 --format='%H %cd %s'
run pip-all 'python3 -m pip install --user -r Tools/setup/requirements.txt'
if [ $? != 0 ]; then
	echo "########## One by one"
	grep -v '^$' Tools/setup/requirements.txt | while read -r p; do
		LIMIT=600 run "pip-$(echo "$p" | tr -cd 'a-z0-9-')" "python3 -m pip install --user '$p'" > "$out/one.txt" 2>&1; grep RESULT "$out/one.txt"
		grep -q 'exit=0' "$out/one.txt" || tail -n 4 "$out/one.txt" | cut -c1-240
	done
fi
if [ "$target" = sitl ]; then
	again sitl 'make px4_sitl_default j="5 -k 0"'
	last=$(ls -t "$out"/sitl-?.log | head -1); summary "$(basename "$last" .log)"
	ls -la build/px4_sitl_default/bin/px4.exe
else
	echo "########## In a folder below /cygdrive, as the old toolchain does it"
	again fw-cygdrive "make $target"
	echo "########## In a folder whose Cygwin path is the same as its Windows path: C:/px4 mounted as /px4"
	mkdir -p /px4; mount -o binary,noacl,posix=0 C:/px4 /px4; mount | grep px4
	cd /px4/PX4-Autopilot && rm -rf build && git -C platforms/nuttx/NuttX/nuttx clean -dXfq; git -C platforms/nuttx/NuttX/apps clean -dXfq
	again fw-mount "make $target j=\"5 -k 0\""
	last=$(ls -t "$out"/fw-mount-?.log | head -1); summary "$(basename "$last" .log)"
	ls -la build/*/*.px4
fi
