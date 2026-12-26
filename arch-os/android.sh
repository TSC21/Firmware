#!/bin/bash
# PX4 SITL and the prototype for Android: build, run as a program (adb shell), run inside an app on an emulator
H=$PWD/arch-os; N=${ANDROID_NDK_LATEST_HOME:-$ANDROID_NDK_HOME}; S=${ANDROID_HOME:-/usr/local/lib/android/sdk}; B=$PWD/build/android; L=$N/toolchains/llvm/prebuilt/linux-x86_64/bin; set -x +e
sed -n 's/Pkg.Revision = //p' $N/source.properties
F="-include $H/android/compat.h -Wno-error=user-defined-warnings -Wno-error=deprecated-declarations -Wno-user-defined-warnings"
cmake -S . -B $B -G Ninja -DCONFIG=px4_sitl_android -DCMAKE_TOOLCHAIN_FILE=$N/build/cmake/android.toolchain.cmake -DANDROID_ABI=x86_64 -DANDROID_PLATFORM=android-34 -DANDROID_STL=c++_static -DCMAKE_HAVE_LIBC_PTHREAD=1 -DUSE_LD_GOLD=OFF "-DCMAKE_CXX_FLAGS=$F" "-DCMAKE_C_FLAGS=$F" > cmake.log 2>&1 || { tail -30 cmake.log; exit 1; }
ninja -C $B -j5 -k 0 px4 romfs_gen_files_target > build.log 2>&1; echo "ninja: exit $?"; { set +x; } 2>/dev/null
grep -E "error:|undefined symbol|fatal error" build.log | sed 's|/home/runner/work/Firmware/Firmware/||g' | sort | uniq -c | sort -rn | head -60; grep -A14 '^FAILED' build.log | cut -c1-600 | tail -40; tail -2 build.log
[ -x $B/bin/px4 ] || exit 1; file $B/bin/px4; $L/llvm-readelf -d $B/bin/px4 | grep NEEDED
O=$PWD/out; mkdir -p $O/bin; cp $B/bin/px4 $B/bin/px4-alias.sh $O/bin/; $L/llvm-strip -g $O/bin/px4; cp -rL $B/etc $O/etc; ls -la $O/bin
P=$H/prototype; X="$L/x86_64-linux-android34-clang++ -O2 -std=c++17 -w -isystem $B/mavlink/common -isystem $B -isystem $PWD/platforms/common -I$P -static-libstdc++"
for p in one_vehicle life batch repeat; do $X $P/$p.cpp $P/px4_sitl.cpp $P/process_posix.cpp -o $O/bin/$p || exit 1; done; $X -pthread $H/pingpong.cpp -o $O/bin/pingpong

