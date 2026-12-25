#!/bin/bash
# Second step of the honest attempt with current Cygwin: repair by hand what the first step found, then go on after errors.
# $1: sitl or a firmware target
. "$(dirname "$0")/lib.sh"
target=$1; export PATH=/usr/local/bin:/usr/bin:$PATH LIMIT=5400
TAIL=30 run versions 'uname -a; cmake --version | head -1; gcc --version | head -1; python3 --version; arm-none-eabi-gcc --version | head -1'
run genromfs 'cd /tmp && git clone -q https://github.com/chexum/genromfs.git && cd genromfs && make && cp genromfs.exe /usr/local/bin/'
# repair 1: a folder whose Cygwin path is the same as its Windows path, for ARM's GCC
mkdir -p /cygdrive/c/px4 /px4; mount -o binary,noacl,posix=0 C:/px4 /px4; mount | grep px4; cd /px4 || exit 1
run clone 'git clone --recursive -j8 --shallow-submodules https://github.com/PX4/PX4-Autopilot.git'
cd PX4-Autopilot || exit 1
# repair 2: setuptools with pkg_resources, for the UAVCAN compiler
run pip-build "python3 -m pip install --user 'setuptools<=81.0.0' 'empy>=3.3,<4' kconfiglib jsonschema future pyyaml toml packaging jinja2 cerberus pyros-genmsg pyserial six"
# repair 3: NuttX asks incdir.exe for the include option with a converted path in it, which cannot be used as a prefix
python3 - <<'PY'
p='platforms/nuttx/NuttX/Make.defs.in'; s=open(p).read()
a="  CONFIG_CYGWIN_WINTOOL := y\n"; assert s.count(a)==1
s=s.replace(a,a+"  DEFINE_PREFIX := -D\n  INCDIR_PREFIX := -I\n  INCSYSDIR_PREFIX := -isystem\n")
# repair 6: NuttX puts the path of the archive with backslashes into a shell command, and the shell takes them away
b="include $(TOPDIR)/tools/Config.mk\n"; assert s.count(b)==1
s=s.replace(b,b+"ifneq (, $(findstring CYGWIN, $(shell uname)))\n  CONVERT_PATH = $1\nendif\n")
open(p,'w',newline='\n').write(s)
PY
# repair 4: Zenoh off, because idlc of Cyclone DDS does not link on Cygwin
sed -i -E 's/^CONFIG_MODULES_ZENOH=y/CONFIG_MODULES_ZENOH=n/; /^CONFIG_ZENOH_/d' boards/px4/sitl/default.px4board
# repair 5: FIONREAD comes from asm/socket.h on Cygwin, as mavlink_shell.cpp and thoneflow.cpp know
for f in platforms/posix/src/px4/common/SerialImpl.cpp src/drivers/osd/msp_osd/MspV1.cpp; do
	n=$(grep -n '^#include' $f | tail -1 | cut -d: -f1); sed -i "${n}a #ifdef __PX4_CYGWIN\n#include <asm/socket.h>\n#endif" $f
done
git diff | cat
export GIT_SUBMODULES_ARE_EVIL=1
if [ "$target" = sitl ]; then t=px4_sitl_default; else t=$target; fi
run build "make $t j=\"5 -k 0\""; summary build
grep -E -A3 'fatal error:|: error:|Error [0-9]+$' "$out/build.log" | cut -c1-260 | head -150
if [ "$target" = sitl ] && [ -e build/px4_sitl_default/bin/px4.exe ]; then
	ls -la build/px4_sitl_default/bin/px4.exe
	mkdir -p /tmp/sih && cd /tmp/sih && P=/px4/PX4-Autopilot/build/px4_sitl_default
	export PX4_SIM_MODEL=sihsim_quadx
	(timeout 260 $P/bin/px4 -d -w /tmp/sih -s etc/init.d-posix/rcS $P/etc > "$out/fly.log" 2>&1 &)
	for i in $(seq 40); do grep -q 'Ready for takeoff' "$out/fly.log" && break; sleep 1; done; echo "ready after $i s"
	simtime() { timeout 20 $P/bin/px4-listener vehicle_local_position 1 > /tmp/sih/pos.txt 2>&1; awk '/ timestamp: /{print $2; exit}' /tmp/sih/pos.txt; } # no pipe: a client whose reader leaves can stop px4
	s1=$(simtime); w1=$(date +%s%N); sleep 20; s2=$(simtime); w2=$(date +%s%N); echo "REAL TIME FACTOR $(awk -v a=$s1 -v b=$s2 -v c=$w1 -v d=$w2 'BEGIN{printf "%.3f (%.2f s simulated in %.2f s)", (b-a)*1000/(d-c), (b-a)/1e6, (d-c)/1e9}')"
	timeout 20 $P/bin/px4-commander takeoff; echo "takeoff exit $?"; sleep 40
	simtime; grep -E '^ +(x|y|z|vz):' /tmp/sih/pos.txt
	timeout 20 $P/bin/px4-commander land; echo "land exit $?"; sleep 45; timeout 20 $P/bin/px4-listener vehicle_land_detected 1 > /tmp/sih/land.txt 2>&1; grep landed /tmp/sih/land.txt; timeout 20 $P/bin/px4-shutdown; sleep 3
	cd /px4/PX4-Autopilot
	tail -80 "$out/fly.log" | cut -c1-200
fi
ls -la build/*/*.px4 2>/dev/null; [ -e build/$t/$t.px4 ] || [ -e build/$t/bin/px4.exe ]
