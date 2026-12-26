#!/bin/sh
# gen_topics.sh PX4_BUILD_FOLDER > topic_ids.hpp
# Number and hash of the topics that the library uses, as file:topic. In a real
# version PX4's message generator would write the hash into uORB/topics/*.h.
echo "#pragma once"
echo "#include <cstdint>"
# what PX4's visibility.h says, without its other rules
printf '#ifndef __EXPORT\n#define __EXPORT\n#endif\n#ifndef __BEGIN_DECLS\n#define __BEGIN_DECLS extern "C" {\n#define __END_DECLS }\n#endif\n'
echo "namespace px4::sitl { template<typename Data> struct TopicId; }"
for pair in battery_status:battery_status manual_control_setpoint:manual_control_input vehicle_attitude:vehicle_attitude \
	vehicle_command:vehicle_command vehicle_command_ack:vehicle_command_ack vehicle_land_detected:vehicle_land_detected vehicle_local_position:vehicle_local_position vehicle_status:vehicle_status; do
	file=${pair%:*}; topic=${pair#*:}
	echo "#include <uORB/topics/$file.h>"
	sed -n "s/^ORB_DEFINE($topic, struct \([a-z_0-9]*\), [0-9]*, \([0-9]*\)u,.*/namespace px4::sitl { template<> struct TopicId<\1> { static constexpr std::uint32_t HASH = \2u;/p" "$1/msg/topics_sources/$file.cpp"
	sed -n "s/.*ORB_ID::$topic) == \([0-9]*\),.*/static constexpr std::uint16_t ID = \1; }; }/p" "$1/msg/topics_sources/$file.cpp"
done