echo "=== the app"; BT=$(ls -d $S/build-tools/* | sort -V | tail -1); J=$(ls -d $S/platforms/android-3[5-9]* | sort -V | head -1)/android.jar; A=$PWD/app; rm -rf $A; mkdir -p $A/classes $A/lib/x86_64 $A/assets/bin; cp -r $O/etc $A/assets/etc; cp $O/bin/px4-alias.sh $A/assets/bin/
cp $O/bin/px4 $A/lib/x86_64/libpx4.so; $X -shared -fPIC $H/android/jni.cpp $P/px4_sitl.cpp $P/process_posix.cpp -llog -o $A/lib/x86_64/libsimulation.so || exit 1
javac -nowarn -source 17 -target 17 -cp $J -d $A/classes $H/android/Main.java 2>&1 | grep -v warning; (cd $A && $BT/d8 --lib $J --min-api 30 --output . $(find classes -name '*.class') && $BT/aapt2 link -o app.apk --manifest $H/android/AndroidManifest.xml -I $J -A assets && zip -q -r app.apk classes.dex lib && $BT/zipalign -f -p 4 app.apk aligned.apk && keytool -genkeypair -keystore k.jks -storepass px4px4 -keypass px4px4 -alias k -keyalg RSA -validity 100 -dname CN=test 2>/dev/null; $BT/apksigner sign --ks k.jks --ks-pass pass:px4px4 --out px4.apk aligned.apk) || exit 1; ls -la $A/px4.apk

echo "=== the emulator"; echo 'KERNEL=="kvm", GROUP="kvm", MODE="0666", OPTIONS+="static_node=kvm"' | sudo tee /etc/udev/rules.d/99-kvm4all.rules > /dev/null; sudo udevadm control --reload-rules; sudo udevadm trigger --name-match=kvm; sleep 1; ls -la /dev/kvm
I="system-images;android-35;default;x86_64"; yes 2>/dev/null | $S/cmdline-tools/latest/bin/sdkmanager --install platform-tools emulator "$I" > sdk.log 2>&1; echo "sdkmanager: exit $?"; ls $S/emulator/emulator $S/system-images/android-35/default/x86_64 | head -5
export ANDROID_AVD_HOME=$HOME/.android/avd ANDROID_SDK_ROOT=$S ANDROID_HOME=$S; mkdir -p $ANDROID_AVD_HOME; echo no | $S/cmdline-tools/latest/bin/avdmanager create avd -f -n t -k "$I" 2>&1 | tail -3; $S/emulator/emulator -list-avds; $S/emulator/emulator -accel-check
export PATH=$S/platform-tools:$PATH; adb start-server > /dev/null 2>&1; nohup $S/emulator/emulator -avd t -no-window -no-audio -no-boot-anim -no-snapshot -no-metrics -gpu swiftshader_indirect -memory 4096 -cores 4 > emulator.log 2>&1 &
for i in $(seq 150); do [ "$(adb shell getprop sys.boot_completed 2>/dev/null | tr -d '\r')" = 1 ] && break; sleep 2; done; echo "booted after $((i * 2)) s"
if [ "$(adb shell getprop sys.boot_completed 2>/dev/null | tr -d '\r')" != 1 ]; then echo "no emulator"; tr '\r' '\n' < emulator.log | tail -40; adb devices; exit 1; fi
adb shell 'getprop ro.build.version.release; getprop ro.build.version.sdk; getenforce; uname -r; ls -ld /bin /bin/sh /tmp; nproc'

echo "=== inside an app"; adb logcat -c; adb install -g $A/px4.apk; adb shell am start -n org.px4.archos/.Main; for i in $(seq 90); do adb logcat -d -s px4app | grep -q "RESULT waiting" && break; sleep 2; done; sleep 5; adb logcat -d -s px4app AndroidRuntime | cut -c1-200 | tail -40
adb shell 'ps -A -o USER,PID,PPID,LABEL,NAME | grep -E "px4|LABEL"'; adb shell dumpsys activity processes | grep -iE -A3 "phantom" | head -20; echo "what SELinux says:"; adb logcat -d | grep "avc: " | grep -E "px4|org.px4" | head -10
echo "--- the app goes to the background for 60 s"; adb shell input keyevent HOME; sleep 60; adb shell 'ps -A -o PID,PPID,STAT,TIME,NAME | grep -E "px4"'; sleep 10; adb shell 'ps -A -o PID,PPID,STAT,TIME,NAME | grep -E "px4"'
echo "--- the app is killed"; adb root > /dev/null; sleep 3; timeout 60 adb shell 'kill -9 $(pidof org.px4.archos); sleep 0.5; echo "left: $(ps -A | grep -c libpx4)"; ps -A | grep px4'; adb shell 'run-as org.px4.archos tail -3 files/work-a/px4.log' 2>/dev/null || adb shell tail -3 /data/data/org.px4.archos/files/work-a/px4.log
echo "=== as a program, from adb shell"; date; T=/data/local/tmp/px4; adb push out $T > /dev/null; adb shell "chmod 755 $T/bin/*; chmod -R a+rX $T"
sh_() { timeout -k 5 "$1" adb shell "cd $T; export PATH=$T/bin:\$PATH; $2" < /dev/null; echo "--- exit $?, $(date +%T)"; }
sh_ 90 "./bin/one_vehicle $T/bin/px4 $T/etc $T/work; tail -5 $T/work/px4.log"
for t in failures same crash fork "orphan 5" "cycles 50" hang; do sh_ 120 "./bin/life $T/bin/px4 $T/etc $T/life $t"; done
sh_ 90 "./bin/repeat $T/bin/px4 $T/etc $T/work 3"; sh_ 120 "./bin/batch $T/bin/px4 $T/etc $T/batch 12 3"; sh_ 60 "./bin/pingpong 20000"

adb emu kill; exit 0
