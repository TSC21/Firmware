#include "all_topics.h"
#include <cstdio>
int main() { std::printf("%s %u\n", px4::topic::vehicle_attitude.name, px4::topic::vehicle_attitude.size); return px4::vehicle_command_s::VEHICLE_CMD_NAV_TAKEOFF != 22; }
