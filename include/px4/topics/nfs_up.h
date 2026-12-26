// Generated from msg/NfsUp.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct nfs_up_s {
	uint64_t timestamp; ///< time since system start (microseconds)
};

PX4_MESSAGES_END

#define PX4_FIELDS_nfs_up "nfs_up:uint64_t timestamp;"

PX4_TOPIC(nfs_up, nfs_up_s, 8, 2395038135u, PX4_FIELDS_nfs_up)
