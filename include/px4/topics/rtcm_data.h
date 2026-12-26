// Generated from msg/RtcmData.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct rtcm_data_s {
	uint64_t timestamp; ///< [us] Time since system start
	uint32_t device_id; ///< [-] Unique device ID of the publisher that produced this RTCM
	uint16_t len; ///< [-] Length of data
	uint8_t flags; ///< [-] LSB: 1=fragmented
	uint8_t data[300]; ///< Correction payload (fixed-base RTCM3 and/or SPARTN frames, or moving-baseline RTCM3)
	uint8_t _padding0[5];
#ifdef __cplusplus

	static constexpr uint8_t ORB_QUEUE_LENGTH = 16;
	static constexpr uint8_t MAX_INSTANCES = 4;
#endif
};

PX4_MESSAGES_END

#ifndef __cplusplus
#define RTCM_DATA_ORB_QUEUE_LENGTH 16
#define RTCM_DATA_MAX_INSTANCES 4
#endif

#define PX4_FIELDS_rtcm_data "rtcm_data:uint64_t timestamp;uint32_t device_id;uint16_t len;uint8_t flags;uint8_t[300] data;uint8_t[5] _padding0;"

PX4_TOPIC(rtcm_corrections, rtcm_data_s, 320, 4081162988u, PX4_FIELDS_rtcm_data)
PX4_TOPIC(rtcm_moving_baseline, rtcm_data_s, 320, 4081162988u, PX4_FIELDS_rtcm_data)
