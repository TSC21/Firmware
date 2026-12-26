// Generated from msg/QshellRetval.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct qshell_retval_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	int32_t return_value;
	uint32_t return_sequence;
};

PX4_MESSAGES_END

#define PX4_FIELDS_qshell_retval "qshell_retval:uint64_t timestamp;int32_t return_value;uint32_t return_sequence;"

PX4_TOPIC(qshell_retval, qshell_retval_s, 16, 2682092146u, PX4_FIELDS_qshell_retval)
