#!/bin/bash
# What stands behind the first errors of current main in the toolchain of the page (v0.9): each known obstacle is
# taken away by hand, then the build goes on after errors (-k 0) and every error is counted.
. "$(dirname "$0")/lib.sh"
target=$1; export PX4_SBOM_DISABLE=1   # generate_sbom.py needs Python 3.7
run pip-page 'pip3 install --user kconfiglib jsonschema future'
cd ~ && run clone 'git clone --recursive -j8 https://github.com/PX4/PX4-Autopilot.git'
cd PX4-Autopilot || exit 1
# mavgen needs int.bit_count() of Python 3.10; idlc of Cyclone DDS wants CMake 3.16
sed -i -E 's/value\.bit_count\(\)/bin(value).count("1")/' src/modules/mavlink/mavlink/pymavlink/generator/mavparse.py
grep -rn 'bit_count()' src/modules/mavlink/mavlink/pymavlink/generator/*.py | head
sed -i -E 's/cmake_minimum_required\(VERSION 3\.16\)/cmake_minimum_required(VERSION 3.14)/' src/lib/cdrstream/cyclonedds/CMakeLists.txt
git config --global protocol.file.allow always
export GIT_SUBMODULES_ARE_EVIL=1       # keep the two changes in the submodules
again build "make $target j=\"5 -k 0\""
last=$(ls -t "$out"/build-?.log | head -1); summary "$(basename "$last" .log)"
grep -n -B1 -A3 -E ' error: |Error [0-9]' "$last" | cut -c1-260 | head -120
ls -la build/*/*.px4 build/*/bin/px4.exe 2>/dev/null
