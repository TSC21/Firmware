// Generated from msg/QshellReq.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct qshell_req_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	uint32_t strlen;
	uint32_t request_sequence;
	char cmd[100];
	uint8_t _padding0[4];
#ifdef __cplusplus

	static constexpr uint32_t MAX_STRLEN = 100;
#endif
};

PX4_MESSAGES_END

#ifndef __cplusplus
#define QSHELL_REQ_MAX_STRLEN 100
#endif

#define PX4_FIELDS_qshell_req "qshell_req:uint64_t timestamp;uint32_t strlen;uint32_t request_sequence;char[100] cmd;uint8_t[4] _padding0;"

PX4_TOPIC(qshell_req, qshell_req_s, 120, 2691124139u, PX4_FIELDS_qshell_req)
