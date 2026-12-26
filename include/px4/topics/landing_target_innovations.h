// Generated from msg/LandingTargetInnovations.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct landing_target_innovations_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	float innov_x;
	float innov_y;
	float innov_cov_x;
	float innov_cov_y;
};

PX4_MESSAGES_END

#define PX4_FIELDS_landing_target_innovations "landing_target_innovations:uint64_t timestamp;float innov_x;float innov_y;float innov_cov_x;float innov_cov_y;"

PX4_TOPIC(landing_target_innovations, landing_target_innovations_s, 24, 2117495379u, PX4_FIELDS_landing_target_innovations)
