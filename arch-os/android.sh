#!/bin/bash
# What stops PX4 SITL from being built with the Android NDK? Lists every error by kind.
N=${ANDROID_NDK_LATEST_HOME:-$ANDROID_NDK_HOME}; echo "NDK $(sed -n 's/Pkg.Revision = //p' $N/source.properties)"; B=build/android
# CMAKE_HAVE_LIBC_PTHREAD: bionic has the threads in libc, and CMake's test program does not compile with PX4's flags
cmake -S . -B $B -G Ninja -DCONFIG=px4_sitl_embed -DCMAKE_TOOLCHAIN_FILE=$N/build/cmake/android.toolchain.cmake -DANDROID_ABI=x86_64 -DANDROID_PLATFORM=android-30 -DANDROID_STL=c++_static -DCMAKE_HAVE_LIBC_PTHREAD=1 > cmake.log 2>&1; echo "cmake: exit $?"; grep -iE "error|warning" -A6 cmake.log | head -60; tail -5 cmake.log
ninja -C $B -j5 -k 0 px4 > build.log 2>&1; echo "ninja: exit $?"
grep -E "error:|undefined symbol|fatal error" build.log | sed 's|/home/runner/work/Firmware/Firmware/||g' | sort | uniq -c | sort -rn | head -80; tail -3 build.log
X=$N/toolchains/llvm/prebuilt/linux-x86_64/bin/x86_64-linux-android30-clang++; P=arch-os/prototype
echo "=== the program side"; $X -O2 -std=c++17 -Wall -Wextra -Wno-missing-field-initializers -isystem $B/mavlink/common -I$P -static-libstdc++ $P/one_vehicle.cpp $P/px4_sitl.cpp $P/process_posix.cpp -o one_vehicle && echo "prototype builds for Android" && file one_vehicle
