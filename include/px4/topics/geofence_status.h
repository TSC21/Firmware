// Generated from msg/GeofenceStatus.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct geofence_status_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	uint32_t geofence_id; ///< loaded geofence id
	uint8_t status; ///< Current geofence status
	uint8_t _padding0[3];
#ifdef __cplusplus

	static constexpr uint8_t GF_STATUS_LOADING = 0;
	static constexpr uint8_t GF_STATUS_READY = 1;
	static constexpr uint8_t GF_STATUS_FAILED = 2;
#endif
};

PX4_MESSAGES_END

#ifndef __cplusplus
#define GEOFENCE_STATUS_GF_STATUS_LOADING 0
#define GEOFENCE_STATUS_GF_STATUS_READY 1
#define GEOFENCE_STATUS_GF_STATUS_FAILED 2
#endif

#define PX4_FIELDS_geofence_status "geofence_status:uint64_t timestamp;uint32_t geofence_id;uint8_t status;uint8_t[3] _padding0;"

PX4_TOPIC(geofence_status, geofence_status_s, 16, 1587089626u, PX4_FIELDS_geofence_status)
