#!/bin/bash
# shellcheck disable=SC2046,SC2086 # no name here has a space
# The app: build.sh PX4_FOLDER OUTPUT_FOLDER. Only the tools of the Android SDK and NDK, no Gradle and no dependencies
set -e; A=$(cd "$(dirname "$0")" && pwd); P=$(cd "$1" && pwd); mkdir -p "$2"; O=$(cd "$2" && pwd); S=${ANDROID_HOME:-/usr/local/lib/android/sdk}; N=${ANDROID_NDK_LATEST_HOME:-$ANDROID_NDK_HOME}
BT=$(ls -d $S/build-tools/* | sort -V | tail -1); J=$S/platforms/android-35/android.jar; [ -f $J ] || J=$(ls -d $S/platforms/android-3[5-9]*/android.jar | sort -V | head -1); L=$N/toolchains/llvm/prebuilt/linux-x86_64/bin
rm -rf $O/app; mkdir -p $O/app/{classes,assets,generated}; cd $O/app; cp -r $P/etc $P/bin assets/
for lib in $P/lib/*; do abi=$(basename $lib)
	mkdir -p lib/$abi; cp $P/lib/$abi/libpx4.so lib/$abi/; case $abi in x86_64) t=x86_64;; arm64-v8a) t=aarch64;; esac
	$L/$t-linux-android34-clang++ -shared -fPIC -O2 -std=c++17 -Wall -Wextra -Wno-missing-field-initializers -static-libstdc++ -isystem $P/include/mavlink/common -isystem $P/include -I$A/../prototype \
		$A/cpp/*.cpp $A/../prototype/px4_sitl.cpp $A/../prototype/process_posix.cpp -llog -landroid -lEGL -lGLESv3 -o lib/$abi/libflight.so
	$L/llvm-strip lib/$abi/libflight.so
done
cp -r $A/res .; for s in $SETTINGS; do sed -i "s|\(name=\"${s%=*}\">\)[0-9]*|\1${s#*=}|" res/values/config.xml; done; grep -o 'name=.*[0-9]<' res/values/config.xml
$BT/aapt2 compile --dir res -o res.zip; $BT/aapt2 link -o app.apk --manifest $A/AndroidManifest.xml -I $J -A assets --java generated res.zip
javac -nowarn -Xlint:-options -source 17 -target 17 -cp $J -d classes $(find $A/java generated -name '*.java'); $BT/d8 --release --lib $J --min-api 34 --output . $(find classes -name '*.class')
zip -q -r app.apk classes.dex lib; $BT/zipalign -f -p 4 app.apk aligned.apk
[ -f ../key.jks ] || keytool -genkeypair -keystore ../key.jks -storepass flight -keypass flight -alias k -keyalg RSA -validity 1000 -dname CN=test 2> /dev/null
$BT/apksigner sign --ks ../key.jks --ks-pass pass:flight --out $O/flight.apk aligned.apk; ls -la $O/flight.apk

# For the recording: a picture for the home screen
W=$A/recording/wallpaper; mkdir -p $O/wallpaper/classes; cd $O/wallpaper; javac -nowarn -Xlint:-options -source 17 -target 17 -cp $J -d classes $W/Wallpaper.java; $BT/d8 --release --lib $J --min-api 34 --output . $(find classes -name '*.class')
$BT/aapt2 link -o w.apk --manifest $W/AndroidManifest.xml -I $J; zip -q w.apk classes.dex; $BT/zipalign -f 4 w.apk aligned.apk; $BT/apksigner sign --ks ../key.jks --ks-pass pass:flight --out $O/wallpaper.apk aligned.apk
