#!/bin/bash
# Is Cygwin needed for a firmware build without WSL2? The same firmware, unmodified main, in MSYS2, whose runtime gives
# native programs Windows paths by itself. $1: firmware target
export OG_OUT=/c/og; . "$(dirname "$0")/lib.sh"
target=$1; export PATH=/usr/local/bin:/usr/bin:/c/gcc-arm/bin LIMIT=5400
run packages 'pacman -Sy --noconfirm --needed base-devel gcc cmake ninja git unzip python python-pip'
TAIL=30 run versions 'uname -a; cmake --version | head -1; ninja --version; gcc --version | head -1; python3 --version; python3 -m pip --version; git --version; arm-none-eabi-gcc --version | head -1; which xxd flock make'
run genromfs 'cd /tmp && git clone -q https://github.com/chexum/genromfs.git && cd genromfs && make && mkdir -p /usr/local/bin && cp genromfs.exe /usr/local/bin/'
mkdir -p /c/px4 && cd /c/px4 || exit 1
run clone 'git clone --recursive -j8 --shallow-submodules https://github.com/PX4/PX4-Autopilot.git'
cd PX4-Autopilot || exit 1
git log -1 --format='%H %cd %s'
# jsonschema 4.18 and newer need a Rust compiler here, 4.17 stumbles over PX4's schema
run pip-build "python3 -m pip install --user --break-system-packages 'setuptools<=81.0.0' 'empy>=3.3,<4' kconfiglib jsonschema==3.2.0 future pyyaml toml packaging jinja2 cerberus pyros-genmsg pyserial six"
# the only change to PX4: -include and its path as two arguments, so that the runtime sees a path and converts it
python3 - <<'PY'
p='platforms/nuttx/cmake/px4_impl_os.cmake'; s=open(p).read()
a='list(APPEND cxx_flags -include${PX4_SOURCE_DIR}/platforms/nuttx/NuttX/include/cxx/abs_overloads.hpp)'; assert s.count(a)==1
open(p,'w',newline='\n').write(s.replace(a,'add_compile_options("$<$<COMPILE_LANGUAGE:CXX>:SHELL:-include ${PX4_SOURCE_DIR}/platforms/nuttx/NuttX/include/cxx/abs_overloads.hpp>")'))
PY
git diff | cat
export GIT_SUBMODULES_ARE_EVIL=1
export PATH=$PATH:$HOME/.local/bin
run build "make $target j=\"5 -k 0\""; summary build
grep -E -A3 'fatal error:|: error:|Error [0-9]+$' "$out/build.log" | cut -c1-260 | head -120
git status --short | head -5
ls -la build/*/*.px4 build/*/*.bin 2>/dev/null; [ -e build/$target/$target.px4 ]
