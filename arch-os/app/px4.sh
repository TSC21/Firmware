#!/bin/bash
# PX4 for Android: px4.sh ABI OUTPUT, from the root of PX4. The program, its scripts, and the headers that the app needs
set -e; ABI=$1; O=$2; N=${ANDROID_NDK_LATEST_HOME:-$ANDROID_NDK_HOME}; B=$PWD/build/android-$ABI; H=$PWD/arch-os/android; L=$N/toolchains/llvm/prebuilt/linux-x86_64/bin
F="-include $H/compat.h -Wno-error=user-defined-warnings -Wno-error=deprecated-declarations -Wno-user-defined-warnings"
cmake -S . -B $B -G Ninja -DCONFIG=px4_sitl_android -DCMAKE_TOOLCHAIN_FILE=$N/build/cmake/android.toolchain.cmake -DANDROID_ABI=$ABI -DANDROID_PLATFORM=android-34 -DANDROID_STL=c++_static \
	-DCMAKE_HAVE_LIBC_PTHREAD=1 -DUSE_LD_GOLD=OFF "-DCMAKE_CXX_FLAGS=$F" "-DCMAKE_C_FLAGS=$F" > cmake.log 2>&1 || { tail -30 cmake.log; exit 1; }
ninja -C $B -j5 px4 romfs_gen_files_target > build.log 2>&1 || { grep -E "error:|undefined symbol" -A4 build.log | head -40; exit 1; }
mkdir -p $O/{lib/$ABI,bin,include/uORB/topics}; cp $B/bin/px4 $O/lib/$ABI/libpx4.so; $L/llvm-strip $O/lib/$ABI/libpx4.so; cp $B/bin/px4-alias.sh $O/bin/; cp -rL $B/etc $O/etc
cp -r $B/mavlink $O/include/; cp $B/uORB/topics/*.h $O/include/uORB/topics/; cp platforms/common/uORB/uORB.h $O/include/uORB/; git describe --always --tags > $O/version; du -sh $O; ls -la $O/lib/$ABI
