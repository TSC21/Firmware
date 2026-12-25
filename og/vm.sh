#!/bin/bash
# What the Ubuntu guide needs on a clean Ubuntu 24.04, in a virtual machine without a graphics card (a GitHub runner is one).
# $1: --no-sim-tools or nothing
export DEBIAN_FRONTEND=noninteractive
used() { du -sxm --exclude=/work --exclude=/proc --exclude=/sys / 2>/dev/null | cut -f1; }
apt-get -qq update && apt-get -qq install -y git sudo lsb-release ca-certificates wget curl > /dev/null
u0=$(used); echo "NEEDS start: $u0 MB used, $(nproc) processors, $(free -g | awk '/Mem/{print $2}') GB memory, virtualisation: $(systemd-detect-virt 2>/dev/null || cat /sys/class/dmi/id/sys_vendor)"
t=$SECONDS; git clone -q --recursive https://github.com/PX4/PX4-Autopilot.git /px4 || exit 1
u1=$(used); echo "NEEDS clone: $((u1 - u0)) MB, $((SECONDS - t)) s"
t=$SECONDS; bash /px4/Tools/setup/ubuntu.sh $1 > /setup.log 2>&1; echo "setup exit $?"; tail -3 /setup.log
u2=$(used); echo "NEEDS setup $1: $((u2 - u1)) MB on disk, $((SECONDS - t)) s, apt: $(grep -h -o -E 'Need to get [0-9.,]+ [kMG]?B' /setup.log | tr '\n' ';')"
cd /px4; git config --global --add safe.directory '*'
for b in px4_fmu-v6x_default px4_sitl_default; do
	t=$SECONDS; make $b > /$b.log 2>&1; echo "NEEDS build $b: exit $?, $((SECONDS - t)) s, peak folder $(du -sm build/$b | cut -f1) MB"; tail -2 /$b.log | cut -c1-200
done
u3=$(used); echo "NEEDS all: $((u3 - u0)) MB on top of Ubuntu"
if [ -z "$1" ]; then
	(HEADLESS=1 timeout 240 make px4_sitl gz_x500 > /gz.log 2>&1 < /dev/zero &)
	sleep 150; echo "NEEDS Gazebo without a window:"; timeout 20 gz topic -e -t /stats -n 3 | grep -E 'real_time_factor|sim_time|sec' | tail -8
	grep -E 'Ready for takeoff|ERROR|WARN' /gz.log | head -8 | cut -c1-200
fi
