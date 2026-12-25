#!/bin/bash
# The console part of docs/en/dev_setup/dev_env_windows_cygwin.md, in the console of the toolchain.
# $1: version of PX4 (main: the commands exactly as the page prints them). The rest: firmware targets.
. "$(dirname "$0")/lib.sh"
ref=$1; shift
TAIL=30 run versions 'uname -a; cmake --version | head -1; ninja --version; make --version | head -1; gcc --version | head -1; python3 --version; python --version; pip3 --version; git --version; arm-none-eabi-gcc --version | head -1; java -version 2>&1 | head -1; cygcheck -c cygwin | tail -1; genromfs -h 2>&1 | head -1; du -sh /cygdrive/c/PX4'
run pip-page 'pip3 install --user kconfiglib jsonschema future'
cd ~ && pwd
if [ "$ref" = main ]; then
	run clone 'git clone --recursive -j8 https://github.com/PX4/PX4-Autopilot.git'
	run cd-as-printed 'cd Firmware'
else
	run clone "git clone --recursive -j8 --depth 1 --shallow-submodules -b $ref https://github.com/PX4/PX4-Autopilot.git"
fi
cd PX4-Autopilot || exit 1
git log -1 --format='%H %cd %s'
bad=0
if [ "$ref" = main ]; then
	run sitl-jmavsim 'make px4_sitl jmavsim' || bad=1
	run sitl 'make px4_sitl' || bad=1
else
	run sitl 'make px4_sitl_default' || bad=1
fi
for t in "$@"; do run "$t" "make $t" || bad=1; done
if [ "$ref" = main ]; then
	echo; echo "########## What fails behind the first errors: add the Python modules that are missing, one after the other"
	again more-sitl 'make px4_sitl'
	for t in "$@"; do again "more-$t" "make $t"; done
fi
ls -la build/*/*.px4 build/*/bin/px4* 2>/dev/null | head
exit $bad
