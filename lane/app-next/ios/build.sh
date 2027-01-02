#!/bin/bash
# build.sh PX4_SOURCE PX4_BUILD OUTPUT_FOLDER. PX4_BUILD has bin/px4.framework.
set -euo pipefail
A=$(cd "$(dirname "$0")" && pwd)
R=$(cd "$1" && pwd)
B=$(cd "$2" && pwd)
mkdir -p "$3"
O=$(cd "$3" && pwd)/Flight.app
P=$R/Tools/simulation/px4_sitl
mkdir -p "$O/Frameworks"
cp -R "$B/bin/px4.framework" "$O/Frameworks/"
cp "$A/Info.plist" "$O/"

sources=()
for file in "$P"/src/*.cpp; do
    if [[ "$file" != *_windows.cpp ]]; then sources+=("$file"); fi
done
xcrun -sdk iphonesimulator clang++ -arch arm64 -mios-simulator-version-min=17.0 -std=c++17 -O2 -fobjc-arc -Wall -Wextra \
    "$A/main.mm" -x objective-c++ "$A/../cpp/scene.cpp" -x c++ "$A/../cpp/flight.cpp" "${sources[@]}" \
    -I"$P/include" -I"$P/src" -I"$R/src/modules/simulation/simulator_link" -F"$B/bin" \
    -framework px4 -framework UIKit -framework Metal -framework QuartzCore -Wl,-rpath,@executable_path/Frameworks -o "$O/Flight"

# SpringBoard gets its icon files and the matching Info.plist keys from the same catalog.
icons="$(dirname "$O")/icons.plist"
xcrun --sdk iphonesimulator actool "$A/Assets.xcassets" --compile "$O" --platform iphonesimulator \
    --minimum-deployment-target 17.0 --target-device iphone --app-icon AppIcon --output-partial-info-plist "$icons"
/usr/libexec/PlistBuddy -c "Merge $icons" "$O/Info.plist"
plutil -extract CFBundleIcons.CFBundlePrimaryIcon.CFBundleIconName raw "$O/Info.plist" | grep -x AppIcon
codesign -f -s - "$O/Frameworks/px4.framework"
codesign -f -s - "$O"
codesign --verify --deep --strict "$O"
ls -la "$O"
