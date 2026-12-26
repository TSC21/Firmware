// Generated from msg/FollowTarget.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct follow_target_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	double lat; ///< target position (deg * 1e7)
	double lon; ///< target position (deg * 1e7)
	float alt; ///< target position
	float vy; ///< target vel in y
	float vx; ///< target vel in x
	float vz; ///< target vel in z
	uint8_t est_cap; ///< target reporting capabilities
	uint8_t _padding0[7];
};

PX4_MESSAGES_END

#define PX4_FIELDS_follow_target "follow_target:uint64_t timestamp;double lat;double lon;float alt;float vy;float vx;float vz;uint8_t est_cap;uint8_t[7] _padding0;"

PX4_TOPIC(follow_target, follow_target_s, 48, 3832326234u, PX4_FIELDS_follow_target)
