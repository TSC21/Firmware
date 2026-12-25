#!/bin/bash
# The honest attempt: current Cygwin, current Python packages, CMake, Ninja, and the ARM GCC of the version that PX4 uses.
# $1: sitl or a firmware target
. "$(dirname "$0")/lib.sh"
target=$1; export PATH=/usr/local/bin:/usr/bin:$PATH
TAIL=30 run versions 'uname -a; id -un; cmake --version | head -1; ninja --version; make --version | head -1; gcc --version | head -1; python3 --version; python3 -m pip --version; git --version; arm-none-eabi-gcc --version | head -1; du -sh /cygdrive/c/gcc-arm 2>/dev/null'
run genromfs 'cd /tmp && git clone -q https://github.com/chexum/genromfs.git && cd genromfs && make && cp genromfs.exe /usr/local/bin/'
mkdir -p /cygdrive/c/px4 && cd /cygdrive/c/px4 || exit 1
run clone 'git clone --recursive -j8 --shallow-submodules https://github.com/PX4/PX4-Autopilot.git'
cd PX4-Autopilot || exit 1
git log -1 --format='%H %cd %s'
echo; echo "########## Which packages of Tools/setup/requirements.txt have a wheel that Cygwin's Python takes?"
grep -v '^$' Tools/setup/requirements.txt | while read -r p; do
	timeout 120 python3 -m pip install --dry-run --quiet --only-binary :all: --user "$p" > "$out/wheel.txt" 2>&1 && echo "WHEEL yes $p" || echo "WHEEL no  $p | $(grep -m1 -o 'No matching distribution found for .*\|ERROR: .*' "$out/wheel.txt" | cut -c1-150)"
done
LIMIT=900 run pip-build "python3 -m pip install --user 'empy>=3.3,<4' kconfiglib jsonschema future pyyaml toml packaging jinja2 cerberus pyros-genmsg pyserial six"
if [ $? != 0 ]; then
	LIMIT=900 run pip-build-2 "python3 -m pip install --user 'empy>=3.3,<4' kconfiglib 'jsonschema<4.18' future pyyaml toml packaging jinja2 cerberus pyros-genmsg pyserial six"
fi
export LIMIT=3600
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
