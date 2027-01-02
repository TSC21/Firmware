#!/bin/bash
# shellcheck disable=SC2046,SC2086 # no name here has a space
# The app for the simulator: build.sh PX4_SOURCE PX4_BUILD OUTPUT_FOLDER. PX4_BUILD has bin/px4.framework
set -e; A=$(cd "$(dirname "$0")" && pwd); R=$(cd "$1" && pwd); B=$(cd "$2" && pwd); mkdir -p "$3"; O=$(cd "$3" && pwd)/Flight.app; P=$R/Tools/simulation/px4_sitl; rm -rf $O; mkdir -p $O/Frameworks
cp -R $B/bin/px4.framework $O/Frameworks/; cp $A/Info.plist $O/
xcrun -sdk iphonesimulator clang++ -arch arm64 -mios-simulator-version-min=17.0 -std=c++17 -O2 -fobjc-arc -Wall -Wextra $A/main.mm -x objective-c++ $A/../cpp/scene.cpp -x c++ $A/../cpp/flight.cpp $(ls $P/src/*.cpp | grep -v windows) \
	-I$P/include -I$P/src -I$R/src/modules/simulation/simulator_link -F$B/bin -framework px4 -framework UIKit -framework Metal -framework QuartzCore -Wl,-rpath,@executable_path/Frameworks -o $O/Flight
codesign -f -s - $O/Frameworks/px4.framework; codesign -f -s - $O; codesign --verify --deep --strict $O; ls -la $O
