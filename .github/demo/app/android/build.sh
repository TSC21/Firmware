#!/bin/bash
# shellcheck disable=SC2046,SC2086 # no name here has a space
# The app: build.sh PX4_SOURCE PX4_BUILD OUTPUT_FOLDER. Only the tools of the Android SDK and NDK. PX4_BUILD has bin/libpx4.so for x86_64
set -e; A=$(cd "$(dirname "$0")" && pwd); R=$(cd "$1" && pwd); B=$(cd "$2" && pwd); mkdir -p "$3"; O=$(cd "$3" && pwd); S=${ANDROID_HOME:-/usr/local/lib/android/sdk}; N=${ANDROID_NDK_LATEST_HOME:-$ANDROID_NDK_HOME}
BT=$(ls -d $S/build-tools/* | sort -V | tail -1); J=$S/platforms/android-35/android.jar; [ -f $J ] || J=$(ls -d $S/platforms/android-3[5-9]*/android.jar | sort -V | head -1); L=$N/toolchains/llvm/prebuilt/linux-x86_64/bin; P=$R/Tools/simulation/px4_sitl
rm -rf $O/app; mkdir -p $O/app/{classes,assets/bin,generated,lib/x86_64}; cd $O/app; cp -rL $B/etc assets/etc; cp $B/bin/px4-alias.sh assets/bin/; $L/llvm-strip -g $B/bin/libpx4.so -o lib/x86_64/libpx4.so
X="$L/x86_64-linux-android34-clang++ -shared -fPIC -O2 -std=c++17 -Wall -Wextra -Wno-missing-field-initializers -static-libstdc++ -Wl,-z,max-page-size=16384"
$X $A/cpp/service.cpp -I$R/platforms/posix/src/px4/common -Llib/x86_64 -lpx4 -Wl,-soname,libservice.so -o lib/x86_64/libservice.so
$X $A/cpp/jni.cpp $A/../cpp/{flight,scene}.cpp $(ls $P/src/*.cpp | grep -v windows) -I$P/include -I$P/src -I$R/src/modules/simulation/simulator_link -llog -landroid -lEGL -lGLESv3 -ldl -Wl,-soname,libflight.so -o lib/x86_64/libflight.so; $L/llvm-strip lib/x86_64/lib{service,flight}.so
cp -r $A/res .; for s in $SETTINGS; do sed -i "s|\(name=\"${s%=*}\">\)[0-9]*|\1${s#*=}|" res/values/config.xml; done; grep -o 'name=.*[0-9]<' res/values/config.xml
$BT/aapt2 compile --dir res -o res.zip; $BT/aapt2 link -o app.apk --manifest $A/AndroidManifest.xml -I $J -A assets --java generated res.zip
javac -nowarn -Xlint:-options -source 17 -target 17 -cp $J -d classes $(find $A/java generated -name '*.java'); $BT/d8 --release --lib $J --min-api 34 --output . $(find classes -name '*.class')
zip -q app.apk classes.dex; zip -q -0 -r app.apk lib; $BT/zipalign -f -P 16 4 app.apk aligned.apk
[ -f ../key.jks ] || keytool -genkeypair -keystore ../key.jks -storepass flight -keypass flight -alias k -keyalg RSA -validity 1000 -dname CN=test 2> /dev/null
$BT/apksigner sign --ks ../key.jks --ks-pass pass:flight --out $O/flight.apk aligned.apk; ls -la $O/flight.apk
